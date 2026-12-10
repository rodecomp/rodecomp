# BYTEMATCHING: every technique for raising the byte-matching score

Consolidated from `PATTERNS.md`, `WHAT_WORKS.md`, `PLAYBOOK.md` and `matching-levers.md`
(rodecomp, MSVC 19.29.30159 / v142, x86, `/O2 /Ob2 /Oy- /EHa /GS -std:c++20 -MD
-D_ITERATOR_DEBUG_LEVEL=0`). Each entry gives **symptom -> lever -> proof**, plus its limits.
Where sources disagree, the later, measured verdict is the one kept, and the conflict is noted.

Ground rule for all of it: these levers choose between equally plausible ways of writing
the SAME logic. Faithful, readable source beats a higher score from instruction-shaped code
(see section 21, Banned).

---

## 0. How the score works (read before judging any change)

Extracted from `td.exe` (`src/shared/check.js`, `compareFunction`/`lcsRatio`), reproduced to
4 decimals (`_work/mx49/score.py`, `_work/scoremetric/analyze.py`).

| case | formula | what it rewards |
|---|---|---|
| length EQUAL to the original | `(matched unmasked bytes + 4*good relocs) / (unmasked bytes + 4*all relocs)` | correct bytes and relocations |
| lengths differ, both <= 2048 B | `2*LCS(masked ours, masked orig) / (L_ours + L_orig)` | alignment; shifted code still earns credit |
| lengths differ, either > 2048 B | `2*(same-offset matches) / (L_ours + L_orig)` | **pure position**, no alignment |

Consequences:
- Relocations mask 4 bytes. **Stack displacements are NOT masked**, so a frame that differs by
  4 bytes changes every `[ebp-x]` byte in the function.
- **Priority for big functions: (1) frame size, (2) function size, (3) everything else.**
  fn_21323 reached exact size 2068/2068 but scored 53.2 -> 17.8 because the frame was 0x60 vs
  0x64 and `this` wasn't spilled.
- Above 2 KB, one inserted/deleted byte early on makes everything after it mismatch. A
  faithful fix in a giant function often LOWERS its score by breaking lucky alignment
  (fn_11306, fn_11624, fn_09727, fn_21254 85.5 -> 8.8, fn_21323). Record such fixes for the
  maintainer rather than silently reverting.
- Length itself is neither reward nor penalty; it selects the branch. Padding toward the
  original's length measured BELOW baseline (fn_10247).
- Reaching exact size on > 2 KB functions is not a lever by itself (K320: of 23 candidates
  within 16 B, the deltas were register/spill/disp8-vs-disp32 noise that cancel out).
- Loop-alignment pads round the accumulated drift to 16, so above 2 KB the score moves in
  jumps: a correct fix can lower it and a neutral change can double it (fn_45487 has 54 pads;
  0.33 -> 0.69 from one exit flip). Until the size matches, judge by an aligned instruction
  diff and work from the FIRST divergence down; optimise the score last.
- Best targets: functions <= 2048 B (fair LCS score) and functions already >= 0.95.
- **A missing/unnamed symbol is FREE**: an unnamed relocation counts as matched (compare.js
  :510,540). Renames give 0 score; they only turn byte-identical `match_unresolved` into
  `exact`. Never invent a symbol just because it has no address.
- .rdata float literals are matched BY CONTENT (compare.js:446): a plain literal matches.
- `call _Tidy_deallocate` vs `call ??1basic_string` already scores as matching (same body,
  masked target).
- `match_unresolved` is scored 100 and counts as exact (K79). Don't work on it.
- The server also compares EH metadata: handler -> `__ehfuncinfo` -> `__unwindtable` -> each
  `__unwindfunclet$`, following each funclet's `jmp` and byte-comparing the target body unless
  the jump target symbol is known at the original's address (`compareX86Handler`).
- Callee identity: a call to the wrong NAMED instance costs 4 B per site in same-size
  functions; calls to instances with no DB symbol cost nothing.
- Use `td check --json` for 4-decimal scores. Text output rounds; the regression gate does not
  (0.4498 -> 0.4495 returns the whole batch).

---

## 1. Method and triage

1. `td sync` the slot BEFORE taking a baseline (Ord03 measured 88.2% on a stale slot while
   main was 97.1%).
2. **Check the OWNER unit.** `td check` on one unit also scores header-inline functions owned
   by other units at their inlined-here bytes. `td symbol <fn>` gives the owner; trust
   `td improvable`'s score (fn_03752: 73.6% in UIBartermarketWnd.cpp, 100% in its owner).
3. Baseline: `td check <unit.cpp> [linkage .cpp.h]` (name the linkage header or its edits are
   ignored).
4. Triage order: compare **call lists** -> find the **first instruction-length divergence** ->
   then operand order and register allocation. One early `movups` vs four `mov`s can cost 70%.
5. Use `_work/firstdiv.py` (with `--skip-closed`) to classify the first SOURCE-relevant
   divergence and pick targets by class instead of guessing (see section 20 for which classes
   are closed).
6. Diff instruction by instruction: `_work/mdiff_cod.py <td-disasm> <our .cod> '<decorated>'`
   (re-diff anything diffed before 2026-12-07: the old parser dropped instructions and treated
   condition aliases as different). Capstone alternatives: `_work/u23diff.py`, `sbbdiff.py`,
   `_work/rnd08/adiff.py`. Cross-check Ghidra disassembly with capstone; Ghidra can drop
   instructions.
   `td disasm` itself drops instructions in giant functions (fn_45487: three holes, 1,539 B,
   most of MM_DROP missing): use `dumpbin /disasm:bytes` on the exe as the reference there.
7. Read the listing `td check` writes (`<slot>/.td/build-head/out/<Unit_path>_cpp.cod`), not a
   plain `cl` compile: plain `cl` skips the linkage prelude and gives a different register
   shape. Compile shape is `shapes[units["<file>"]]`, a zero-based index.
8. Build a fast harness: compile the unit's preprocessed `.i` with the shape's flags and diff
   one function (< 1 s per variant vs ~1 min per `td check`). Automate the variant search
   (statement order, declaration order, spellings), confirm the winner with `td check`.
9. **Look for an old reference first**: older client reconstructions, PDB-backed sources,
   library upstream sources. Many exacts came from copying the shape (locals, loop forms,
   helper boundaries) of 2008-era code.
10. **Find an EXACT twin/sibling** (same method name on a sibling class, same unit or folder;
    `GetFieldIntMap`/`GetFieldUIntMap`, `OnProcess`/`OnProcess3`) and diff the sources side by
    side (section 15, "Copy the idioms of an EXACT twin").
11. Apply ONE recipe, re-check the WHOLE unit, iterate. Spend 2-3 checks unless there is a
    real diff-proven lead.
12. When comparing `td check` outputs, key results by UNIT and function: header functions
    appear once per including unit with different scores.
13. Don't run blanket recipe sweeps. What still finds gains: (a) real logic differences in
    low-scoring small functions, (b) one specific diff-proven lead, (c) unit composition
    (sections 2-3). Full list in section 24; untried leads in section 23.

---

## 2. Inlining: the biggest structural lever

### 2.1 Diagnose with the inline log
- MSVC `/O2 /Ob2` decides inlining from the WHOLE TU call graph: a callee with ONE caller in the
  TU is usually inlined; with several callers it often isn't.
- `python _work/inlinelog.py <slot-abs-path> <unit.cpp> [decorated-name]` compiles the unit with
  its compile.json shape and linkage prelude and prints `/d2inlinelog` (whole unit) or
  `/d2inlinelogfull:<name>`. Get decorated names from "Inlinee for function ..." lines.
- Read the REASON:
  - `(callgraph decision)` = inlined because of TU call-graph shape -> responds to unit moves.
  - `(rejected)` = not inlined -> responds to unit moves.
  - `(small function)` = inlined regardless -> unit composition CAN'T change it (Inl08).
    Including `<xlocnum>` (via `<format>`, `<sstream>`, `<iostream>`) makes `~basic_string`
    show as small function; read the `_Tidy_deallocate` line instead.
- **Scratch-unit test**: compile the function alone in a scratch unit. If the log doesn't change,
  the decision is per-call-site budget and unit moves can't help (Inl09).
- `python _work/callers.py <slot-abs-path> 0xADDR` lists every `E8` call to ADDR in target.exe,
  the containing function and the unit that owns it now.

### 2.2 Per-site budget: recognise it and stop (or steer it with forms, 2.4)
- When the original calls a helper out of line at SOME sites and inlines it at others, any
  definition-level lever (noinline, linkage instantiation, moving to header/.cpp, `= default`)
  changes EVERY site and loses net (GPak ~SecureByteBuffer -395, fn_23495 96.3 -> 87.5,
  CUICheckBox ctor -562, ~ITEM_INFO -389/-392 exact, ~MessengerMember net -898.5).
- An out-of-line call in the original doesn't mean the callee was defined out of line: count
  inlined vs called sites across ALL callers, and how many EXACT functions inline it today.
- Inline-budget cutoffs in giant functions (FuncSize thresholds ~35k/50k/70k IR nodes,
  "partially inlined `~basic_string`" in long string-heavy functions) are not fixable faithfully.
- c2 inliner knobs (`/d2inlT*`, inlS, inld, inlcsw, DeepThoughtInliner-) are closed (K307).

### 2.3 Unit composition (see section 3 for the moves)
Procedure: (1) log why our compiler inlines/rejects the callee; (2) count the callee's
out-of-line callers in the original and their units; (3) move functions between units until the
log gives the original decision; (4) `td check` every affected unit. Fix the TU and the body
together before measuring (Inl03: TU right but body wrong still lost).
- **An in-header body is an extra caller in EVERY TU.** `CBarterMarketItemMgr::PushItem`
  defined in the header gave the `BarterMarketItem` copy ctor a second caller in each includer,
  so SendMsg lost the single-caller inline the original performs. Proof it belongs out of
  line: the original has it as an ordinary member in the owner unit's address range
  (fn_03741 = `55 8b ec 83 c1 08 5d e9 <push_back>`). Moved to BarterMarketItemMgr.cpp,
  no other annotated function changed (batch 34166).
- **Wrong owner class shows in `ecx`.** When every original caller passes `ecx = this` (or
  `&g_session`) to a "free"/other-class function, it is a member of that class:
  `AutomaticSkills::Complete` -> `CGameMode::CompleteAutomaticSkill` (fn_21406, exact),
  `IsNavigationActive` -> `CSession::IsNavigationActive` (fn_23579).

### 2.4 Steer the per-function budget with source form
Each form costs a different number of inline steps, with identical codegen. Change the form at
or before the site where the budget should run out.
- `Call("lit")` (implicit conversion to `const std::string&`) costs ONE MORE step than
  `Call(std::string("lit", N))`. fn_10362 LoadLikeList 65.2 -> 100 (6 implicit literals plus
  `count` declared before `goods`).
- `&*(v.begin() + i)` costs ~1 more step than `v.data() + i` / `&v[i]` / `.at()`, identical code.
  string_view forms overshoot. fn_03506 CActorNameCardHolder::Load 76.7 -> 100
  (`memcpy(&length, &*(input.begin()+offset), 4)` before assign 3).
- `x.assign(p, std::strlen(p))` gives the original's out-of-line `assign(ptr,n)` where `x = p`
  didn't. fn_22313 CLoginMode::SendMsg 72.1 -> 82.8.
- `s.clear()` / `s.erase()` instead of `s = ""` gives the inline clear (size=0, buf[0]=0) instead
  of an out-of-line `assign("", 0)`. fn_12750 45.2 -> 46.1.
- `vec.erase(v.begin(), v.end())` instead of `vec.clear()` shifted the budget (dtor, in-place
  entry, out-of-line size()) in fn_13435.
- `std::string(p, n)` where the original calls `assign`; `s + ".bmp"` where it calls
  `append(...,4)` (ToolchainResearch). Note matching-levers says `std::string(p, p + n)` calls
  `assign` and `std::string(p, n)` inlines construction: check which the diff shows.
- Removing invented temporaries before a call moves the budget point (Inl05).
- **Keep an inlined CRT helper out of line by making an argument non-constant at inline time.**
  With constant arguments the compares inside `memcpy_s` fold, the savings beat the threshold
  and it inlines; the threshold also grows with the function size accumulated so far.
  `memcpy_s(packet + 4, 24, target, std::min<std::size_t>(24, sizeof(target)));` has the same
  value but stays a call, as in the original (fn_45487 whisper case: -52 B and the tail merge
  after it restored; the inlined/called sets then matched: 32 `c_str`, 4 `_freea`, 7 `memcpy_s`).
  Read the per-site threshold, savings and accumulated size with
  `/d2inlinelogfull:<caller> "/d2inlinelogdetails:<callee>"`.
- Limit: K169 closed string-temporary FORM sweeps (named local, const&, static_cast, .assign,
  inline expression): whether a string dtor/assign is out of line comes from the budget; only
  use these forms on a diff-proven site.

### 2.5 Linkage prelude lines (`Source/Linkage/Source/<path>.cpp.h`)
Mechanism: per-TU explicit instantiations, force-included by `td check`:
- `template __declspec(noinline) <member>;` forces that instantiation out of line for the
  whole TU;
- `extern template <decl>;` keeps an instantiation out of line with no other side effects;
- `template __forceinline <decl>;` forces it in.
Rules:
- It is per INSTANTIATION, not per call site, and TU-wide. **Valid only when the original
  calls (or inlines) that member at EVERY site in the unit.** Check every call site in the TU
  (td disasm) first.
- Valid wins: fn_48402 `_Erase_head` `__forceinline` -> `noinline` 6.8 -> EXACT and fn_06044
  99.4 -> EXACT, 0 losses (K203). K397 for newly scored STL instances: forceinline callee
  (fn_06306/06307 `~list` via `_Free_non_head` 50.8 -> 100; fn_02527 `_Find_last` needed ALL
  four layers forced), noinline callee (fn_19421 vector copy ctor via `allocate` 59.1 -> 100;
  fn_23726 sort via partition/insertion/heap helpers 36.8 -> 93.2), noinline on an annotated
  user dtor (fn_03488 52 -> 100). `vector<RenderVertexPool::Vertex>::~vector` noinline helped
  fn_02161 go exact.
- Losers: map `_Find_lower_bound` (fn_17500 37.5 -> 34.4), `list::erase` (fn_17222 56.6 ->
  22.8, fn_17183 92.5 -> 76.1), `assign(const char*,size_t)` (fn_10362 65.2 -> 37.8, 5 exacts
  broken), `~basic_string` extern template over 113 units (101 unchanged, 12 worse, K69),
  `allocator::allocate` (breaks ctors sharing the allocator).
- **Remove-and-retune** (K46 -> K49): an override that "keeps the score" may hide a bigger
  gain. Removing the std::function noinline dropped fn_45488 55.2 -> 25, then three source
  fixes (address-taken `const std::int64_t& x = (std::max)(cur, max)`, default case moved to the
  original's position, per-case scoping) gave 98.4 (see the `default:` note in section 7).
  Counter-example: UIControl.cpp.h's
  `__forceinline` is real (CUITab::SelectIndex 100 -> 84.3 without it).
- The existing 440 noinline and 70 forceinline lines are all justified (K197, K207): don't
  re-sweep them.
- Mechanics: name the `.cpp.h` in `td check`; noexcept members need `noexcept` in the
  instantiation (C2382); constexpr container member instantiations (`assign<..., 0>`) placed
  before any implicit use trigger a spurious C4716: move them to the END of the .cpp.
- Duplicate per-key copies of a header template: delete plain `inline` copies; replace
  `__declspec(noinline)` copies with a prelude `template __declspec(noinline) <sig>;` (28
  `EncryptedName::Text()` copies, batches 33545/33547).

### 2.6 Include set per unit (K322, K328, K339)
- Adding `#include "Resource/Json/JsonCppLoader.h"` (pulls jsoncons) changes inline/COMDAT
  choices: once `jsoncons::json::parse` is instantiated, `~basic_string` becomes
  `jmp _Tidy_deallocate` and callers CALL `_Tidy_deallocate` (0x4f98a0) instead of inlining the
  dealloc body. EnchantMgr fn_05543 74.4 -> 92.1, fn_21253 91.2 -> 95.2.
- Unit-specific: across 154 units a net LOSS (one 99.8 -> 20.5). Test per unit, keep winners.
- Use it when the diff is "ours inlines the string-dealloc body where the original calls
  0x4f98a0". Forcing that from the linkage header instead is a big loss.
- Literals read from memory instead of immediates in inlined string copies = header-defined
  data in the original TU (ATL `statreg.h` made fn_22122 exact).

### 2.7 `~basic_string` rule
Only fix sites where ONE side has the inline dtor body (`cmp [s+14h],10h ... cmp 1000h ...
call ??3`) and the other a call. Predictor: string returned by a call -> usually called;
built inline (literal, ctor, assign) -> usually inlined. Named-vs-temporary is refuted. Never add
dtor noinline/extern lines unless the original inlines it nowhere in the unit.

---

## 3. Translation-unit composition moves

### 3.1 Move a caller so a callee stops being inlined (recipe 1)
- Symptom: the original calls a helper; ours inlines it, log says `(callgraph decision)`, and
  callers.py shows one of our callers is the helper's ONLY caller in its unit.
- Fix: move that caller (with its local enums/structs) to the unit holding the helper's other
  callers. The log flips to `(rejected)`.
- Proof: fn_21612 80.4 -> 100 (moved next to fn_21790, batch 33382); fn_21643 0.9066 -> exact.
- Variant: the helper's only other original caller is an UNREGISTERED function (gap in the
  OFFSET sequence, callers.py attributes it to a neighbour): register it (`td symbol new
  function 0xADDR`) and reconstruct it.
- Destructor variant: when the original calls the child's deleting dtor out of line, move the
  dtor to the unit with the child class's code and write `delete this->root` instead of an
  explicit dtor call plus sized delete (fn_45813 ~UITreeView 88.8 -> EXACT).
- Reverse (original inlines, ours calls): moving a function so it becomes a single caller.

### 3.2 Merge units whose addresses interleave (recipe 2)
- Within a unit the exe orders functions by METHOD NAME, then class. Interleaved addresses of
  two of our .cpp files = one original unit.
- `td maintenance submit --files <kept.cpp> --delete <removed.cpp>` (naming the deleted file in
  `--files` errors ENOENT).
- Proof: ModelResourceV2.cpp -> ModelResource.cpp, 4 functions +1.4..+4.0, 0 exact lost.
  ReadVersion3 needed `ModelNode* const& node = *it` to keep its size.
- Misplaced function variant (K41): a function whose address lies INSIDE another unit's
  contiguous block belongs to that unit (DecodeSprite -> SpriteAtlas.cpp; fn_01828 87.2 -> EXACT).

### 3.3 Split a unit when same-TU callee bodies let the optimizer cache a global (recipe 2b)
- Symptom: the original reloads a singleton/global (or keeps EH states around an inlined
  `GetInstance()`) after calls; ours keeps it in a register, because the callee bodies are
  visible in our TU and proven not to write it.
- Scratch-delete test (K22): delete the same-unit callee bodies (keep declarations). Target
  +5 or more -> bisect the callee and split the original's contiguous address block into a new
  unit (linkage `.cpp.h` copy, same shape, cross-unit accessors made `inline` in the header).
  Target drops -> the original inlines it, don't split.
- Verify (a) the callee is OUTSIDE the target's contiguous block, (b) the gained instructions
  exist in the original (fn_06203 was a false positive: `sar` where the original has `shr`).
- Proofs: ClientMessenger -> EquipmentProperties (fn_05620 77.0 -> 93.7, three exacts);
  WorldViewMgr.cpp (fn_04376 69.9 -> EXACT); GameModeActorPick.cpp (fn_21328 78.5 -> EXACT).
- Best candidates: callees returning a struct or string BY VALUE (GetEquippedItemAt,
  SkillUseTextPercent/Flat). Hit rate is low (2 of 327 targets), test every move.
- `/EHsc` nothrow inference: one opaque out-of-unit leaf restores EH frames, so a missing TU
  split can look like a wrong EH flag.
- Gate rejects `extern` declarations inside a unit: put them in the subsystem header.
- A split that changes codegen is "function work": submit under the function's task id.

### 3.4 Limits
- Early TU moves done WITHOUT the inline log were 4/4 net losses (fn_03506 76.7 -> 23.3);
  each unit's prelude encodes per-TU choices the moved function doesn't share.
- K215: of 22 (function, helper) pairs, only 5 fit the single-caller pattern and all 3 moves
  prototyped lost ~-24 net. Treat unit membership as closed on current main unless the log and
  callers.py both prove it.
- Definition ORDER inside a .cpp changes nothing (K310).
- Orphan copies (no xrefs, body inlined elsewhere) are normal .cpp functions; making them
  inline or moving them to a header drops the copy (NaviNpcLook -43, UIWindow::Destroy -36).

---

## 4. Scoring STL/template instances

- `// OFFSET` + `// FUNCTION` directly above a `template <> std::X<...>::member() { <body copied
  from MSVC 14.29 header> }` binds (td binds to the compiled function starting within 12 lines).
  A bodyless `template ...;` never binds; struct wrappers score the wrapper. WhisperBlockMgr
  fn_47696 78.0 -> 96.8, fn_47701 66.3 -> 93.0.
- Members defined inside the class in the header are implicitly inline: write `inline`
  explicitly (GPak fn_05093 69.8 -> 100, fn_05132 66.3 -> 100).
- Twins that SOME callers inline: write `inline template <>` (34 iterator `operator++` exact;
  callers keep inlining AND the COMDAT is emitted). If no caller inlines it, `inline` can stop
  emission (fn_17866, fn_03495): use the plain form. A plain specialization makes every caller
  call it (iterator `operator++` -20 exacts, ~UIWindowMgr 100 -> 75).
- Member templates need two `template <>` lines; protected return types need a trailing return
  type; private `_Mybase` needs an alias; keep `constexpr`/`noexcept` exactly; move a
  definition above any specialization that instantiated it (C2908/C2910); compiler-generated
  members can't be specialized (C2995). Never copy header comments or
  `_ENABLE_STL_INTERNAL_CHECK` blocks.
- Inline/out-of-line mismatches inside these instances: fix in the same prelude (2.5, K397).
- Symbol-record fixes for STL-body functions (K162/K173): when a `// FUNCTION` sits on a wrapper
  whose original address IS the STL body, fix the record: `td maintenance symbol <id> --size N
  --decorated <mangled name from our .cod PROC line>` (fn_47693/47696-47701 35-77 -> 65-90).
- **C array instead of `std::array` for non-trivial elements** (6g): when the original dtor/ctor
  calls `eh_vector_destructor_iterator`/`eh_vector_constructor_iterator` directly,
  `std::array<std::string,N>` -> `std::string v[N]` (fn_47692 76.9 -> 100). The reverse also
  happens: fn_08774 proved the original uses `std::array` (it emits `~array`), check which.
- Rebasing prelude patches: after a conflict at the file end, re-check that every block still
  has its leading `template <>` line (K368b lost 13 exacts silently).
- Measuring new preludes: name the new `.cpp.h` AND the owning `.cpp`, `git add -N` them,
  measure the baseline in a second slot (`git stash -u` fails with intent-to-add entries).

---

## 5. Locals and temporaries

- **Remove locals/temporaries the original doesn't have** (recipe 4): fn_10762 90.8 -> 99.95
  (read `text[position]` directly), fn_17556 10.1 -> 16.0 (recompute corner positions in each
  SetPoint), fn_19771 34.9 -> 37.3 (drop `height`). Remove invented helper boundaries too.
- **Cached field local vs re-read** (K44): only when the original's disasm reloads
  `[reg+off]` at each use (fn_11353 88.7 -> 91.6, fn_19566, fn_46216, fn_19144). Over 235
  cached locals, most LOST heavily when removed (fn_01839 99.4 -> 18.4): count the field loads
  first.
- **Constant global copied into a local** gets spilled; read the constant inline so MSVC reloads
  it (fn_12602 69.0 -> 69.9). ConstLocal limit: only when the original RELOADS after a call; in
  short math functions the local is correct.
- **Hold a value in a NAMED TYPED LOCAL** (PLAYBOOK lever 7): `HRESULT hr = Direct3DCreate9Ex(...)`
  instead of inline in `FAILED(...)`; `auto cookie = ...`; three 99.7 -> 100 merges. Use when
  0.1-0.3% off and the difference looks like operand order of an inlined call.
- **Read a constant address through a SMALL LOCAL AGGREGATE** (1-element array, `std::pair`,
  `std::array`): `char* buffers[1] = {s_buf}; _itoa(v, buffers[0], 10);`. The value becomes
  constant only after SROA, which renumbers temps. fn_17181 exact (unit 7/7), IntToString exact.
- **Cache a repeated global load in a loop-local**: with a third use the allocator stops spilling
  across a call (fn_10763 +20.9 points, net zero bytes).
- **Loop-scoped member/container alias** (K165/K171): `auto& items = this->m_items;` scoped to
  EXACTLY one loop when the original keeps `lea reg,[this+off]` live across it (fn_09662 86.2 ->
  95.4, fn_21257 82.9 -> 91.8). Never function-wide; hit rate ~1 in 65 loops.
- **Local reference alias pins a base register** (`State& s = this->state;`); caching a global
  pointer (`CMode* mode = g_modeMgr.currentMode;`) is the mirror case. Read the original's
  addressing to decide.
- **Copy a parameter to a local at the top** (6p) when the original loads it into edi/esi at entry
  (fn_23815 93.8 -> EXACT, with `talks.clear()` after last use). Doesn't carry over to scalar
  params (only a two-word by-value span showed it).
- **Pass a call result straight into the argument list** (6h): `ActorNameColor(actor->
  GetEffectiveJob(-1), aid)` when the original calls it after pushing later args (fn_46324 96.1
  -> EXACT). Inverse: use a local if the call precedes all pushes.
- **Named local when the original materialises a value before the pushes** or doesn't
  reassociate: `const std::size_t packetSize = length + 4; char* packet =
  static_cast<char*>(_malloca(packetSize));` gives the original's `lea eax,[len+4]; lea
  ecx,[eax+8]`; without the local MSVC folds to `lea ecx,[len+12]` (fn_45487, two sites).
- **Local copy of a parameter instead of reassigning it** when the original keeps the value in
  a stack slot, not a callee-saved register: `int skillLevel = argument3;` (fn_45487
  MM_USE_SKILL, batch 34212). Reverse: the original stores a full 32-bit result straight into
  the parameter's incoming home -> the source reused the parameter (`argument2 = 4 + count *
  4;`, REQ_SELL block became instruction-identical).
- **Evaluate `rand()` inside the call argument** in the original's order (0.79 -> 0.99).
- `timeGetTime()` straight into the call: BuildLegacyActorEntryPacket 95.6 -> 98.1, but per
  function only.
- **Hoist a call out of the argument list to UN-merge tails** at exactly the sites where the
  original calls it before pushing the outer call's other args (`{ const char* text =
  LookupMessage(X); SendNotice(..., text, ...); }` at 13 sites: 46.8 -> 49.4). Classify a site by
  counting outer pushes after the lookup call (3+ = early). Not a sweep (K242).
- **String temporary slot count follows LIFETIME** (K24): two temporaries alive in one
  full-expression (`a = F(...), b = F(...);`) give a second slot; copy the exact sibling's form
  (fn_21309 74.7 -> 98.6, frame back to 0x78). Reverse: an extra slot often comes from a
  NON-string local declared in a block; declare it at function scope (fn_21691 92.4 -> 98.8).
- Folding string/class temporaries into calls always loses heavily: the original keeps them named.
- Uninitialized local in the original (`int emotion;` not `= state`) when constant-folded tails
  merge where the original's don't (CNpc::SetState 0.48 -> 0.995).

---

## 6. Statement and declaration order

- **Field copies that come from MEMORY LOADS keep source order** (recipe 5): fn_20137 -> 99.5
  (copy x,y,z, not y first). Constant stores, computed float stores and commutative operands are
  scheduled by MSVC (K144/K149/K158: closed as a sweep; only plain field-to-field copies).
- **Hoist a pointer-field load by moving its declaration** (6): `auto* camera = mode->camera;`
  above `vector3d light{}` (fn_21185 84.1 -> 85.6). Declaration order only matters for STACK
  locals (arrays, spilled values); when the original's array slot order differs, reorder the
  statements that first compute/use them (fn_19886 68.8 -> 70.5).
- **Declarations order of locals computed before an inlined helper** changes operand order inside
  it (read `quad.image->surface` into `texture` before `image = quad.image`: fn_10110 exact).
- **Result in the wrong register** (6n): declare an early zero-initialised local
  (`const char* jobTabs[4] = {};`) just before its first use so eax is free (fn_13810 85.3 ->
  88.7). Rare; scattered eax/ecx swaps are register allocation.
- **Constructor arguments evaluate right-to-left; braced `{a, b}` left-to-right**: switching fixed
  a width/height read order (+2.4%).
- **Accumulation order of a stepwise sum** (K240): `int end = bytes; if (...) ++end; end +=
  absolute;` (fn_11260 87.9 -> 91.9; the other order 55.7). One-off.
- **Float operation order is real** (not associative): match `(end + 1.0f - start)` vs
  `(end - start + 1.0f)` exactly (fn_16922).
- **If the call order contradicts our declaration, fix the declaration and every caller.** Never
  swap call arguments to match bytes (one merged "exact" sprintf'd into a 32-byte buffer).
- Statement order of independent stores to distinct globals and of register-resident locals is
  byte-identical (closed).

---

## 7. Control flow and exit shape

- **Ternary argument -> `if` overwriting a pre-initialised local** (6b): `int s = A; if (cond) s =
  A2; Call(s, x);` when the original selects with cmov BEFORE loading other args (fn_22650 96.5 ->
  98.6, fn_22651, fn_11266).
- **Duplicate a shared tail call into both arms** (6c) when the original loads the callee before
  the if/else (fn_09598 97.6 -> 97.9).
- **A switch case should `break` into the shared tail, not repeat it** (6o): fn_13563 88.5 ->
  96.7, size exact. Only when the diff shows a missing/extra tail (our compiler merges tails on
  its own).
- **Tail-merge GROUPS, not placement** (K100): fix which cases share a tail; where the shared block
  sits is the compiler's. Reverse (K91): give a case its own call block where the original has one
  (OnProcess 34.4 -> 34.8).
- **`break;` vs `return 0;` out of a big switch is NOT the same to MSVC**, even when the switch
  is followed directly by `return 0;`. The two give different edges into the shared return
  block, which decides the cross-jump groups, which block hosts the shared return, and spill
  placement. fn_45487 (52,956 B, ~430 exits): all exits as `break` restored the original's
  `LookupMessage`/`SendNotice` call counts (49/48), batch 34166; flipping three of them back to
  `return 0;` took 0.3323 -> 0.7679 (batch 34212; one flip alone 0.33 -> 0.69). Method: scan
  exits one at a time, then pairs, score each; only flip exits at main-switch level (not inside
  a nested loop/switch, no live destructibles: section 13). Re-run old candidates on every new
  best. This is a score-judged neutral choice, not evidence of what the source had.
- **One shared error block reached from N conditions = N identical source blocks**, merged by
  the compiler; `||` or a flag doesn't reproduce it (fn_45487 MAKE_GUILD, swap-equip merchant
  checks, USE_PACKAGEITEM, SEND_MAIL, CLOSE_STORE). Same for if/else arms with a common tail:
  give each arm its own copy so the call isn't the arm's last statement and isn't sunk; the
  late cross-jump then merges the tails as in the original (TOGGLE_PLAYERGAGE).
- **Early return enables call sinking.** One call with phi arguments in the original
  (`cmp / jne / jmp`, then a single `call`) needs a join whose ONLY predecessors are the
  calls: `if (!enabled) { return 0; } if (a) F(x); else if (b) F(y); else F(z); return 0;`.
  Wrapped as `if (enabled) {...}`, the false edge is a fourth predecessor and nothing sinks
  (fn_45487 MM_QUAKE, GameMode.cpp:1807).
- **Packet header `{id, len}` built in one go**: the original builds the 4-byte header in a
  stack temp and copies one dword. `const std::uint16_t header[2] = {ID, static_cast<
  std::uint16_t>(length)}; std::memcpy(packet, header, sizeof(header));` (or the inlined
  `memcpy_s`); two 16-bit stores into the packet don't give it (fn_45487 BATTLEFIELD,
  BROADCAST, CLAN, both barter purchases). Related: variable-length packets re-read the length
  from the packet for `Send` (`movsx [pkt+2]`); packed packet structs sized to the original's
  frame slots instead of raw byte arrays.
- `mov byte [eax],0; lea eax,[eax+1]; sub ecx,1; jne` is `SecureZeroMemory`.
- **`vector3d{}` vs `{0.0f,0.0f,0.0f}` only at sites the original merges**: identical arguments let
  MSVC merge them (CGameActor::SendMsg 18.5 -> 22.5). All sites lost (PlaySkillEffect 63.1 ->
  19.0). If the original stores zero to a stack temp and reloads before xorps/movq,
  `{0.0f,...}` already matches.
- **Write identical early returns like their siblings** so MSVC tail-merges them.
- **Else-if chains of identical calls -> separate `if (...) { call; break; }`** changes which
  branch is tail-shared.
- **if/else-if chain on one variable -> `switch`** where the original compare-jumps (+0.2 on 45 KB).
- **Put the original's first branch first** (6k): invert the condition (fn_06201 92.1 -> 99.0).
  Usually compiler-decided (identical hashes in fn_10912/fn_21332): rare.
- **Hoist a store both branches make into its own if after the block** (6l): `if (kind == 0) f =
  100; else f = 130;` (fn_20175 95.3 -> EXACT).
- **Several branches store the same member: compute a local, store once** (6s), writing each range
  test in full (`job >= A && job <= B`) instead of a precomputed bool (fn_24221 81.4 -> EXACT).
- **Nested `if (found) {...}` with one trailing `return` vs early returns**: pick by the original's
  exit layout. **Single shared cleanup/exit** (flag + break) instead of returning from inside
  string-owning scopes (fn_06194: the original shares one cleanup across 7 exits; size fix).
- **`if` wrapping a loop body vs `continue`**: `continue` added an EH state in fn_13426.
- **Clamps**: `std::max(0, expr)` -> `int x = expr; if (x < 0) x = 0;` (xor + cmovns; fn_12232);
  `std::min(a,(unsigned)b)` gives `cmovb`, ternary gives a branch; match the original.
- **`if (on == true)`** where the original does `cmp BYTE PTR [...],1`.
- **Hoisted load then `push reg` vs `push 0`**: write one `list.empty()` arm as
  `static_cast<int>(list.size()) == 0` (same cmp, different IR; fn_01854).
- **Constants pre-multiplied in if/else chains** (`sector = 0/5/10/15/20`) instead of an invented
  `Category()*5` helper (fn_02404).
- **Reshape a small INLINED helper to fix a big caller** (K117): rewrite the helper in its exact
  sibling's shape (success first) (fn_06581 49.4 -> 61.4).
- **Inlined callee + caller are one body: change both halves together** (K45: CherryBlossom and
  Level99Orb2 pairs all EXACT). If the original used different register strategies for the inlined
  and standalone copy, no single form satisfies both.
- Compound-condition shape (De Morgan, nested ifs) gives the same hash; only clause order changes
  code, and every reorder tried lost (K153). `case` value order doesn't matter; identical case
  bodies merge and can't be unmerged.
- **`default:` position: the sources conflict.** PLAYBOOK lists it as closed (MSVC lays bodies
  out by case value; 11 synthetic compiles changed zero bytes). But K49 moved `default` to the
  original's position (between MERSOL and ABR) as one of the three fixes that took fn_45488 to
  98.4. [INFERENCE, unverified] Reconciliation: position alone is inert in simple switches, but
  can matter when cases have their own scope blocks (fn_45488 also got per-case scoping) or
  when `default` shares or falls through into a neighbouring body. Don't sweep it; try it only
  together with per-case scoping, on a switch whose default-body placement differs in the diff.
- Real logic fixes (`continue` -> `break` fn_06194 41.6 -> 45.0; missing `break`; wrong job IDs;
  wrong constants; shared effect object + precomputed expiration in fn_21953) are always
  submittable (section 18).

---

## 8. Loops, induction variables, element addressing

- **While loop with the iterator declared outside** (6i): `auto it = m.begin(); while (it !=
  m.end()) {...; ++it;}` when the diff shows a different loop shape or iterator slot (fn_10560
  78.9 -> EXACT). Not as a blanket rewrite (fn_07950 60.1 -> 41.8), not in loops with `continue`.
- **`++it`, not `it++`** on container iterators (post-increment called out-of-line
  `operator++(int)` plus spills).
- **Up-counting index loop through a local base pointer** (6r): `T** children =
  this->spatial.children; for (int i = 0; i < 4; ++i) ... children[i]` (fn_17660 82.4 -> 86.0).
  No per-element local.
- **IV fusion**: MSVC fuses `base + offset` into one pointer IV when `offset += step` is in the
  for-increment. Advance the offset in the body, or write `base + x*step` in each branch with no
  shared `pixel` local (fn_02111 exact).
- **Index-based loops** (`index = 3*(w*y + x)`, `i*8+17`) instead of running pointers; let the
  compiler strength-reduce.
- **Loop over an array to zero it** when the original shows a counted loop: `for (auto& c :
  corners) c = vector3d{0,0,0};` (fn_19866 64.1 -> 66.9). One-off.
- **Zero-initialised vector types**: `ZeroVector3d v;` vs `vector3d v{}` anchor strength-reduced
  pointers differently; arrays of a ctor type block vectorization (`/Qvec-report:2`). Try both
  (fn_19890 exact; only 2 wins in a sweep).
- **Read a value into a local before an `i % 5 < 4` branch** (fn_19915).
- **SIB base/index swap via element-access form**: one `[ecx+eax+0x18]` vs `[eax+ecx+0x18]` in
  an inlined `string::swap`: `(lines.begin() + index + 1)->swap(remaining)` instead of
  `lines[index+1].swap(...)` (fn_10901 99.89 -> EXACT). Change only that one statement; the
  neighbouring access that already matched keeps `operator[]`. Generally SIB order is register
  allocation (SibOrder: `a[i]`, `i[a]`, `*(a+i)` all identical): use this only for the
  operator[] vs iterator distinction.

---

## 9. Commutative operand order and register choice (temp numbering)

MSVC picks operand order and two-address destination from its internal temp numbering over the
WHOLE function. Levers that change numbering:
- declaration/load order of locals computed before an inlined helper (fn_10110);
- a 1-element local aggregate read of a constant pointer (IntToString, fn_17181);
- loop invariants kept in a **local array/struct** (`const DWORD masks[3] = {r,g,b};`) instead of
  scalars (fn_02109, fn_02110);
- `const float*` params typed as **struct references** (`const vector3d&`, `const ray3d&`) with
  `.x/.y/.z` access (fn_02020);
- seesaw (two inlined copies flip opposite ways): combine one phase-flipping change (`x = cond ?
  TRUE : FALSE`) with one per-copy change (`const char* file = "..."; path = file;`) (fn_01949);
- **count the symbols**: sweep 1..40 dead `int` locals; if only the count matters and every fixing
  count breaks another byte, the original had FEWER locals: inline redundant named locals
  (fn_08219). (Dead locals for single-site swaps otherwise don't work: 60 placements in one
  function changed nothing. Exception: in unrolled loops, large numbers of dead locals sometimes
  flipped the loop order, per matching-levers section 1.)
- restore the **full upstream text** of vendor/library code, including its control-flow shape
  (fn_04411 DecodeBase64; section 17);
- loop variable type `int` vs `DWORD` renumbers temps (fn_02111).
- Return type: first load in ecx in the original vs eax in ours, nothing returned -> the function
  returns `void` (fn_02122).
Everything else in this class (lone SIB swaps, esi/edi swaps, `[eax+edi]` vs `[edi+eax]`) is
register allocation: leave it.

---

## 10. Types, widths, signedness

- **Fix the type, not the shape.** `shl 7`/`setne`/`movzx` -> `bool`; `cmp/jz` instead of signed
  compare -> unsigned; `sar` vs `shr` -> signed vs unsigned. A 16-bit field read into an
  `int16_t` local fixed a cascading 1-byte shift (0.69 -> 0.95).
- **Store width** (6j): drop `const int x = word;` and write `item.field =
  static_cast<short>(word);` at the store; `movzx`+`movsx` means a `short` local (fn_21585 88.6 ->
  EXACT). Rare.
- **Counter width and signedness**: `std::size_t` -> 64-bit signed counter changed xorps/movlpd
  zero-init, add/adc chain and a signed three-way test.
- **Signedness of a lookup key** (K116): a mismatch with the map's key type makes `find()` convert
  into a temporary, the slot the original writes. Type the local (`int variable;` against an
  `unsigned int` map), not the map key (fn_06197 64.8 -> 94.4; fn_23333 75.6 -> 82.4 with an
  `unsigned short` loop index plus an `int` helper param). Wins come from loop counters and
  inlined-helper parameter widths.
- **Zero-extended value kept wide, used narrow**: `const int x = static_cast<std::uint16_t>(
  ...)` instead of a `uint16` local when the original keeps the zero-extended value in a
  register and compares/stores it in 16 bits (fn_45487 MEMBERPOS/POSITIONINFO, USE_SKILL).
- **Bool-cached flag**: `(flags & 0x40000)` folds into `test [mem],imm`; the original's `and
  eax,0x40000` likely comes from a bitfield/typed member (header change).
- **Struct refs vs float pointers** (section 9).
- **Named fields vs arrays**: 16 bytes copied as four dword `mov`s = named `card0..card3` fields;
  an array becomes `movups`. `/GS` placement: subscripting an array member of a local struct
  pulls it next to the cookie; named scalar fields restore the order (12 UIEditCtrl exacts).
- **Anonymous unions used as field aliases: remove them** (K375). A defaulted copy at ~80-85 with
  every field copied twice = invented union; replace with the one real field (fn_05419,
  fn_21567, fn_04369 -> exact). Keep the field's real type.
- **Container types from call targets**: xref the original target and find a known-typed caller
  to recover the real type (`map<int, unsigned long>`).
- **Wrong callee overloads / forwarding**: assign via `assign(ptr,len)` where the original does,
  not `operator=(const string&)` (fn_21434).
- **Frame off by 4 or 8 is a type lead**: `BITMAPINFO` vs `BITMAPINFOHEADER`, an 8-byte by-value
  param creating an int64 temp hole.
- **By-value class params load late under /EHa** (non-aggregate `string_view`, `pair`); a plain
  aggregate `{ptr; size}` loads early.
- Banned: narrowing a type the programmer would declare `int` only to shift registers (fn_13810
  rejected).

---

## 11. Zero-init and store forms

- **Member-by-member zeroing** (6d): `m = {}` -> `m.x = 0; m.y = 0;` when the original uses `xor
  eax,eax` + dword stores (fn_17086 95.9 -> EXACT; fn_14556 88.2 -> 97.1).
- **Zero only element [0]**: make the member a small struct with an NSDMI on its first field only
  (`struct { float r = 0.0f; float g; float b; }`) (fn_20362 96.2 -> EXACT; every array form
  failed).
- **NSDMI zero-initialisers emit movq** (HEADER_INIT): header change, check includers.
- **Compound form**: `r.left -= x;` instead of `r.left = -x;` (fn_01785).
- `char buf[N] = "";` then `memcpy` then `buf[N-1] = 0` reproduces a zero-fill `= {}` elides.
- `strcpy(text, "")` to clear a buffer instead of a zero assign (99.7 -> 100).
- Small packet structs: `= {}`, `{}`, `T()`, memset, per-field, NSDMI all compile identically
  (K137); don't sweep.

---

## 12. Stack frame levers

- Declaration order does NOT change the layout: arrays/address-taken structs next to the cookie
  (smaller nearer), then 4-byte scalars, then 8-byte; within a group the most-used (loop-weighted)
  gets the highest address. Slot mismatches signal a different shape, type or size.
- **Narrow a local's scope to the case that uses it** (6f) when the diff shows mismatched offsets
  (fn_12947 98.8 -> EXACT). On frames that already match it lost every time; never move a local
  with a destructor into a narrower block unless the original has an EH state there.
- **Scope blocks change slot sharing**: `red, green, blue` plus the draw call in its own `{ }`.
- **Function-scope declarations** (old style, at the top) fixed slots where block-scoped didn't
  (fn_01839).
- **Scope a checked class-type value to its `if`** (6q): `if (std::optional<T> v = Find(id))`
  (fn_06536 97.5 -> EXACT). For ints/pointers it does nothing; for class types it adds an EH
  state, so only when the original shows one inside the `if`.
- **/GS frame order follows the local's TYPE** (K05): an array of a class type with a base class
  and user ctor counts as a buffer next to the cookie; a standalone POD struct moves it (fn_45842
  75.8 -> 86.0 -> EXACT after re-trying earlier idioms). Re-try failed idioms after a frame fix.
- **`$GSCopy` slots** (/GS copies of pointer params) cost slots no source local controls; check
  the listing before removing a local to shrink the frame.
- **`__declspec(safebuffers)` is legit** wherever the original has no `__security_check_cookie`
  (removing it: fn_23600 100 -> 93.8).
- **Aligned frame (`and esp,-16`) comes from an XMM spill** (6m): replace a `vector3d` temp with
  separate scalars and brace-built args (`vector3d{a.x + offX, a.y + 0.0f, a.z + offZ}`)
  (fn_19984 64.6 -> 83.8). Only when the prologue differs.
- **One odd line out in a uniform table** (K319): an `OBFUSCATE_TEXT(...)` among
  `OBFUSCATE_ARRAY(...).Text()` neighbours added 16 B of frame (fn_24178 93.1 -> 95.1).
- **A `volatile` local disables temp-slot sharing** (156 -> 304 B): treat any porter-added
  volatile as suspect and remove it (Ord04 +0.9).
- **Crossed disp8/disp32 slot** pays only if the rest of the frame doesn't move.
- The frame-size first-divergence class is otherwise closed (K258, K265): deltas are spills and
  temp slots with no source-visible local.

---

## 13. Exception handling levers

- **`noexcept` on a ctor** whose original FuncInfo has the nothrow bit (EHFlags bit 2) and whose
  body can't throw: fn_07988 ModelFace -> EXACT, fn_12509 95.3 -> EXACT. Spot it from `reloc +0x6
  __ehhandler$...: different EH code or metadata` at equal size. EH states around `new T[]` with
  no state in the original also point to a noexcept ctor/dtor.
- **Oracle**: the original CALLER's frame size proves the class is noexcept (C3dModelResV1::Load
  `sub esp,0x188` matched only with noexcept).
- **Pair cost**: it re-lays out EH in every constructing function (4 functions in
  ModelResource.cpp lost while becoming structurally right). Submit all affected units together
  (section 19).
- **User-declared destructor where ours is implicit**: an empty `~Derived() override {}` when the
  original's inlined dtor stores the derived vptr then the base vptr (fn_05604 76.8 -> 81.2;
  `CEquipmentAttachable` user-declared inline virtual dtor, batches 33678-33681).
- **Out-of-line `X::~X() = default;` is user-provided** (vptr store at entry): if the original has
  none, declare it in-class `~X() override = default;`. In-header `~X() override {}` restores
  inlined base/member dtor chains.
- **Per-unit exception model from FuncInfo flags**: EHFlags = 1 (FI_EHS) means `/EHs` (compile
  shape 15). ConcurrencyResourceManager fn_25441 82.8 -> 97.8, fn_25504 -> EXACT. Under /EHs use
  `__declspec(nothrow)` not `noexcept`. compile.json changes need a direct maintainer commit.
- **`break;` inside `case X: {...}` while destructibles are alive** adds a NULL unwind entry; move
  the `break` after the brace. Same for early returns.
- **A funclet calling a class dtor where our header has loose fields** = missing member type.
- **A hand-inlined project helper** means the original called it: call the helper.
- **Funclet-body compares** (fn_05738, fn_22599, fn_21286, fn_06201, fn_08774): the checker
  follows funclet jmps and compares the dtor body unless the dtor symbol is known at the
  original's address. These are STL inline decisions, not steerable from the unit's source.
  Tool: `_work/mx65/ehwalk.py`.
- Matching the unwind-state COUNT alone doesn't raise the score (K188).

---

## 14. Float and constant levers

- **.rdata "globals" are literals** (`__real@` folds: 0.1 @0x010df4ec 186 refs,
  g_projectionDepthOffset, g_effectIconRadius, ...): write a plain literal; td matches by content.
  A real global lives in writable `.data` or is written somewhere.
- **Original LOADS 0.0 from memory** where a literal gives `xorps`: read the existing named
  `g_zeroValue` global (fn_19914 88.9 -> 93.3). Same for other constants the original loads where
  a literal becomes an immediate (fn_19886 read three .rdata floats).
- `g_emptyText` (0x010d4ee8) is MSVC's folded `""`: write `""`, don't define it.
- **Float add form** (`movaps; addss [mem]` vs `movss [mem]; addss reg`) is spill-vs-register;
  operand order, `+=`, temporaries and escape tricks don't change it (EscapeTest refuted).
- **Float operation order** is real (section 6).
- **x87 leaf intrinsics** (`fld; fsin|fcos|fsqrt; fstp`) need their own unit with shape 0 +
  `/arch:IA32 /fp:fast` (ClientTrig.cpp, shape 14): fn_02038/39/40 52-64 -> 100. Mixed
  x87-in-SSE2 functions (fn_02033/02034) can't be fixed by flags. `__asm` is banned.
- `/arch`, `/fp`, `/Qvec-` per unit otherwise closed (K309).

---

## 15. Class layout levers

- **Split a class's members into named sub-structs** (6u): put ctor/dtor-relevant members
  (virtual-dtor members, strings) directly in the class, keep FP-read fields behind named
  sub-structs (`RenderPlacement placement`), and let functions take a local reference.
  CRenderObject ctor fn_20991 87.1 -> EXACT, dtor fn_20998 77.8 -> EXACT, 0 other changes.
- **Named sub-object vs direct member changes FP scheduling** even at identical offsets; bisect
  which fields moved in/out of a named sub-object.
- **Keep the hot struct's NAME when splitting** (K90): the part scheduling-sensitive functions
  read keeps the original member name; retype aliases, never expand them to full paths (-217).
- **Delete invented forwarding overloads** (recipe 10): `// INLINED` overloads that just forward
  to a same-name overload; rewrite call sites to the real overload (fn_21323 size matched;
  scorer-blocked but accepted). Keep forwarders carrying their own `// FUNCTION` id.
- **Write a cleanup loop inline instead of a static helper** (6t) when a sibling method does
  (fn_02161 CRenderer ctor 83.0 -> EXACT).
- **Copy the idioms of an EXACT twin** (6e): `erase(begin,end)` vs `clear()`, `if` clamps vs
  `std::min/max`, `switch` vs if-chain, no redundant `= 0` (fn_13435 60.9 -> EXACT); `ReadSigned`
  helper as in `GetFieldUIntMap` (fn_48380 79.0 -> EXACT).
- **Bitfield/typed member** for flag tests and **pointer member vs array element type** when the
  original re-adds `this + slot*0x15c` at each use (fn_12652) are header-level type leads.
- **Library vs local helpers**: local copies of helpers that exist elsewhere,
  `push_back(std::move)` vs `emplace_back`, file-local getters vs `Singleton::GetInstance` made 11
  functions exact (callee identity).
- **Lambda/functor helpers**: `LEA ECX,[EBP-0x39]` before each helper call = out-of-line lambda
  `operator()` with an empty `this` (fn_24178; maintainer-level refactor).

---

## 16. Symbol database and annotation levers

- **Placeholder names block binding** (`SlotNN`, `Sub<addr>`, `<Thing>_<addr>`, wrong class):
  prove the real name (vtable slot + RTTI, or byte match vs our .cod) and have main run `td
  maintenance symbol <id> --decorated <real>` (six OnWheel overrides -> 100, zero source changes).
- **Wrong DB decorated name** (invented param types): the function never appears in `td check`;
  correcting the name can make it exact.
- **Unnamed STL helpers (`sub_<ADDR>`): identify by compiling the instantiation alone.** Put
  `void* (*volatile p)(size_t) = &std::_Allocate<8>;` in a scratch .cpp, compile it with the
  unit's shape flags plus `/FAsc` (taking the address emits it at `/Ob2` with its own
  helpers inlined; `/Ob0` gives a different body), and compare with `td disasm` (relocs
  masked). fn_07302 `sub_718EF0` (73 B) = `std::_Allocate<8,std::_Default_allocate_traits,0>`,
  fixed with `td maintenance symbol --name --decorated`. Keep the unit: the linker keeps one
  COMDAT copy, and the address between two functions of a unit (here
  `MonsterSkillEffects.cpp`) says which object it came from, not where the template belongs.
- **Symbol size vs trailing int3** (K357/K393): extending a symbol over MSVC's 0xCC after a final
  noreturn call equalises sizes; only when >= ~98% AND the rest truly matches (compare bytes
  yourself with relocs masked). 24 of 83 gained, 58 lost heavily. Test in a local copy of
  `.td/symbols.json`, apply winners with `td maintenance symbol --size`. Fill null sizes from the
  original's `ret` offset.
- **Stale improvable scores** (K202): resubmit the UNCHANGED unit (`td region claim`, `td
  submit <taskIds> --files <unit.cpp>`) to refresh (ClientSin/Cos/SquareRoot/DecryptPakData ->
  100). Re-run after big merges. On Windows pass git `--since` without shell-quoted quotes.
- **Annotating registered functions** that already have an out-of-line definition (`// OFFSET` +
  `// FUNCTION`): scores directly (K226 seven exacts, K227), but needs task ids from the
  maintainer; maintenance rejects it.
- **Unregistered functions** in a unit (gaps in OFFSET sequence, e.g. 0x008A9480, 0x00960F90):
  register and reconstruct (also restores multi-caller conditions, 3.1).
- **Server record fixes**: stale `func_status.file` vs `symbols.unit` produce false "removed"
  regressions; admin fixes both.
- **Identical-COMDAT folding** (`_Find_last<H>` vs `<I>`) is not a type mismatch; ignore.

---

## 17. Library code: use the upstream source

Write recognisable library code exactly as that version's upstream text, including hand-unrolling
and plain loops: RC4 44.4 -> 64.1 (OpenSSL rc4_enc.c), ShaTransform 89.0 -> EXACT (SEAL g()),
BuildSboxLookup 84.2 -> EXACT (MacGuffin), DecodeBase64 (full upstream helper shape). Identify by
constants (crc32 0xedb88320, MD5 T, SHA1 K). Exception: Lua lcode.c scores lower pristine.

---

## 18. Real logic differences

- Compare the decompile branch by branch against `td disasm`. Found: not-found path returning a
  copy instead of `{false, std::vector<T>()}` (fn_05369 67.7 -> 88.8, fn_05370 72.6 -> 81.3);
  float add order; `continue` vs `break`; missing `break`; wrong job IDs; wrong colour constants;
  shared effect object across timer branches (fn_21953).
- Yield is low: ~230 manual audits found 2 bugs; an automated diff of call targets, immediates,
  message ids and constants over 971 functions found none (K19). Best place: low-scoring SMALL
  functions. Always submittable, but not a score lever below ~80%.

---

## 19. Submission mechanics that protect the score

- **Regression gate has zero tolerance**: any merged function whose score drops, or whose code
  changes at equal score, returns the batch. Check `--includers --json` before/after header changes.
- **Solve the pair**: if a fix moves a neighbour, `td check` the whole unit and fix both; if both
  can't improve, write a patch + evidence for the maintainer (`MAINTAINER-PATCHES.md`).
- **Payload trick**: the "breaks N functions" gate counts by FILES IN THE BATCH. Include every file
  whose functions moved, even unedited (batch 33677 passed after adding ModelResource.cpp).
- **Radius is transitive**: repeat `td check --includers` until the affected list stops growing.
- **Identical compiled code -> `td maintenance submit`; changed code -> task revision.** Any newly
  scored id counts as function work. compile.json changes need a direct maintainer commit.
- **Five return reasons**: `breaks N functions that matched before` (real, your defect); `changes
  the compiled code ... function work`; `no longer eligible` (someone landed first); `not changed:
  ... compiles to the same code`; `author withdrew`. `superseded` is not a rejection.
  Relocation-only changes are returned as "same code" unless the function becomes exact.
- Reasons live in `returned`, `mergeFailure`, `functions[].summary` or `td result <attemptId>` ->
  `lintErrors`. Confirm every submission with `td batch`.
- Approved is not merged and can't be withdrawn: wait, re-sync, resubmit on top.
- **A withdrawn submission is not lost.** If it was correct, say so and hand the batch id to the
  maintainer, who can admin-merge it after verifying (fn_19886 68.8 -> 70.5 was merged by hand
  after being withdrawn).
- **Never reject anything for mojibake Korean filenames**: main contains four forms of the same
  filename and none matches the original's EUC-KR bytes.
- Header function definitions need `// INLINED` above them. String literals must exist as data in
  the exe (folded immediates like `memcmp(p,"GIF",3)` don't count).
- Audit permuter output: minimizers delete/duplicate statements; permuting dependent statements
  changes behaviour; a store may only cross a call the call can't observe.

---

## 20. Closed levers and dead ends (don't spend builds)

| lever | verdict |
|---|---|
| Compile flags `/Ob1 /Ob3 /Os /O1 /Ot /Oy /Gy /GS- /Zc:inline`, `_ITERATOR_DEBUG_LEVEL` | current flags optimal (FlagSweep, K241) |
| `/GL` + `/LTCG` | worse everywhere; original not WPO (K305) |
| `/arch`, `/fp`, `/Qvec-` per unit | lose; only ClientTrig needs x87 flags (K309) |
| Compiler build 30040..30154, x86 vs x64 host | identical or worse; 30159 pin right (K306) |
| `-std:c++latest/17`, `_HAS_EXCEPTIONS=0`, `_CONTAINER_DEBUG_LEVEL` | identical or worse (K312) |
| c2 inliner knobs `/d2inl*`, frame-size switches | closed (K307, K308) |
| `[[msvc::forceinline_calls]]`, `#pragma inline_depth`, `__asm`, invented `__forceinline` helpers | banned |
| Definition order in a .cpp | no effect (K310) |
| Per-site inlining via any definition-level lever | loses (K168/K176/K178/K189) |
| Unit moves without the inline log; unit membership on current main | lost (K215) |
| Frame-size first-divergence class (all sizes) | closed (K258, K265) |
| cmov/setcc/call-extra-missing, call-target, imm-vs-register, eh-state, block-extra-missing, branch-condition, constant, load-vs-memop, other, push-pop | closed (K263-K280) |
| 99.0-99.99% band (equal size) | compiler noise (K76, K186) |
| Near-exact small (<300 B, 90-99.9%); small size deltas 1-16 B at 80-98% | closed (K252, K201) |
| Exact-size targeting > 2 KB | closed (K320) |
| Declaration order of register-resident locals; dead locals for single swaps | byte-identical |
| Statement order of stores to distinct globals, computed float stores, vertex order, field copies | closed (K144/K149/K158) |
| Compound-condition shape; case value order; identical case bodies | closed (`default:` position: disputed, see section 7) |
| String-temporary form sweeps | closed (K169) |
| Struct zero-init form for packet structs | closed (K137) |
| `~basic_string` extern template per unit | closed (K69) |
| Out-of-line dtor because one site calls it (~ITEM_INFO, ~MessengerMember) | big net loss |
| Unwind-state count matching | closed (K188) |
| Float add form, escape theory, SIB spellings, register-only swaps, `$GSCopy` slots | not reachable |
| Padding toward the original's length | below baseline |
| Re-sweeping existing linkage lines | justified as is (K197, K207) |
| Broad permuter sweeps over score bands | thousands of checks for +0.0001 |
| Logic audits as a score lever | coverage complete (K19) |
| One-off recipes as sweeps (6g-6r, loop zeroing, accumulation order, LookupMessage hoist) | 0-1 further cases each |
| `/d2ReducedOptimizeHugeFunctions`, `/d2ReducedOptimizeThreshold:N` | no change at sane values; giant functions weren't built in that mode (fn_45487, reported) |
| Keeping a duplicate tail the original keeps (fn_45487 ITEMTHROW `CANCEL_DRAG` copy, +21 B) | merge is the late machine-level cross-jump (`/d2ssa-cfg-merge-/-sink-/-clean-` keep the copy); no source spelling found |
| Near `ja` where a short one fits (fn_45487 O+0xa76b); constant propagated where the original reloads a parameter | internal block order / compiler; not steerable |
| Compensating rewrites that fix the size by adding a different error (fn_45487 `recordChat` loop, 0.53) | don't use |

---

## 21. Banned (instruction-shaped tricks)

- `volatile` casts/locals/refs used only to force a reload or memory operand; dead volatile locals
  to create a slot. (Legit: anti-analysis store/xor/reload chains the original visibly performs.)
- Narrowing a type only to shift registers.
- Calling reserved STL internals (`std::_Traits_find`, `_Tidy`, `_Buy_raw`, `_Emplace_reallocate`)
  from a user function body; inline control belongs in the linkage header. (Legit inside explicit
  specialisations of STL templates.)
- Anonymous-union wrapping plus an explicit `this->m.~T()` call to drop an EH state.
- Invented `__forceinline`/helper boundaries that exist only to steer the inliner.
- Swapping call arguments to match bytes.
- Inline asm, `#pragma inline_depth`, `[[msvc::forceinline_calls]]`.

---

## 22. Tool index

| purpose | tool |
|---|---|
| inline decisions per unit / function | `_work/inlinelog.py <slot> <unit.cpp> [decorated]` |
| original's out-of-line callers of an address | `_work/callers.py <slot> 0xADDR` |
| first divergence classifier | `_work/firstdiv.py [--skip-closed]` |
| instruction diff vs our listing | `_work/mdiff_cod.py`, `_work/u23diff.py`, `sbbdiff.py`, `_work/rnd08/adiff.py` |
| exact scorer (~10 s) | `_work/mx49/score.py`, `_work/scoremetric/analyze.py` |
| positional vs aligned drift, hunk table | `_work/mx39/drift.py` |
| length accounting incl. disp8/disp32 growth | `_work/mx47/lendiff.py` |
| build oracle on a copy / correct td-check loop | `_work/mx42/run.py`, `_work/mx53/o.py` |
| COFF reader / jump tables | `_work/mx43/coff.py`, `_work/mx36/jtab.py` |
| x86 emulator for behavioural proof | `_work/mx59/emu.py` |
| EH funclet walk | `_work/mx65/ehwalk.py`, `wb.py`, `tdw.py` |
| our listing | `<slot>/.td/build-head/out/<Unit_path>_cpp.cod` |

`_work` exists in two places: `C:\Users\<user>\clank\_work\<name>` (junction to
`D:\clank\work\<name>`) and the separate `D:\clank\_work\<name>`; check both.

---

## 23. Open leads (not closed, not yet tried or not finished)

Named in the sources as possible or partially done work, with no closing verdict. Re-check
each against current main (`td sync`, `td improvable`) before starting: some may already be
stale.

| lead | state / what's needed | source |
|---|---|---|
| fn_21657 (push 0xFFFFFF after lea at +0x176), fn_21755 (push order at +0x131), fn_21756, fn_21758 | untouched GameModePackets scheduling near misses with "possibly easy" leads; siblings fn_21765-21780 were unreachable, so expect low yield | PATTERNS, scheduling-only |
| fn_21953 ApplyStatusChange 53% | real STRUCTURAL difference: the original shares one effect object across the timer branches and computes `expiration = remaining == 9999 ? 999999 : now + remaining` before the branches; ours is 2.7x more instructions. Big but genuine fix | PATTERNS |
| fn_12750 UINewChatWnd::SendMsg | merging UIChangeNameWnd.cpp into UINewChatWnd.cpp reproduces the out-of-line `find` (correct TU), but size 9351 vs 9379: fix the other 28 bytes in the body FIRST (ID_OK tail layout, `parts[3]` dtor on 2 return paths, early return at +0xa29, out-of-line `operator+=`), then re-apply the merge | PATTERNS Inl10 |
| fn_24178 InitJobSpriteNames | `LEA ECX,[EBP-0x39]` before each `XxxSpriteName()`/`XxxBodyPath()` call: the helpers are out-of-line lambda `operator()`s with an empty `this`. Refactor touches BodyResources.cpp + JobInheritance.cpp (55 exact functions): maintainer decision | PATTERNS Inl14 |
| Float-constant symbols | reconcile gl_28552 vs gl_25986 (`g_zeroValue`, 0x010df4e8); define gl_28505 `g_jitterDistanceScale` (400.0f @0x01112bec, fn_21121); then re-test fn_21117/21118/20002/18958, where swapping literals for globals did not score until symbol ids line up | PATTERNS CONST_FROM_MEMORY / UNNAMED_CALLEE |
| 0x008A9480 (UIMessageBox unit, 0x8BB bytes) | unregistered, unreferenced DrawSkinBox-like function: register it as a function and reconstruct | PATTERNS Inl01 |
| 0x00960F90 (UIGuildWnd) | unregistered second caller of the CFile ctor for fn_13127: registering it may restore the multi-caller condition (recipe 1 variant) | WHAT_WORKS 1 |
| fn_12652 | the original re-adds `this + slot*0x15c` at each use where ours CSEs it: try `m_slots` as a pointer member or a different element type | PATTERNS |
| fn_17556 GroundGeometry::Build | `movss` vs `mov` copy of tile uv fields: `GroundTileRecord` uv fields may have the wrong type (float vs int) | PATTERNS round 2 |
| fn_21121 HoverHeight | the original's `and eax,0x40000` suggests a bitfield or typed member in RenderObjectState.h (header change) | PATTERNS bool-cached |
| fn_20362-style NSDMI movq stores in MapSkyMgr.h | 71 includers: needs a maintainer-reviewed header change | PATTERNS HEADER_INIT |
| fn_12623 UpdateRoute | the original calls `_Traits_equal` out of line for the first name check: linkage-lever candidate if every site in the unit calls it | PATTERNS |
| Scorer-blocked faithful fixes | re-test if the scorer ever drops position-only scoring or masks stack displacements: fn_11624 `colored` ctor, fn_09727 `IsSpecialLayer` noinline, fn_11306 `label` assign, `noexcept` ModelFace effects on fn_07950/08021/08022, fn_13420 `~ITEM_INFO` noinline alignment, Inl03b fn_17500 (patches/Inl03b_attempt.patch), patches/ModelNode_merge_rendering.patch | PATTERNS SCORE METRIC, NOEXCEPT |
| Maintainer-only items | x87 helper for mixed x87/SSE2 functions fn_02033/02034 (rule change); Lua lcode.c (MAINTAINER_ACTIONS); volatile/`_Traits_find`/union cleanups flagged in MAINTAINER_ACTIONS #14 (fn_22154, fn_16962, fn_47691) | PATTERNS, WHAT_WORKS |
| fn_45487 CGameMode::SendMsg 76.8%, 52,952 vs 52,956 B | `GameMode.cpp.h:139` (`template __declspec(noinline) ... std::allocator<BarterChunk16>::allocate`) exists for fn_03752, but the original SendMsg INLINES that allocate (O+0x17f2 `cmp ecx,0xfffffff; ja`). Reported cost ~19 B plus a ~6 KB region (O+0x18f1..0x2fd8) out of line-up; needs fn_03752 scored only in its owner unit (BarterMarketItemMgr.cpp) and the `library` flag cleared on fn_03741 (maintainer, GitHub issue #9). Other leads: own `return` copy at O+0x6eed..0x7ad6, MM_USEITEM notice hosting (O+0x365b..0x3dc0), ITEMTHROW tail copy. Single and pair exit-flip scans find nothing better | report 2026-12-09, batches 34166/34212 |

---

## 24. What still pays off (summary)

1. A diff-proven, function-specific structural lead (first divergence, `--skip-closed`).
2. Unit composition proven by `inlinelog.py` + `callers.py` (move caller, merge interleaved
   units, split along original address blocks after the scratch-delete test).
3. STL/template specializations with bodies, plus K397 callee inline decisions in the prelude.
4. Symbol-record fixes (placeholder/wrong decorated names, verified size corrections).
5. Real logic differences in low-scoring SMALL functions.
6. The open leads in section 23.


## Addenda (measured today, batches 33862-33881)
- **C2908 in a prelude (K407):** declare the specialization (`template <>` + signature + `;`) right after `#pragma once`, before the triggering includes, with forward-declared element types; keep the definition at the end. 25 of 26 recovered (batch 33880). Not possible for private nested element types (fn_02068).
- **Callee inlining in specialized STL instances (K397):** add `template __forceinline <callee>;` when the original inlines it, `template __declspec(noinline) <callee>;` when it calls it, in the same prelude. Five 37-59% instances to 100. Fails when the same callee is inlined in one function and called in another in the same unit.
- **Size-only gaps (K393, K401):** 135 functions went exact by correcting the recorded size over trailing 0xCC, after a byte-for-byte check (relocs masked) and a local symbols.json test. The local test still caught one loss (fn_06201, reverse direction), so never skip it.
- **Patch hygiene for maintainers:** never rebuild prelude patches with a 3-way text merge; append the FUNCTION blocks to main's file and drop stray `#include` lines that came from a whole-file snapshot (K402-2 carried 727 of them).
- **Redundant `this`/EH-state stores in destructors (K409):** each MSVC-inlined implicit/STL destructor layer (~map -> ~_Tree) adds one pair under /EHa. Not caused by prelude forceinline; no source lever (236 destructors affected). Closed.
- **Link safety of prelude specializations (td compile, 2026-12-08):** `td check` compiles units one at a time and never links, so it can't see this. A full `td compile` failed with 78 LNK2005 duplicates: the same std instance (`_Tree_val::_Insert_node`, `~list<X>`, `_Hash_vec::_Assign_grow`, `~_Tree`, `~deque`, `std::format<const char*>`, ...) explicitly specialized NON-inline in two or more preludes is two strong definitions. RULE: every non-constexpr `template <>` specialization is `inline` (`template <>` newline, `inline` before the return type; `inline template <>` is C2059). It stays a COMDAT, so each unit still emits and scores it. Also: a prelude must never include C headers (lua.h, lualib.h, lauxlib.h) without the `extern "C"` wrapper its .cpp uses. The prelude is read first, so the decls get C++ linkage and link fails unresolved (13 lua externals in AchievementMgr from commit 98cea237c's stray includes). Before submitting a large prelude batch, run `td compile --out build/exe` once and grep link.log for LNK2005/LNK2019.
- **For the maintainer (2026-12-08):** main's full link was broken by our prelude batches: 78 LNK2005 duplicates and 13 unresolved lua externals (fix in progress by K420). A server gate that links the full build, or that rejects a non-inline, non-constexpr `template <>` definition in Source/Linkage/*.cpp.h, would prevent this. About 3,700 stray `#include` lines copied into preludes by batches 33863/33869/33876 still need a cleanup batch.
