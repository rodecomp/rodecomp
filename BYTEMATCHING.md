# Byte matching with MSVC on x86

Use this guide to explain why two implementations of the same operation compile differently.
It targets MSVC v142 (19.29.30159), 32-bit x86. Typical flags are `/O2 /Ob2 /Oy- /EHa /GS`
and `/std:c++20 /MD /D_ITERATOR_DEBUG_LEVEL=0`. Use the actual flags for the translation unit
(the source file plus everything included in it), not this list as a substitute.

**Preserve behavior first.** A better score is useful only when the source still expresses
what the original did. Treat instruction patterns as clues, not unique translations to C++.
For each experiment, predict which instructions should change and check that they did.

| First difference | Start here |
|---|---|
| Same code but a surprising score | Sections 0–1: scoring, alignment and linked copies |
| A call is missing, extra or goes to a different overload | Sections 2–4: inlining, unit boundaries and templates |
| Same operations, different loads, registers or order | Sections 5–6 and 9: lifetimes and scheduling |
| Different branches, loops or element addresses | Sections 7–8: control flow and iteration |
| Different widths, stores, stack slots or cleanup paths | Sections 10–13: types, initialization, frames and exceptions |
| Different constants, object offsets or call targets | Sections 14–17: arithmetic, layout and identity |
| Preparing a change or deciding when to stop | Sections 18–24: verification, constraints and tools |

## 0. How the score works

### 0.1 Choose the right comparison

| case | formula | what it rewards |
|---|---|---|
| length EQUAL to the original (any size) | `(matched unmasked bytes + 4*good relocs) / (unmasked bytes + 4*all relocs)` | correct bytes and relocations, **by position** |
| lengths differ, Myers edit distance D <= 3072 | Myers byte alignment, relocations as wildcards; about `(n+m-D)/(n+m)` | alignment; bytes after a shift still earn credit |
| lengths differ, D > 3072 and either side > 2048 B | `2*(same-offset matches) / (n+m)` | **pure position**, no alignment |

- The alignment branch replaced the older rule (LCS under 2048 B, positional above) when td's
  scorer changed; equal-size functions stay positional at every size, also under 2048 B.
- **Reloc anchoring.** In a size-mismatched function, `score = 2*same/(n+m)` where a relocation
  counts as matched only inside an aligned run of >= 12 fixed bytes, and a lined relocation with
  the wrong target counts as wrong. So lower D does not guarantee a higher score, and frame-offset
  drift or a shifted `jmp end` near a call can make every nearby call/global relocation "unlined".

Here `n` and `m` are the two byte lengths. Myers alignment matches common runs across
insertions and deletions. The equal-length comparison does not realign anything. Use
`td check --json` for four-decimal scores; rounded display percentages can hide regressions.

### 0.2 What counts

- A relocation identifies bytes the linker fills in, typically a four-byte address or call
  displacement. Compare the target separately from the instruction. A wrong named target
  costs credit even when the opcode matches. An unnamed target can receive credit without
  proving identity. Never invent a symbol to explain an unresolved reference.
- `match_unresolved` already scores as exact. Investigate unresolved data for correctness,
  not to raise the score. Read-only floating-point literals can match by their contents.
- Stack displacements are ordinary instruction bytes. One extra four-byte local can change
  every reference to subsequent slots, even when the frame uses the same instructions.
- Exception handling (EH) checks can follow a handler through its function metadata and
  unwind table to the cleanup routines. Matching the visible body alone is insufficient.

### 0.3 Why a closer implementation can score lower

Suppose a function gains one byte near entry and loses one near return. Its length is right,
but every intervening byte may now be compared against the wrong neighbor. A version missing
one byte overall may score higher because alignment resumes after the deletion. Do not pad the
function. Compare aligned instructions and fix the first shift. Keep an equal-size variant that
is closer by instruction as the new starting point, even when its positional score is lower.

Loop alignment can absorb an earlier size difference or move an entire block by 16 bytes.
In a large switch, one longer case changes the displacement of many jumps to a shared exit.
Inspect padding before loop heads and jump tables, and look for relocations outside long
matching runs. An apparent cluster of bad calls can be a single layout error.

## 1. Method and triage

1. Preserve pending work and run `td sync` in a clean slot. Use `td symbol <id>` to find the
   address, decorated name and linked unit. A decorated name encodes a C++ signature.
2. Compare `td disasm <id>` with `td decompile <id>`. Trust the instructions over inferred
   types, field names and loop syntax. Check for gaps between instruction addresses; use
   `dumpbin /disasm:bytes <exe>` if the listing omits a range.
3. Run `td check --json <unit.cpp>`, naming any modified headers and linkage prelude too.
   A prelude is a header force-included for one unit. Inspect the resulting `.cod` listing
   (section 22). A manual compile without the prelude can produce a different call graph.
4. Compare call targets and arguments, frame size, branches and loop bounds first. Align the
   instruction streams, normalize aliases such as `je` and `jz`, and identify the first
   difference in instruction length. Then investigate operand order and register choices.
5. Look for an equivalent operation in an exact sibling or a version-matched reference.
   Compare declaration order, helper boundaries, container operations and error paths.
6. Change one source decision at a time. Compare all results by **unit and function**, not
   just the best score for a name. Check linked ownership as described in section 3.4.
7. Stop when the remaining difference has no defensible source explanation. If several
   equivalent forms are plausible, use a small controlled experiment (section 22.2).

## 2. Inlining

When the original has one call but the reconstruction has an entire block of allocation,
copying or cleanup, diagnose the call before tuning individual instructions in that block.

### 2.1 Read the inline log

Reproduce the unit's compile command, including the forced header. Add `/d2inlinelog` for
all decisions or `/d2inlinelogfull:<decorated-caller>` for one function. Use the spelling
from the `.cod` `PROC` line. `/d2inlinelogdetails:<callee>` or the detail levels `:1` and
`:2` can expose the threshold, estimated savings and accumulated function size (`FuncSize`).
These are compiler diagnostics, not flags to add to the project build.

| Log evidence | Next experiment |
|---|---|
| `callgraph decision` | Count callers visible in this unit, including header definitions. |
| `small function` | Look one level deeper. A tiny destructor may only forward to a large cleanup helper. |
| `rejected` with cost details | Compare the budget at this call site with an earlier accepted site. |
| Rejected even in a small isolated unit | Check eligibility, argument types and visibility before moving files. |

### 2.2 Separate per-site decisions from unit-wide decisions

A helper may be inlined in one caller and called normally in another. Even within one
function, early calls can inline while later calls do not. Inspect each site in the original,
including cleanup paths. A unit-wide override cannot express two different decisions for
the same instantiation in the same unit.

Compile a scratch unit with the same declarations, flags and prelude but fewer callers.
If the decision changes, investigate unit composition. Otherwise compare the work already
inlined **before** the disputed site. The compiler's budget can change in steps. Source
after the site is a poor way to influence it. Do not add work to cross a threshold.

The details log shows a threshold per site. In small test files it starts at twice the callee's
size, and the call is inlined while the final value stays at or below the speed limit (78 in
those tests). Position moves it: a callee of size 12 got 24 in straight-line code, 27 inside an
`if`, 34 inside two nested `if`s and 4 inside a loop. The same call is therefore easier to reject
deep in cold branches. A block after a counted `for` was rated like straight-line code, but after
the equivalent `while` like a cold branch. This matters only for sites close to the limit.

### 2.3 Count callers and instantiations

- A helper used once in a unit is a stronger inlining candidate than one with many callers.
  A definition in a header can add a caller to every unit that includes it. Check whether
  the original instead had an ordinary out-of-line definition.
- Map direct calls back to their containing functions. A missing second caller can be an
  unregistered function between known addresses. Verify the boundary before registering it.
  An absence of direct calls does not rule out virtual calls or function pointers.
- Count template instantiations separately. An lvalue and an rvalue key can select different
  `operator[]` overloads that both call the same tree search. Different argument types at
  two `emplace_back` sites may instead give each a single-use instantiation.
- Check the receiver. Repeatedly passing the same object in `ecx` on x86 suggests a member
  call. Verify the calling convention and object layout rather than adding a wrapper.

### 2.4 Source forms that affect the inline budget

Use these comparisons only at a site identified by the log. They are not interchangeable
in general. Check overloads, allocation, aliasing and temporary lifetimes first.

| Symptom | Source decision to examine |
|---|---|
| A late string operation expands in only one build | Earlier `clear()`, `erase()`, empty assignment or explicit-length `assign` can take different inline paths. |
| One extra length scan or comparison | Compare an implicit string conversion, a pointer plus length, and an iterator range. Embedded nulls matter. |
| Chained appends change later decisions | Compare `+=` with `append(data, size)` for the actual argument type. |
| A later copy or allocator call changes | Check indexing versus iterator arithmetic and `push_back` versus direct construction. |
| An entire checked copy disappeared | Check whether the original knew the buffer length at the call site. Preserve validation and failure behavior. |
| A destructor after a search inlines unexpectedly | Compare an iterator declared before a `while` with a `for` initializer. Check the iterator's lifetime and every `continue` edge. |

A useful search-loop test is to count destructor calls **after** the loop, not just compare
its back edge. Moving `++it` into a `while` body preserves an early `break`, but a `continue`
can now skip the increment. Verify the empty, first-match, later-match and no-match paths.

### 2.5 Recover helper boundaries

Inlining is bottom-up. A small helper can inline its own calls before it is expanded into a
large caller. Hand-copying the same statements into that caller gives them a different budget.

- If one block in a large function inlines all string construction and cleanup while its
  neighbors do not, look for a real helper owning that block. Conversely, an invented helper
  may hide a call the original made out of line. Check both the caller and standalone body.
- Two similar branches that share a call instruction may have started as separate calls with
  identical tails. The inliner sees both sites before the optimizer merges them (section 7).
- Two hand-tuned copies of one body, one standalone and one inlined with a different statement
  order, usually come from a single original body. Write that body from the disassembly and use
  it in both places. Keep two only if no single form fits both.
- The target can contain a body that nothing calls: a helper inlined everywhere and still
  emitted. If its calls, fields and constants match a block in your function, take the helper's
  boundary, parameters and return type from it. Register it only together with its port.
- Packet and message dispatchers often call one method per case, inlined by the compiler.
  Written-out cases give different frame slots and inline decisions.
- A recursive helper can inline its first level. Start with the natural recursive call, not
  a hand-expanded first iteration. A standalone body with no direct calls can also be the
  out-of-line copy of a helper inlined at every normal site.
- An aligned temporary, a result slot below scalar locals or a conditional cleanup flag can
  indicate a by-value return. Compare `vertices[i] = project(matrix, point);` with an explicit
  local. The return object's lifetime and reference parameters can affect stores and spills.
- A short immediately invoked lambda can explain a captured pointer reload or a temporary
  that dies before the next operation. Use it only when the block has a coherent purpose.
  A large loop inside a lambda may turn into a separate call instead.

### 2.6 Linkage preludes

The file `Source/Linkage/Source/<path>.cpp.h` controls one translation unit. Use the exact
signature from the matching toolchain headers, including `constexpr` and `noexcept`.

| Declaration pattern | Purpose |
|---|---|
| `template __declspec(noinline) <signature>;` | Emit an instantiation and keep its calls out of line. |
| `extern template <signature>;` | Rely on a definition elsewhere. Verify that it exists and that cleanup targets still match. |
| `template __forceinline <signature>;` | Request inlining where the original inlines this instantiation throughout the unit. |

Inspect the entire chain. For a container destructor, the relevant decision may be in the
head cleanup, element destruction, deallocation or aligned-pointer adjustment. For a string
comparison it may be in the traits function. Test one level at a time. Forcing a small leaf
inline can increase its caller's cost enough to prevent that caller from inlining elsewhere.

Remove a suspected stale override in isolation and compare the entire unit. If another
caller needs it, recover the original unit boundary instead of imposing a global decision.
Include the prelude and its `.cpp` in both the check and submission. A declaration after
implicit instantiation may be too late; a definition requiring complete types may need to
follow the relevant includes.

**Link safety:** a full function specialization defined in more than one unit must be inline
or have one unique definition. `constexpr` functions are implicitly inline. Preserve C linkage
when including C headers in a prelude; the first include can otherwise give the declarations
C++ linkage. Unit checks alone cannot detect duplicate or unresolved external definitions.

### 2.7 Include sets

An extra header may instantiate templates even if the caller never names them. Compare the
preprocessed units when identical source gives different destructor calls. Check include order,
feature macros and whether a constant is visible as a definition or only a declaration.
Do not add an unrelated heavy header just to influence optimization.

### 2.8 String destruction

Distinguish an inlined small-string capacity check and heap release from a call to a cleanup
routine. Trace the call through any forwarding destructor. Whether the string came from a
returned value or was built locally can change cleanup; simply naming the temporary is not a
reliable fix. Check exceptional as well as normal exits.

## 3. Translation-unit composition

### 3.1 Move a caller only when the call graph supports it

Compare original out-of-line callers with the inline log. If all external callers use a helper
out of line but one nearby caller expands it, test placing its real definition beside that
caller. If a single-use helper expands where the original calls it, look for another original
caller in the same unit. Move required local types and helpers together.

A value surviving across a call in a normally caller-saved register can indicate that the
compiler saw a file-local callee and knew which registers it changed. Check its actual body
and calling convention before changing linkage. A visible callee can also affect exception
flags and whether the compiler reloads a global.

### 3.2 Recognize related units

Interleaved address ranges and runs of the same method across sibling classes suggest a
common original unit. They do not prove it: folding and linker ordering also group functions.
Test a merge only if it explains a particular missing call, template use or reload. Compare
both units' existing functions and shared definitions, not only the target.

### 3.3 Test a split when the compiler knows too much

If the original reloads a field or global after a call but the reconstruction reuses a saved
value, the compiler may see that the local callee cannot modify it. In a scratch build keep
the declaration but omit the definition. If the reload returns, isolate which body matters.
Confirm the original's address grouping and check for changed exception paths. A missing
reload may instead indicate a wrong type, alias or cached local.

### 3.4 Scope a prelude and choose the linked definition

When different callers need incompatible inlining decisions, group callers by their original
behavior. Keep a specialized prelude with its unit and move only the declarations that unit
needs. If callers are adjacent in the original and the inline log points to a per-site budget,
fix the source form first. A split is not a general substitute for recovering that budget.

- **When one unit matches but the linked function does not, check which copy wins.**
  MSVC can emit a standalone copy of a header-defined function in several object files
  (a COMDAT). Each unit can inline different callees into its copy. The linker keeps the
  first definition of each symbol in `data/compile.json`'s `units` order, regardless of
  the order you pass files to `td check`.
  - **Diagnose:** `td symbol <id>` shows the selected unit in `linked_unit`. In
    `td check --json`, a `copy` with score 1 means the bytes match but the linker discards
    them. Compare that unit's listing with the selected unit's before rewriting the body.
  - **Check related functions separately.** For example, a buffer destructor may need to
    inline all vector cleanup, while the standalone vector destructor should just jump to
    `_Tidy`. Moving the buffer's unit first can fix one and break the other. Keep a caller
    that needs the short vector destructor in an earlier unit; its prelude can use
    `extern template void std::vector<std::uint8_t>::_Tidy() noexcept;` to keep cleanup
    out of line there. Leave the buffer's inlining rules local to its own unit.
  - **Verify the selected definitions, not just the moved code.** Check all units that
    emit the shared functions together with `td check --strict --json`. After a change to
    the build list, sync and repeat the check. Include derived constructors and destructors:
    moving a base destructor out of their unit can change inlining and exception cleanup.

### 3.5 Recognize header functions by a displaced address

A small function lying between the functions of another unit, called out of line from several
units, may have been defined inline in a header. Every unit that keeps a call emits a copy and
the linker keeps one, so the address points to the unit whose copy won. A reconstruction that
needs `__declspec(noinline)` on it, or repeats its body by hand at some sites, is another sign:
each hand copy hides a caller, and the remaining single call is then inlined.

Define the function in its class in the header, move its annotations with it, replace **every**
hand copy with a call and remove `noinline`. Moving the definition alone can lower the units that
still hold copies. Do not do this when the function has no caller and no vtable entry, or when
its only callers are in units other than the surrounding one: an inline function would not have
been emitted there. An inline virtual follows the unit that emits the vtable, so its address says
nothing about hand copies.

### 3.6 Limits

Reordering definitions inside a file is not the same as changing which definitions are
visible. A move without a change in the relevant call graph, visibility or linked definition
has little explanatory value. Do not remove a standalone body merely because its normal
callers inline it. Check address-taking, virtual tables and exception cleanup too.

## 4. STL and template instances

### 4.1 Bind the right body

An explicit instantiation asks the compiler to emit a template. A specialization defines a
particular body. A wrapper is a third function. If a standalone template body needs an
annotation, put it on the definition that emits the intended symbol, not on a declaration
or a forwarding wrapper. Use the matching standard-library version.

- Declare a specialization before its first implicit use. If an include causes that use,
  arrange forward declarations first and place the full body after types are complete.
- Member templates can require two `template <>` lines. Use a trailing return type when it
  needs class scope. Preserve access, qualifiers and exception specifications. Compiler-
  generated special members cannot always be specialized directly.
- A method defined inside its class is implicitly inline. Moving its body outside can change
  emission. Check the decorated `PROC` name and whether the object actually defines it.

### 4.2 Match each callee separately

Use the prelude patterns in section 2.6 only after checking every site for that instantiation.
A container growth operation may need separate decisions for allocation, construction,
relocation and pointer updates. A copy constructor kept out of line can prevent adjacent
stores from merging. Compare the original call chain before adding or removing an override.

### 4.3 Pick the right instantiation

- Compare decorated names, not just readable labels. A forwarding reference deduced from
  a mutable lvalue differs from a const reference or an rvalue. Check key and mapped types,
  allocator, comparator and construction arguments, including `pair` versus `value_type`.
- A call returning the new element can indicate `emplace_back`, not a void `push_back`.
  Check that the caller uses the returned reference before drawing that conclusion.
- `erase(begin())` and `erase(0, 1)` can inline differently and have different validity
  requirements on an empty string. A tree search comparing a node with the head sentinel
  may be `find`; verify whether the missing-key path inserts before using `operator[]`.
- When only a caller fails strict comparison, follow the relocation to its actual callee
  and exception metadata. A locally identical body can call a different specialization.

### 4.4 Infer element types from operations

Look at the width of the value copied into a node, the stride, the allocation limit and the
cleanup loop together. An enum's underlying type changes both arithmetic and mangling.
Element-by-element copying instead of `memmove` suggests a nontrivial copy operation, but
aliasing or a noncontiguous iterator can also explain it. Compare value initialization,
copying and destruction before adding a special member. A built-in array and `std::array`
can have the same size but different construction and cleanup boundaries.

## 5. Locals and temporaries

A named local can preserve a value, a reference preserves access to an object, and an
expression can reload it. Choose among them by tracing **when** the original reads memory
and what can change between reads.

### 5.1 Remove an invented cache

- If the original reads a member again after a callback, use the member at the second site.
  A cached pointer could now refer to the wrong object. Conversely, if it saves the pointer
  before a dialog and dispatches through that saved pointer, keep a local across the dialog.
- If a one-use pointer to a member displaces `this` from a register, try direct access. A
  local copy of a constant may introduce a spill where the original reads memory directly.
- A temporary assigned in several branches and stored afterward can turn distinct stores
  into a single conditional selection. Compare the original store locations and aliasing.
- A decompiler's uninitialized variable may be a reused register or a missing predecessor.
  Trace every incoming edge. Neither adding a default nor introducing an indeterminate read
  is a valid way to resolve missing evidence.

### 5.2 Recover a missing local

| Evidence | Plausible source form |
|---|---|
| A field is loaded before a call and reused after it | A typed snapshot taken before the call. |
| One `lea` of a member, then repeated accesses relative to it | A reference to the member or a pointer to the start of a range. |
| A container base survives a whole loop | A loop-invariant reference, provided mutation cannot invalidate it. |
| A result is stored before arguments for the next call are pushed | A separate statement computing the result. |
| A mask is computed before either branch | A named flag, with the original integer or Boolean type. |
| The small-string storage choice happens early | A saved `c_str()` pointer. Check its lifetime through all mutations. |
| Several paths write the same spill slot before joining | One result assigned in each arm, or locals with disjoint lifetimes. |
| A floating-point result is rounded through memory | A typed intermediate. Check precision and the x87 versus SSE boundary. |
| Only the registers of several pushed arguments are swapped | Arguments named before the call. The reverse also occurs: a name can evaluate a value too early. |
| Two values depend on one condition | The condition named once, with the second value derived from it after the branch. |

When a helper fills an output object and returns a reference, determine whether subsequent
operations use the returned reference or recompute the address. They may alias today but have
different contracts. Similarly, a local holding a lookup result is not interchangeable with
another lookup if the container changes.

### 5.3 Parameters

A load from a positive frame offset is often an incoming argument. A later write there can
mean the parameter itself is reassigned. A separate local is more likely if another branch
still needs the original value or the converted value has a different width.

For class parameters, inspect who constructs the argument, who destroys it and whether the
address points into the caller's frame. Passing a value, passing a reference and constructing
a temporary for a reference parameter can all look like a pointer in decompiled output.
Check multiple callers before changing the signature. A file-local helper may receive a
small argument in a register even without whole-program optimization.

### 5.4 Call results and argument evaluation

Compare the sequence of calls, conversions and pushes. `send(format(x), flags)` may compute
`format(x)` while other arguments are already on the stack. `auto text = format(x);` followed
by `send(text, flags)` finishes the first call earlier and extends the lifetime of `text`.
Nested expressions also affect which temporary is destroyed first.

Use separate statements when side effects require an order. Ordinary function arguments do
not guarantee left-to-right evaluation. Braced initializer clauses are sequenced in order,
but braces can select a different overload. Do not reverse arguments to reproduce push order.

### 5.5 Small aggregates and arrays

A group of adjacent stack slots accessed by index may be an array, a returned pair or a
small vector. Compare the access pattern with a structured binding, a named aggregate and
individual fields. Use an array only if it represents a real collection. A constant offset
alone does not establish an array or its length.

A one-element array or pair around a scalar can reproduce exact bytes, but nobody writes it.
Treat it as evidence that the value must look like memory, then look for the form that explains
it: a whole vector, a structure member or a buffer.

**Paired trigonometric lookups.** If the arithmetic is correct but register differences
start before the lookups, compare storing a normalized integer index with retaining the
floating-point rotation until indexing:

```cpp
const float rotation = static_cast<float>(step * segment) + angle;
const float cosine = cosTable[static_cast<int>(rotation) % 360];
const float sine = sinTable[static_cast<int>(rotation) % 360];
```

MSVC can share the conversion and remainder while assigning different registers. Preserve
the original conversion point, input range and signed remainder behavior. This example
assumes the converted rotation is nonnegative and representable as an `int`.

If the remaining differences are interleaved stores and spills, bind references to the
actual destinations and shared input before changing the arithmetic:

```cpp
auto& outer = particle.vertices[1];
auto& inner = particle.vertices[3];
const auto& offset = particle.offset;
```

Trace which vertex receives each value. Group writes to the outer vertex first if that is
what the original does. Reordering scalar stores alone may not change scheduling; naming
the destination objects can change the address calculations. Verify that writes cannot
alter an input still needed by the other vertex.

### 5.6 String and class temporaries

- Count live objects, not source names. Two unnamed arguments live through the call; two
  sequential statements can reuse a slot. A named local can survive until block exit.
- An inline constructor followed by a conditional cleanup flag can indicate a returned
  object. Compare direct initialization, assignment and construction through a helper.
  They differ in default construction, copies, moves and exception cleanup.
- Trace the source after insertion. An rvalue overload may transfer storage; a const
  reference usually copies it. Do not add `std::move` to a value still needed intact.
- If a tuple or lookup object is destroyed before the next operation, narrow its scope and
  carry only the needed value forward. Never retain a view into a destroyed temporary.

### 5.7 Virtual calls through a register

`call [eax+slot]` and `mov eax,[eax+slot]; call eax` can dispatch to the same slot. First
verify the receiver and return conversion. Narrow integers, floating-point results and
wide returns can require different handling than pointers or `int`.

If several value-returning calls change together while void calls do not, inspect the whole
function. A class temporary passed by value, a derived-to-base copy, a constructor with
floating-point members, negation or `fabs` using an XMM mask can affect register allocation
far from the call. Compare saved registers and spills as well as the call itself. A named
object need not have the same lifetime as a temporary. Restore an evidenced operation;
never add a dummy calculation to force a register choice.

### 5.8 Scope

Use cleanup edges and address escapes to choose scope. A scratch buffer shared by two loops
may belong outside both. Separate address-taken outputs used by independent calls may belong
in separate blocks. In a switch, a local inside one case is destroyed before leaving that
case; a function-scope local survives the switch. Narrowing scope can enable slot reuse but
can also invalidate pointers or move observable cleanup.

### 5.9 One extra spill without a class temporary

If the original has one more spill or leaves `ebx` unused, and section 5.7 does not explain it,
check these forms:

- A conversion at the read, as in `const int id = static_cast<int>(lua_tonumber(state, -3));`,
  instead of a floating-point local converted later.
- Which of two strings is a `string_view` and which is a pointer with a length.
- Two related scalars that were a pair or a two-element array.
- The receiver and arguments of a call read into locals first.
- The true unsigned type instead of a 64-bit integer with casts.
- An initializing helper that stores its fields in their natural order.

### 5.10 Protected parameter copies

With `/GS`, the compiler can copy a parameter at entry. Listings call the slot `$GSCopy$`. The
original then differs by reading the parameter from its home, such as `[ebp+8]`, after a call.
The copy appears when both conditions hold:

1. The function has a buffer local: `char[5]` or larger, `int[3]`, a structure containing an
   array, a 16-byte structure without pointers, or `std::string`. `char[4]`, `int[2]`, an 8-byte
   structure and `std::vector` do not count.
2. The parameter, or a value read through it, visibly reaches a store address, a `memcpy`
   destination, a call argument or a local whose address is passed on. Arithmetic alone does not
   count, and neither does the parameter's declared type.

The compiler loses the trail in a class object with a constructor:

| Copied | Not copied |
|---|---|
| `v->front().a`, `v->back().a`, `v->data()`, `(*v)[i].a` | `v->begin()->a`, `v->rbegin()->a` |
| Range-`for` whose element goes to a call | `for (auto it = v->begin(); ...)` using `it->a` |
| `memcpy(x, ...)` | `memcpy(std::span(x, n).data(), ...)` |

One direct use brings the copy back, so check every use. If only the original has the copy, look
for the opposite form. Preserve the behavior for empty containers.

The copy can also live in a register: the original loads the parameter into a callee-saved
register at entry (`mov edi, [ebp+10h]`) although only some branches use it. Converting an integer
argument to a pointer in the source can produce this. In `UIPetEggListWnd::SendMsg` (fn_12370,
`e6565d273`), `reinterpret_cast<const char*>(argument1)` gives the original's entry load; the same
code with an integer local, or without the cast, does not. Read the load as a hint that the
original used the argument as a pointer, and look for that use. Do not add an unused pointer local
just to get the register (section 21).

## 6. Statement and declaration order

### 6.1 Stores and loads

Pair each load with its destination before comparing order. A decompiler may present a field
as a local. If values look crossed, verify offsets and source order before renaming fields.
`a = b = value` assigns `b` first. Independent stores can be reordered or combined; stores
separated by an aliasing read or callback generally cannot be moved freely.

### 6.2 Declarations

Construction and unwind order constrain declaration order more reliably than stack offsets.
An early `cvttss2si` suggests a converted local used later. A result initialized before a
branch and overwritten on one path can differ from a late ternary initializer. Move the
initialization, not just the declaration, when investigating an early load. Do not move a
potentially throwing operation across a guard.

### 6.3 Arithmetic

- Trace each accumulation. `total += width; maximum = max(maximum, total);` uses the updated
  value. A single combined expression can obscure which intermediate the comparison reads.
- Preserve grouping, intermediate width and overflow behavior. Signed division truncates
  toward zero; a right shift is not a general substitute. Promotions occur before assignment.
- Floating-point addition is not associative. For a transform, adding translation before
  the last product can change rounding. Follow the dependency chain, not the order in which
  independent products happen to be scheduled. See section 14.
- Never let a variant search regroup a floating-point product or sum.
  `(scale * cosPitch) * sinAngle` is not `(scale * sinAngle) * cosPitch`. Compare the order of
  `mulss` and `addss` with the original before accepting a higher score.
- If register or load order differs around `a.x * k + b.x` written per component, compare scaling
  or offsetting the whole vector first: `const vector3d ahead = forward * k;`. Similarly, build a
  corner as one vector and copy it to its target.

### 6.4 Recover statement order from evidence

Compare call lists within each basic block. In a matrix calculation, follow one output
component from its inputs to the store. In a dispatcher, compare one arm with an equivalent
sibling, including setup and cleanup. If argument widths disagree with the declaration,
check the prototype before moving statements.

### 6.5 When ordering is not the cause

If independent statements compile identically in either order, investigate shared inputs,
object lifetimes and helper boundaries instead. A different register name alone does not
establish a different evaluation order.

## 7. Control flow and exit shape

### 7.1 Shared tails and cross-jumps

A shared machine-code block need not have been written once. The optimizer can merge the
ends of separate branches after inlining. Label each predecessor with its live arguments,
return value and outstanding cleanup before deciding where the shared source belongs.

- **Different pushes, one call:** compare a single call with selected arguments against
  direct calls in each arm. The compiler can share just the final pushes and call. A common
  short helper is plausible if the same argument setup recurs elsewhere.
- **A resource name chosen by a condition:** try the whole call in both arms. Compare
  `Draw(x, y, Load(c ? A : B))` with `if (c) { Draw(x, y, Load(A)); } else { Draw(x, y, Load(B)); }`.
  The compiler may still merge the arms into one call with a `cmov`, but the nested call then
  comes before the constant pushes. This is a frequent fix for near misses.
- **Same call twice:** a shared local may have allowed the compiler to sink a call past a
  branch. Check for per-arm conversions, string construction or stores before combining it.
- **Identical returns that do not merge:** compare the active objects, return expressions
  and order of preceding assignments. `break` into a common return and an immediate `return`
  need not have the same cleanup edges.
- **One arm owns the tail:** check whether it performs the final operation and returns while
  the other cases continue to a common epilogue. Do not duplicate unrelated cleanup.

Match which paths join before trying to match the physical placement of blocks. An early
exit, a conditional call and an `else` chain can have the same normal result but different
side effects when conditions overlap.

### 7.2 Switches

Reconstruct the dispatch separately from the case bodies. A bounds check followed by indexed
indirect dispatch suggests a dense switch. Sparse ranges may use nested comparisons or a
mix of comparisons and tables. Map every table entry, including holes and the default path.

- Case values determine table indices. The bodies follow source order, so a block moved in the
  binary suggests a case in a different place in the source. Preserve explicit fallthrough and
  shared case labels.
- A jump into the middle of another arm may be a merged suffix of separate case groups.
  Check which values are initialized on each incoming edge.
- In nested switches, identify which switch a `break` exits and what runs afterward. A
  return bypasses that code. Check exit values and destruction of case-local objects.
- Moving `default` has no effect in simple switches: its body comes last wherever it stands.
  Investigate it only when fallthrough or a shared exit makes the position relevant.
- With `return 0;` exits, the shared return block is the first block in source order that falls
  through into a return. With only `break` exits it follows the last breaking case. A later merge
  pass can move it in very large functions.
- If many case exits drift together, find the first case whose size differs. Correct that
  case before changing the other branches or interpreting jump-table relocation failures.

### 7.3 Branch order and exits

Follow the fallthrough path. A straight-line success path with a short error block suggests
an early rejection. Several paths converging on one result store suggest a shared result
and trailing return. A success value assigned only after the last check suggests an early
return on failure. Confirm whether partial work must be undone on every exit.

For compound conditions, preserve short-circuit evaluation. A range check may guard a load
or a division. A cached Boolean can cause a call to run even when an earlier condition fails.
A loop `continue` must reach the right increment and destroy the same objects as the original.
A search with a distinct found block may be an algorithm such as `std::find_if`; check the
end iterator and the predicate's captures.

### 7.4 Conditional moves, selections and clamps

`cmov` selects between values already computed. Trace the initial destination and the flags
feeding the instruction. Compare an explicit two-value ternary, a default followed by a
conditional assignment and separate branch stores. If a call is conditional, do not evaluate
both arguments eagerly to encourage a conditional move.

A byte stored by `setne` is a normalized truth value. A branch assigning `true` only on one
path may instead preserve an earlier value. For integer clamps, check signedness and which
endpoint wins equality. For floating-point clamps, preserve operand order: see section 14.3.

- **Write the plain comparison.** The compiler keeps the spelling: `x >= 1` gives `cmp x,1; jl`,
  while `x > 0` tests against zero. `i - *s >= 0` gives `sub; js`, while `i >= *s` gives
  `cmp; jl`. A down-counting loop with `i != 0` gives `sub esi,1; jne`.
- **A real branch where yours has `cmov`:** compare a decrement inside the condition, as in
  `else if (frame > 50 && --alpha < 0) { alpha = 0; }`. A separate decrement followed by an `if`
  or a ternary gives a `cmov`.
- **Compare and branch where yours has `minss` or `maxss`:** the clamp may assign through a
  `float&`. Assign the member through a reference to its structure in each arm instead.

### 7.5 Recognize inlined idioms

A `setcc` followed by a test may be a Boolean helper whose result is reused. Adjacent small
stores may initialize a packet header. A byte-zeroing loop that must survive optimization
may be a secure erase; ordinary dead stores are not an equivalent substitute. Check all
callers of a shared helper before changing its return type or control flow.

## 8. Loops, induction variables and addressing

### 8.1 Loop shape

Identify entry test, first element, increment, back edge and all exits. Compare zero, one
and several iterations. A bottom-tested loop needs a guard if an empty range is possible.
For searches check missing and repeated values: `break` chooses the first match, while
`continue` can leave the last one. Check whether an iterator advances on failed comparisons.

A `for` loop can become a `while` with the iterator declared outside when lifetime and
increment paths agree. Prefix increment avoids constructing the old iterator; postfix may
need that value. Check calls after the loop too (section 2.4). A source loop can compile to
several repeated operations and a remainder loop. Do not spell out compiler unrolling.

### 8.2 Induction variables

A value advanced by a fixed amount each iteration is an induction variable. Determine
whether it represents an element index, a byte offset, a row origin or a remaining count.

- A pointer stepping by the record size with loads at small offsets often comes from an
  indexed loop over records. A reference to a subobject can shift the base of every load.
- An index and a pointer advancing together may collapse to one register. Compare a local
  base pointer with direct member indexing. Preserve reloads when the base can change.
- An increment at the common back edge suggests a `for` increment; different increments on
  different paths suggest a `while`. Check the value used after termination.
- A pointer difference reused on every store may be an in-place transform or parallel input
  and output ranges. Verify overlap and direction before using an algorithm.

### 8.3 Element addressing

Decode `[base + index*scale + displacement]` into a candidate element size and field offset.
The x86 scale is limited to 1, 2, 4 or 8; a preceding multiply or `lea` can supply the rest.
For nested loops, separate the row origin from the inner stride. A recurring offset can be
part of a subobject rather than an extra array index.

If the original rebuilds an address after a call, check whether a pointer member was reloaded.
If it computes a fixed offset once, check for a local base or loop-invariant index. A base
and index exchanged at scale 1 may only be register allocation. Do not change the layout
without evidence from other accesses.

When an element address is cached in one version and rebuilt in the other, compare `v[i]` with
`*(v.begin() + i)`. Both directions occur. Also compare indexing the member at every use with
holding a reference to the element.

### 8.4 Vectorization

Compare the scalar prefix, vector body and remainder. Check alignment, aliasing, element
triviality and initialization before changing types. A vector load may be a structure copy,
not SIMD arithmetic. Preserve constructors and valid object lifetimes; do not reinterpret
unrelated arrays to obtain wider loads.

## 9. Operand order and register choice

### 9.1 Distinguish source order from register allocation

Compare the values reaching an instruction, not only its register names. If a consistent
register substitution explains the difference through the next call, the arithmetic may
already match. Find the first different live range. For `&&`, comparisons, subtraction,
shifts and floating-point selections, verify operand order before treating a swap as harmless.

### 9.2 Source choices that change compiler temporaries

A typed reference instead of a raw pointer, a component-wise copy instead of aggregate
assignment, a container member `swap` instead of a generic algorithm or a named intermediate
can change how many temporaries exist. Verify the overloads and aliasing contracts first.
For vector subtraction, compare a whole-vector expression with independent components if
both are supported by the type. The compiler may schedule components in a different order.

**Count the initialized locals.** Swapped commutative operands and some scheduling follow the
number of initialized named locals, including those of inlined functions. As a local diagnosis,
insert `n` lines of `int zzN = N;` at the function start for `n` from 0 to 40 and compare:

- A small `n` removes the difference: name `n` values the code already computes and remove the
  dummies.
- Only large counts remove it: the original probably had fewer locals. Inline redundant ones.
- No count helps: the source form differs elsewhere. Many functions do not react at all, so scan
  once and move on.

The dummies are a measuring tool. Never submit them, even when they give exact bytes.

### 9.3 Repeated lambdas and inlined bodies

Each lambda expression has a distinct type. Replacing several expressions with a shared
callable changes the instantiations and may change which calls inline. Compare captures,
argument types and the number of source sites. A change that fixes one expanded copy can
move another; check them all. For many similar text macros, a mix of variants that raises the
score suggests the wrong macro family. Look for the one macro that fits every case.

### 9.4 Which value gets a callee-saved register

In small test files, the value with more references wins, and references inside a loop count
more. On a tie the value defined first wins, and a parameter loses to a local. Declaration order
and the order of uses did not matter. Equal size with swapped registers therefore suggests a
different number of uses, often in a helper inlined after the loop.

### 9.5 Stop at unexplained register swaps

Do not submit unused declarations, artificial scopes or helper calls to perturb compiler
numbering. If the remaining differences are interchangeable registers or independent
instructions, keep the clearest faithful implementation.

## 10. Types, widths and signedness

### 10.1 Scalar types

Read the load, arithmetic, comparison and store together. A single instruction rarely proves
the declared type. In particular, a zero-extended load does not make every later use unsigned.

| Evidence | What to check |
|---|---|
| `movsx` versus `movzx` | Signedness at the point of extension, including casts and integer promotions. |
| `jl`/`jg` versus `jb`/`ja` after an integer compare | Signed versus unsigned comparison after the usual conversions. Check operand order. |
| `sar` versus `shr` | Whether the sign bit propagates. Check rounding for negative division. |
| `cdq; idiv` versus zeroing the high half before `div` | Dividend width, signedness and remainder semantics. |
| Two adjacent pushes or a result in `edx:eax` | A possible 64-bit value. Check carry, shifts and cross-products in the caller. |
| A narrow store after wide arithmetic | A conversion at assignment, not necessarily a narrow accumulator. |
| An unexpected temporary passed to a lookup | A key converted to the container's actual key type. |

`std::size_t` is 32 bits on this target. Widening the result of a multiplication is not the
same as widening an operand first. Preserve the point at which overflow, truncation or sign
extension occurs. Test values around the sign bit, not just small positive values.

### 10.2 `bool` and Windows `BOOL`

A C++ `bool` represents truth; a Windows `BOOL` is an integer and can carry a nonzero value
other than one. Compare byte versus full-register returns, normalization with `setne` and
what callers test or store. `flags & mask` preserves the bit value; `(flags & mask) != 0`
normalizes it. Replacing one with the other changes arithmetic and serialization.

### 10.3 Structures, unions and classes

Use stride, field offsets, copy width and construction together. Four scalar moves can copy
a small structure or part of a larger object. Check adjacent accesses, especially a header
followed by a variable-length payload. A frame discrepancy of one field may mean the caller
uses a header type rather than the enclosing structure.

Check whether a union actually models overlapping storage. An invented alias can change
special-member generation and lifetime rules. Establish container types from the called
instantiations and element operations, not just the apparent node size.

### 10.4 Parameter and result passing

A hidden pointer to caller-owned storage, writes through that pointer and a returned address
suggest a by-value class result. Check whether the caller constructs a temporary or supplies
the final destination. Small aggregates can instead travel in registers or stack slots.
A reference and a pointer can have the same representation while differing in nullability.

Inspect stack cleanup, register arguments and all callers before changing a prototype. A
wrong overload can explain a missing conversion, extra copy or unexpected destruction.

### 10.5 Limits

Do not narrow a counter to change register pressure or add casts solely to suppress a type
mismatch. Verify field extent, signedness and the full input range first.

## 11. Initialization and stores

### 11.1 Determine who initializes each byte

Separate the image's initial data, static zero initialization, dynamic initialization,
base and member construction, and later assignments. A constructor that omits a store does
not imply that the field is always zero. Automatic storage and static storage differ.

For example, suppose a statically registered prototype starts at zero while ordinary
instances start at unit scale. A default member initializer applies to **both** constructors
unless overridden. Put the nonzero default in the constructor that actually writes it:

```cpp
struct Resource {
    float scale;
    Resource() : scale(1.0f) {}
    explicit Resource(Registry& registry) { registry.add(this); }
};
```

This form depends on the registration object having static storage and the registration
constructor not being used for uninitialized automatic objects. Check every construction
site and what registration reads. Compare the generated startup initializer separately:
ordinary constructors can match exactly while static objects start with the wrong values.

- Distinguish default initialization, `T{}`, an explicitly defaulted constructor and a
  user-provided constructor. A zeroing pass before a constructor may come from value
  initialization. Check the actual language mode and the declaration of the constructor.
- A single zero store at the start of a character buffer can mean an empty string, not a
  cleared buffer. `char text[N] = "";` initializes the rest too. Check whether later code
  copies the whole buffer, reserves a terminator or reads unused bytes.
- For a packet or record, identify which bytes are observable. Padding is not necessarily
  initialized by member assignments. Do not replace construction of a nontrivial object
  with `memset`. Changes to member defaults require checks of all constructing units.

### 11.2 Decode combined stores

Adjacent byte stores can be combined into a word or dword. Decode the immediate in little-endian order and map each byte to its field before assuming a wide integer. Conversely,
separate stores may be necessary when code reads a partially initialized object.

For a fixed-size copy, check the exact byte count and whether it includes a terminator.
A compound assignment reads the previous value. It is not equivalent to a fresh assignment
unless that value is known on every path.

## 12. Stack frames

### 12.1 Identify slots by lifetime

Map arguments, saved registers, locals, outgoing arguments, exception records, cookies and
alignment padding separately. Group accesses by offset, width and live range. A reused slot
can represent different objects at different times. A single object can also be split among
registers and several spill slots.

A constant offset shift after one array suggests a wrong extent or missing aggregate.
Interchanged slots suggest different lifetimes or address-taking. Test block scope and
by-value returns before changing declaration order. The compiler does not lay out locals
in a guaranteed source order.

Buffers and address-taken structures sit next to the cookie, then 4-byte scalars, then 8-byte
ones. Within a group, the local with the most references tends to get the highest address. Loops
do not add weight. Two locals share a slot only if their enclosing blocks do not overlap, so a
frame too large by one aggregate may lack a block. Treat the order as a hint, not a rule.

### 12.2 Security cookies and alignment

With `/GS`, the type of a buffer can affect its placement and cause protected copies of
parameters (section 5.10). Inspect the prologue, cookie check and parameter reloads. A missing
cookie may indicate a different local type, optimization or compilation profile. Do not
disable safeguards to reproduce it.

An `and esp, -16` prologue can result from an aligned temporary or XMM spill. Follow the
aligned loads and stores back to their owner before adding alignment to a shared type.
Address-taken or volatile locals may prevent slot reuse; do not introduce them as padding.
A slot crossing the signed eight-bit displacement range can lengthen many instructions.

### 12.3 Estimate how much the frame explains

For diagnosis only, align the instructions again while ignoring **only** frame displacements.
If most differences vanish, group the displaced slots and identify the first object whose
size or position explains them. If differences remain widespread, fix the call graph or
control flow first. Never use this diagnostic comparison as the reported match score.

## 13. Exception handling

### 13.1 Read the exception metadata

When ordinary instructions match but strict comparison fails, compare the x86 handler, its
`FuncInfo` record, the unwind map and each cleanup routine (funclet). An unwind entry tells
the runtime which action to run and which earlier state to resume. Follow any final jump to
its real target.

Check the unit's exception model before changing source. The `FI_EHS` flag indicates
synchronous exception handling; `/EHa` also accounts for asynchronous exceptions. A nothrow
flag can point to an exception specification, but `noexcept` and `__declspec(nothrow)` do
not provide the same contract. Check base classes, members, defaulted moves and destructors.
Changing a constructor's exception specification can change every caller's frame and unwind
states, including array construction failure paths.

### 13.2 Destructor boundaries

- A cleanup routine calling one class destructor where the reconstruction destroys several
  fields suggests an owning subobject. Check its constructor and every normal exit too.
- An implicit destructor, an empty user-written body and a destructor defaulted outside the
  class can differ in triviality, generated moves, vtable writes and exception handling.
- An `extern template` declaration can redirect a cleanup call or leave its target unavailable
  for comparison. Check whether another unit defines the exact specialization. Compare both
  ordinary destructor calls and exceptional cleanup before keeping the declaration.

### 13.3 Interpret state changes

| Symptom | Inspect |
|---|---|
| Extra cleanup at a `break` or `return` | Object scope and the path leaving it. |
| A state appears only on one branch | Conditional construction, a returned temporary or an argument needing destruction. |
| Several states share a parent | Independent lifetimes or alternative constructions, not necessarily nested objects. |
| A flag is set after a call and cleared after use | Ownership transfer or conditional destruction of a temporary. |
| A state changes during member construction | Base/member order and partial construction on failure. |
| A gap in state numbers | Optimized-away paths or inlined cleanup; compare actions rather than filling the gap. |

### 13.4 Limits

Matching the state count does not prove equivalent cleanup. Compare parents, targets and
observable destruction order. Do not add dead allocations, artificial exits or dummy loops
to renumber states. When a register-held cleanup flag differs from a stack-held one, first
look for a real enclosing loop or a different temporary lifetime.

## 14. Floating point and constants

### 14.1 Literal or named object?

A reference to read-only data may be a pooled literal, not a global variable. Check the
section, exact bit pattern, writes, initialization and whether code observes its address.
A compiler-generated `__real@...` name indicates a floating-point constant. Do not create
a mutable global to force a load. Conversely, do not replace a runtime setting with its
initial value merely because the observed bytes equal a familiar constant.

Compare one occurrence at a time. A visible literal can be folded, shared or kept in a
register across a loop. A separately declared object can require a reload after a call.
On x87, constants such as zero and one can use dedicated instructions. In SSE code a zeroing
idiom may produce positive zero without reading memory. Check the sign bit and precision.

### 14.2 Integer constants

Recover signedness and width from the consuming operation. A mask, color, registry option
or size often has a named API constant. Use it when the expansion, type and byte order match.
For example, a color macro may mask each channel before combining it; a raw shift may not.

### 14.3 Floating-point operations

- Compare the dependency graph of products, sums and conversions. `(x*x + y*y) + z*z` can
  round differently from `(x*x + z*z) + y*y`. Check the final add in each transform row.
- Distinguish `float` and `double` intermediates, truncation and rounding, reciprocal
  multiplication and division. An x87 register can retain extra precision until a spill.
- For scalar SSE `MAXSS` and `MINSS`, the second operand wins on unordered inputs and equal
  zeros. In this MSVC implementation, `std::max(width, 0.0f)` and `std::max(0.0f, width)`
  can therefore differ for negative zero and NaN. Inspect the generated operand order and
  test bit patterns; ordinary positive values will not distinguish them.
- Negation, absolute value and subtraction from zero are not universally interchangeable.
  A sign-mask operation can also change the register pressure of unrelated calls.
- If the original calls an x87 math helper, use the existing project helper with its actual
  precision and calling convention. Do not introduce assembly or alter floating-point flags.

## 15. Class layout

### 15.1 Group members by ownership

Use repeated `this`-relative accesses, base adjustments, constructors and cleanup to identify
subobjects. A group initialized and destroyed together is stronger evidence than adjacent
addresses. A named subobject can change scheduling without changing any offsets. Verify
alignment, array stride and total extent independently; a partial layout proves only the
fields it covers.

A pointer member requires a load before indexing; an embedded array usually uses the object
address directly. A mask operation may be an integer flag or a bitfield. Compare reads and
writes before introducing implementation-dependent bitfield layout.

### 15.2 Constructors and return types

Check virtual table writes, base construction order, default member initializers and hidden
result storage. A user-provided constructor can turn constant initialization into a startup
routine. Check static data and teardown as well as ordinary callers. An empty virtual override
can intentionally suppress inherited behavior; compare the actual slot before removing it.

### 15.3 Helpers and exact siblings

Find a sibling with the same operation and a verified match. Compare how it passes objects,
clears containers, selects overloads and handles errors. Copy the idiom only where the data
and control flow agree. A closure address loaded into `ecx` can indicate a functor call;
a pointer adjustment before dispatch can indicate a base class. Do not invent forwarding
overloads to hide a wrong prototype.

## 16. Symbol identity and annotations

### 16.1 Names and call targets

Use `td symbol <id>` for the authoritative address and decorated name. Compare it with the
object's `PROC` label and the relocation at the original call offset. A readable name alone
does not distinguish overloads. Check namespace, receiver type, calling convention, template
arguments, reference qualifiers and return type.

- **Same instructions, different target:** follow the call, including any forwarding jump.
  Compare multiple callers and the body of the destination. A compiler-generated destructor
  can dispatch to a member destructor rather than to the class inferred by the decompiler.
- **Unnamed template:** compile the candidate instantiation and compare its layout, calls,
  exceptional paths and callers. Similar allocation code is not enough to name a container.
- **Virtual thunk:** a load of the vtable followed by a jump through a fixed slot establishes
  the slot, not the class. Confirm the receiver and compare the emitted thunk name at the
  corresponding call site. Identical thunks can be shared by unrelated classes.
- **Folded bodies:** the linker can give different functions one address. Check the original
  callers before changing types to match a single spelling. Anonymous-namespace names can
  contain compiler-generated hashes; compare the source identity and object symbols.
- **Unresolved cleanup:** inspect the unwind map for the target of each destructor. Fix
  proven naming errors in the symbol database, not with a forwarding function in the source.

### 16.2 Function extent

Start at the verified entry and follow reachable branches, including error paths beyond the
first `ret`. Check the next function's entry, alignment, jump tables and separate cleanup
routines. Trailing `int3` instructions can be padding, but there is no universal number to
trim. A size correction requires independent boundary evidence, not a better score.

### 16.3 Registration and ownership

A gap between known functions may contain a standalone copy of an inlined helper. Confirm a
separate entry, return convention, referenced data and full body. Register a missing symbol
with `td symbol new <kind> <address>` only when the evidence supports it. Registration does
not itself supply a C++ definition or prove which unit should own it.

Use stable IDs in annotations and addresses only in the separate provenance markers. Put
`// OFFSET:` immediately above `// FUNCTION:` on a standalone definition. Use `// INLINED`
for an inline-only definition and `// FOLDED:` for an evidenced shared body. A method defined
inside a class can still have an emitted standalone body. Do not confuse C++ `inline` with
the absence of an out-of-line symbol.

Put `// GLOBAL:` on the single owning definition, never an `extern` declaration. Check the
object's extent, initial bytes, startup writes and teardown. A reference into a known object
usually belongs to a member, not another global. Keep shared declarations in the owning
subsystem's header. Refer metadata-only corrections to a maintainer with the supporting
instructions and addresses.

## 17. Library and reference implementations

Identify the version, configuration, target architecture and runtime library before using a
reference. Compare public signatures, constants, error paths and helper boundaries. Preserve
source-level loops and macros where they explain the implementation. A newer release with
the same API can differ in allocation, validation and error handling.

For C libraries, compare a direct relative call with an import-table call. Check DLL import
attributes, runtime linkage and `extern "C"` before rewriting the call. A build configuration
mismatch belongs in the build configuration, not a local preprocessor workaround. Use only
source material permitted by the project.

## 18. Distinguish logic errors from code generation

Before accepting a lower score or dismissing a mismatch, compare the observable behavior:

1. Trace inputs through promotions, comparisons, early exits and return values. Include zero,
   negative values where valid, boundary indices and equality at thresholds.
2. Compare loop bounds, increments, termination and handling of repeated matches. Check the
   first and last element of each range and distinguish an empty range from one iteration.
3. For each call, compare target, receiver, arguments and surrounding reads and writes. A
   callback can change the active object, a container or a global. Preserve snapshots.
4. Check failure cleanup, moved-from objects, ownership transfers and output values on error.
   Verify the state before the first call, including static initialization.
5. For floating point, compare intermediate rounding and exceptional values where relevant.
   For packed data, compare actual bytes and lengths, including any terminator.

A missing call or incorrect condition can produce a higher score by accidentally aligning
the code. Keep evidence of the semantic correction and explain the scoring conflict. Never
restore a known bug in the reconstruction just to improve alignment.

## 19. Verification and submission

### 19.1 Check the actual change set

- Work from synchronized main in a clean slot. Claim the region before editing. Preserve
  outstanding work separately; do not discard it to synchronize.
- Name every changed unit, header and linkage prelude in `td check`. Named checks run over
  clean HEAD; omitted local dependencies are not part of that build. Run checks sequentially
  because they share build directories. With a header change use `--includers` and account
  for transitive users or omitted units explicitly.
- Compare status, unrounded score, effective hash, linked unit and strict diagnostics for
  every affected function. A score unchanged to one decimal place can still regress. If a
  neighbor changes, identify the shared cause rather than omitting that file from the check.
- For a unit move, check both sides, the old and new users of shared definitions and the
  final build order. Preserve annotations. A deleted unit goes in `--delete`, not `--files`.
  Check a full link when changing shared template definitions; unit checks cannot prove it.
- Put helpers in place before the first submission. The server withdraws a revision of an inexact
  function that compiles to the code already on main. A patch that changes only declarations or
  includes needs a maintainer.
- Submit the same verified files and explicit task IDs, including affected revisions and
  unmerged prerequisites. Use the normal revision path for changed functions. Structural
  maintenance is for maintainers. Do not commit or push directly in this workflow.

### 19.2 Interpret server results

`td submit` queues work. Immediately inspect `td batch <batchId>` and read the state of each
function. A queued, verifying, approved or peer-review result is not a merge. Recheck pending
results before synchronizing or reporting. For a returned, rejected or cleanup result, read
`td result <attemptId>` and the detailed reason before changing source.

| Report | First check |
|---|---|
| Compile failure | Missing headers, prelude, toolchain profile or dependency absent from the payload. |
| Previously matching function regressed | Compare all includers, template ownership, linked copies and exact decimal scores. |
| Wrong reference or different EH target | Compare decorated names, relocations and unwind funclets. |
| Missing definition or annotation | Check the owning definition, stable ID and whether the compiler emitted the body. |
| Conflict or stale baseline | Preserve the payload, synchronize, integrate newer changes and repeat verification. |

A reviewer needs a behavioral explanation, not a similarity percentage. If an attempt awaiting
review contains an error, withdraw it through the coordinator before replacing it. Follow the
current project guidance for state transitions and review requirements.

### 19.3 Keep the payload reviewable

Preserve original string contents and encoding. A garbled display alone does not establish a
bad byte sequence. Keep source annotations adjacent to their definitions and use only allowed
provenance markers. Do not add explanatory comments or invented literals to submitted source.
Check generated changes for deleted statements, doubled increments and unintended casts.
Never alter protected or virtualized functions as part of routine matching.

## 20. When to stop experimenting

Results already measured on this target are in `BYTEMATCHING_LEADS.md`. Check it before a sweep.

| Repeated symptom | Better next step |
|---|---|
| Many spellings yield the same object code | Reconsider the type, overload or helper boundary. |
| A register swap moves between identical expansions | Check the first differing live range, then stop if no source distinction remains. |
| Frame slots move but calls still differ | Fix the call graph and temporary lifetimes before the frame. |
| A broad inlining change helps one function and breaks others | Check per-site budget, unit boundaries and linked ownership. |
| An isolated build makes the same inlining decision | Inspect the call's eligibility and costs instead of moving unrelated units. |
| The score jumps when sizes become equal | Compare aligned instructions and the first shift, not just percentages. |
| Only padding or an unresolved relocation differs | Establish function extent or symbol identity independently. |
| A source change works only under different compiler flags | Confirm the original compilation profile; do not tune flags per function. |
| Whole-program or profile-guided optimization seems to explain mixed inlining | Look elsewhere. `/GL` with `/LTCG` matched worse, and the target has no hot or cold code groups. |

Avoid broad sweeps of declaration order, includes, compiler switches and branch inversions.
A useful experiment distinguishes two explanations. If neither predicts the changed code,
return to the original instructions.

## 21. Techniques not to use

- Do not introduce inline assembly, emitted bytes, naked functions, code-placement directives
  or compiler-specific call-site controls to reproduce instruction sequences.
- Do not add volatile accesses, dummy variables, dead branches, artificial loops, padding or
  narrow types merely to affect allocation, alignment or exception states.
- Do not submit filler that only moves a counter or the inline budget: unused locals, dead
  stores, empty macros or values overwritten before use. The same holds for `__assume` hints and
  one-element arrays around a scalar. Existing uses on main are not a model.
- Do not manually expand a helper or unroll a loop just because the compiler did. Do not
  invent a helper solely to force a particular inline decision.
- Do not call private standard-library internals from application code. A toolchain-specific
  prelude is not a license to bypass public APIs in ordinary source.
- Do not use a union or explicit destructor invocation to suppress automatic destruction.
  Preserve object lifetime, cleanup, bounds checks and security-sensitive memory clearing.
- Do not change arguments, remove error handling or introduce a second discrepancy to cancel
  a size difference. Never change a symbol record to hide a mismatch.

## 22. Tool index

### 22.1 Tools and commands

| purpose | tool |
|---|---|
| refresh the slot before a baseline | `td sync` |
| compile + compare a unit (4-decimal scores) | `td check <unit.cpp> [linkage .cpp.h] [--json] [--includers] [--strict]` |
| merged functions that still differ | `td improvable --all --max-score 100 --limit 500 [--by-unit] [--sort gain] [--json]` (without the limits the list can be empty or stop at 20) |
| owner unit, address, decorated name | `td symbol <id\|name\|0xaddr>` |
| original's disassembly / decompile | `td disasm <symbol>`, `td decompile <symbol>` |
| batch / returned-function state | `td batch <id>`, `td returned`, `td result <attemptId>` |
| workspace slots and checks | `scripts/workspace/slot.{sh,ps1}`, `scripts/workspace/check.{sh,ps1}` |
| symbol lookups from scripts | `scripts/workspace/sym.py` |
| compile shape per unit | `data/compile.json` (`shapes[units["<file>"]]`, zero-based) |
| our listing | `<slot>/.td/build-head/out/<Unit_path>_cpp.cod` |
| inline decisions per unit / function | `cl /d2inlinelog`, `/d2inlinelogfull`, `/d2inlinelogdetails` on the unit |
| listing with source and bytes from a manual compile | `cl /FAsc` |
| reference disassembly where `td disasm` drops instructions | `dumpbin /disasm:bytes <exe>` |

### 22.2 Focused diagnostic tools

- **Caller map:** for a direct x86 `E8` call, add the signed 32-bit displacement to the
  address immediately after the instruction. Confirm instruction boundaries and map the call
  site to its enclosing function. A raw byte search also finds data and misses indirect calls.
- **Instruction comparison:** retain every instruction and its original offset. Normalize
  equivalent mnemonic spellings, identify relocations from object records and display target
  names separately. Report the first changed instruction, length delta and next aligned run.
- **Frame comparison:** repeat with stack displacements ignored only for diagnosis. Count
  changes by slot. A common shift is more informative than a total byte mismatch count.
- **Object inspection:** use COFF section sizes, symbols and relocation records to distinguish
  function bodies, jump tables and exception metadata. Compare definitions by decorated name
  across objects before moving any unit.
- **Fast experiments:** preprocess the real unit with its prelude. Compile a scratch copy
  with the same flags and compare its baseline against `td check` before varying it. Cache
  duplicate outputs. Rank by the specific discrepancy being investigated, not only a local
  byte ratio. Confirm the final source with the normal checker and all affected callers.
  Many copies of a function in one unit are valid only if the unchanged copy still gets the score
  from `td check`: extra callers can stop single-use helpers from being inlined.
- **Rule test:** compile a few small functions that differ in one spelling with the unit's flags
  and `/FAcs`, then again with the suspected switch off, such as `/GS-`. This settles whether a
  rule exists before you search a large function for it.
- **Behavior comparison:** when a small operation can be isolated, run both versions with
  identical valid inputs and compare return values, memory writes and calls. Include boundary
  cases. Agreement on examples complements, but does not replace, path-by-path review.

## 23. Turning unresolved differences into testable questions

| Observation | Hypothesis | Evidence that would distinguish it |
|---|---|---|
| Similar branches repeat large amounts of setup | One object may live across the branches. | Trace constructor, expiration calculation and cleanup relative to the branch. |
| Many relocations stop aligning after one switch arm | A shared call became a selected argument, or the reverse. | Compare the first changed arm with a matching sibling and inspect jumps to the common exit. |
| One call in a large function ignores the apparent pattern | The call may belong to a smaller inlined helper. | Compare the inline log, local temporaries and all other sites of that specialization. |
| An element address is rebuilt several times | The base may be a mutable pointer rather than an embedded array. | Check loads after calls and constructors that set the base. |
| A copy uses integer moves rather than scalar floating-point moves | The value may be copied as storage rather than used arithmetically. | Track later arithmetic, conversions and typed access in other callers. |
| A remainder uses division rather than a constant multiply | The divisor or conversion may not be visible as a constant. | Trace its definition and compare the integer width and signedness. |
| A state flag lives in a register across cleanup | A loop or conditional temporary may extend its lifetime. | Follow the flag's uses and back edges; do not introduce a loop without evidence. |
| A helper appears to have no callers | It may be folded, addressed indirectly or fully inlined. | Compare entry boundaries, address references, virtual tables and matching instruction sequences. |

## 24. Final checklist

1. Can you explain the first meaningful difference in terms of a source decision?
2. Did you preserve input ranges, evaluation order, side effects, lifetime and error behavior?
3. Does the compiled result change the predicted instructions and call targets?
4. Does the linker select the intended definition without displacing another exact one?
5. Did you check the full affected set, including cleanup paths and startup data where relevant?
6. Could another reader understand the source without knowing the matching experiment?
