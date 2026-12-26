# BYTEMATCHING: every technique for raising the byte-matching score

rodecomp, MSVC 19.29.30159 / v142, x86, `/O2 /Ob2 /Oy- /EHa /GS -std:c++20 -MD
-D_ITERATOR_DEBUG_LEVEL=0`. Each entry gives **symptom -> lever -> proof**, plus its limits.
Where measurements disagree, the later, measured verdict is the one kept, and the conflict is noted.

Ground rule for all of it: these levers choose between equally plausible ways of writing
the SAME logic. Faithful, readable source beats a higher score from instruction-shaped code
(see section 21, Banned).

---

## 0. How the score works (read before judging any change)

Read from td's scorer (`compareFunction`/`lcsRatio` in `src/shared/check.js` inside `td.exe`) and
reproduced offline to 4 decimals.

### 0.1 Formula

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
- Pushing D over 3072 is a cliff (0.9 -> ~0.4). Patches made when the positional rule applied
  gain under alignment when D <= 3072 (3/3 rose; fn_07750 0.92 -> 0.97).
- Use `td check --json` for 4-decimal scores. Text output rounds; the regression gate does not
  (0.4498 -> 0.4495 returns the whole batch).

### 0.2 What is masked, what is free

- Relocations mask 4 bytes. **Stack displacements are NOT masked**, so a frame that differs by
  4 bytes changes every `[ebp-x]` byte in the function.
- **A missing/unnamed symbol is FREE**: an unnamed relocation counts as matched. Renames give 0
  score; they only turn byte-identical `match_unresolved` into `exact`. Never invent a symbol
  just because it has no address.
- `match_unresolved` is scored 100 and counts as exact. Don't work on it.
- Callee identity: a call to the wrong NAMED instance costs 4 B per site in same-size
  functions; calls to instances with no DB symbol cost nothing. `call _Tidy_deallocate` vs
  `call ??1basic_string` already scores as matching (same body, masked target).
- `.rdata` float literals are matched BY CONTENT: a plain literal matches.
- The server also compares EH metadata: handler -> `__ehfuncinfo` -> `__unwindtable` -> each
  `__unwindfunclet$`, following each funclet's `jmp` and byte-comparing the target body unless
  the jump target symbol is known at the original's address (`compareX86Handler`).

### 0.3 Consequences

- **Priority for big functions: (1) frame size, (2) function size, (3) everything else.**
  fn_21323 reached exact size 2068/2068 but scored 53.2 -> 17.8 because the frame was 0x60 vs
  0x64 and `this` wasn't spilled.
- **Equal-size trap.** At equal size the score is positional, so a variant much closer by
  instruction diff can score far lower (fn_02480 0.8980 -> 0.7354 at 19 differing instructions;
  fn_12087 0.9200 -> 0.8186). Finish such variants to exact or drop them; never submit them
  halfway. Both named variants were on the right path and are exact now (`70061647b`,
  `0a9f6da94`): keep an equal-size variant as the new starting point even when its score is lower.
- Under the positional branch, one inserted/deleted byte early on makes everything after it
  mismatch. A faithful fix in a giant function can LOWER its score by breaking lucky alignment
  (fn_11306, fn_11624, fn_09727, fn_21254 85.5 -> 8.8, fn_21323). Record such fixes for the
  maintainer rather than silently reverting.
- Length itself is neither reward nor penalty; it selects the branch. Padding toward the
  original's length measured BELOW baseline (fn_10247).
- Reaching exact size on > 2 KB functions is not a lever by itself (of 23 candidates within
  16 B, the deltas were register/spill/disp8-vs-disp32 noise that cancel out).
- Loop-alignment pads round the accumulated drift to 16, so in positional mode the score moves
  in jumps: a correct fix can lower it and a neutral change can double it (fn_45487 has 54 pads;
  0.33 -> 0.69 from one exit flip). Until the size matches, judge by an aligned instruction
  diff and work from the FIRST divergence down; optimise the score last.
- **Jump table at the end of a size-mismatched function** (fn_13425): its relocations go
  "unlined" when the padding before it shifts, so fewer edits can score lower.
- **Frame drift as a pointer.** A slot misplaced by one aggregate costs about 2 edits per
  reference; a uniform -4/+4 frame shift points at ONE structural difference, often far from
  the drift. Count mismatched ebp slots (mask the displacements and re-align) and rank
  functions by unlined relocations to find these. An object the original keeps below the
  scalars is an inlined callee's by-value return (fn_20088 0.41 -> 0.94, batch 34642).
  fn_06596 0.8489 -> 0.9889 (batch 34846) restored the frame and 67 relocations with two
  faithful spellings: ctor-zeroed struct fields set with `if (v[i] != 0) s.f = true;` (orig
  `cmovne` from the zero field; `s.f = v != 0` gives `setne`), and
  `insert(std::make_pair(id, s))` instead of a const `value_type` local.
- Best targets: functions <= 2048 B and functions already >= 0.95.

---

## 1. Method and triage

1. `td sync` the slot BEFORE taking a baseline (one unit measured 88.2% on a stale slot while
   main was 97.1%).
2. **Check the OWNER unit.** `td check` on one unit also scores header-inline functions owned
   by other units at their inlined-here bytes. `td symbol <fn>` gives the owner; trust
   `td improvable`'s score (fn_03752: 73.6% in UIBartermarketWnd.cpp, 100% in its owner).
3. Baseline: `td check <unit.cpp> [linkage .cpp.h]` (name the linkage header or its edits are
   ignored).
4. Triage order: compare **call lists** -> find the **first instruction-length divergence** ->
   then operand order and register allocation. One early `movups` vs four `mov`s can cost 70%.
5. Classify the first SOURCE-relevant divergence (skip the classes section 20 lists as closed)
   and pick targets by class instead of guessing.
6. Diff instruction by instruction: our `.cod` listing against the original's disassembly,
   normalising condition-code aliases (`je`/`jz`) and never dropping instructions. Cross-check
   Ghidra disassembly with a second disassembler; Ghidra can drop instructions. `td disasm`
   itself drops instructions in giant functions (fn_45487: three holes, 1,539 B, most of
   MM_DROP missing): use `dumpbin /disasm:bytes` on the exe as the reference there.
7. Read the listing `td check` writes (`<slot>/.td/build-head/out/<Unit_path>_cpp.cod`), not a
   plain `cl` compile: plain `cl` skips the linkage prelude and gives a different register
   shape. Compile shape is `shapes[units["<file>"]]` in `data/compile.json`, a zero-based index.
8. Build a fast harness: compile the unit's preprocessed `.i` with the shape's flags and diff
   one function (< 1 s per variant vs ~1 min per `td check`). Automate the variant search
   (statement order, declaration order, spellings), confirm the winner with `td check`: a
   smaller instruction-level diff does not always score higher (section 0.3). Two traps:
   - Many copies of one function in a single unit are only valid if the unchanged copy still gives
     the score of `td check`: single-use helpers stop being inlined when 40 copies call them (only
     22 of 82 functions tried were usable this way).
   - Never let a search regroup a float product or sum. `(scale * cosPitch) * sinAngle` is not
     `(scale * sinAngle) * cosPitch`: such a variant of fn_46045 scored higher, passed peer review
     and had to be corrected (`ca3a134e0`, `66eee6397`). Compare the `mulss`/`addss` order with
     the original before submitting.
9. **Look for an old reference first**: older client reconstructions (HighPriest), PDB-backed
   sources, library upstream sources. Many exacts came from copying the shape (locals, loop
   forms, helper boundaries) of 2008-era code. For small, low-scoring functions (below 0.85 and
   under 1500 B), a literal HighPriest port often fixes the whole function (fn_17876, fn_23818,
   fn_10816 exact).
10. **Find an EXACT twin/sibling** (same method name on a sibling class, same unit or folder;
    `GetFieldIntMap`/`GetFieldUIntMap`, `OnProcess`/`OnProcess3`) and diff the sources side by
    side (section 15.3, "Copy the idioms of an EXACT twin"). A sibling with the same logic is a
    template for the body shape: fn_24158 0.73 -> exact (batch 34649) took fn_24221's result
    variable plus nested if/else.
11. Apply ONE recipe, re-check the WHOLE unit, iterate. Temp numbering is per TU, so a change
    to one function can flip another (section 9). Spend 2-3 checks unless there is a real
    diff-proven lead.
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
- **Inline log.** Compile the unit with its `data/compile.json` flags and its linkage prelude
  force-included, adding `/d2inlinelog` (whole unit) or `/d2inlinelogfull:<decorated-name>` (one
  caller). Get decorated names from the "Inlinee for function ..." lines. Add
  `/d2inlinelogdetails:<callee>` (or `:1`/`:2`) to see per-site threshold, savings and the
  accumulated FuncSize.
- Read the REASON:
  - `(callgraph decision)` = inlined because of TU call-graph shape -> responds to unit moves.
  - `(rejected)` = not inlined -> responds to unit moves.
  - `(small function)` = inlined regardless -> unit composition CAN'T change it.
    Including `<xlocnum>` (via `<format>`, `<sstream>`, `<iostream>`) makes `~basic_string`
    show as small function; read the `_Tidy_deallocate` line instead.
  - `rejected` with no details even in a 3-line TU = not steerable by budget or unit shape
    (`_Traits_find` with a runtime needle, fn_16962/16950; `_Tree::find` of `map<int64,...>`).
    `C3dAttr::CellAt` was rejected without details only inside ProcessGroundClick (fn_21329).
- **Scratch-unit test.** Compile the function alone in a scratch unit. If the log doesn't
  change, the decision is per-call-site budget and unit moves can't help.
- **Find all callers.** Scan target.exe `.text` for `E8` calls to the callee's address and map
  each containing function to the unit that owns it now.

### 2.2 Per-site budget: recognise it and stop (or steer it with forms, 2.4)
- When the original calls a helper out of line at SOME sites and inlines it at others, any
  definition-level lever (noinline, linkage instantiation, moving to header/.cpp, `= default`)
  changes EVERY site and loses net (GPak ~SecureByteBuffer -395, fn_23495 96.3 -> 87.5,
  CUICheckBox ctor -562, ~ITEM_INFO -389/-392 exact, ~MessengerMember net -898.5).
- An out-of-line call in the original doesn't mean the callee was defined out of line: count
  inlined vs called sites across ALL callers, and how many EXACT functions inline it today.
- **Only FuncSize accumulated BEFORE the site counts.** A callee's "initial threshold" jumps at
  FuncSize steps (`operator==` 25 -> 46 between FuncSize 14344 and 14455; `assign` 152 -> 272
  between ~19.5k and ~23.9k). Heavier code after the site does nothing; later source sites are
  decided after earlier ones.
- Inline-budget cutoffs in giant functions (FuncSize thresholds ~35k/50k/70k IR nodes,
  "partially inlined `~basic_string`" in long string-heavy functions) are not fixable faithfully.
  Some functions are simply far from their threshold: fn_09312 (UIAdvenPartyBoardWnd::SendMsg)
  did not flip with 50 extra statements (its fix was a helper boundary, see 2.5).
- **What the details log says about one site** (`/d2inlinelogfull:<caller>` plus
  `/d2inlinelogdetails:<callee>`, repeated with small test files). A callee is inlined when its
  final threshold stays at or below the speed limit (78 in every test); the starting value is twice
  the callee's size. Position in the control flow moves it: a destructor of size 12 starts at 24
  and gets 24 in straight-line code, 27 inside an `if`, 34 inside two nested `if`s, 4 inside a loop.
  So the same call is easier to reject the deeper it sits in cold branches.
- **`for` before the site counts, `while` does not.** The same `if` block after a counted `for` loop
  is rated like straight-line code (24), after the equivalent `while` loop like a cold branch (27).
  Small, but it decides sites close to the limit. Shown in a test file only; no exact function
  proves it alone.
- c2 inliner knobs (`/d2inlT*`, inlS, inld, inlcsw, DeepThoughtInliner-) are closed.

### 2.3 Unit composition and instantiation users (see section 3 for the moves)
Procedure: (1) log why our compiler inlines/rejects the callee; (2) count the callee's
out-of-line callers in the original and their units; (3) move functions between units until the
log gives the original decision; (4) `td check` every affected unit. Fix the TU and the body
together before measuring (TU right but body wrong still lost).
- **An in-header body is an extra caller in EVERY TU.** `CBarterMarketItemMgr::PushItem`
  defined in the header gave the `BarterMarketItem` copy ctor a second caller in each includer,
  so SendMsg lost the single-caller inline the original performs. Proof it belongs out of
  line: the original has it as an ordinary member in the owner unit's address range
  (fn_03741 = `55 8b ec 83 c1 08 5d e9 <push_back>`). Moved to BarterMarketItemMgr.cpp,
  no other annotated function changed (batch 34166).
- **Missing second reference.** Original calls a small callee out of line, ours inlines it, the
  log shows a single use in our unit, and FuncSize padding doesn't change it: the original unit
  had another user. Find and port it, or add a prelude explicit instantiation of the other
  user. fn_06498 exact with a dummy reference (local result, not merged); fn_12547, fn_09968
  exact via noinline instantiation of `map::operator[]` -> pair piecewise ctor (local result,
  not merged); fn_11370 partial inline via an explicit map copy-ctor instantiation (34805).
- **Separate instantiation restores single-use inlining.** Original inlines one `emplace_back`
  site and calls the others out of line: give the other sites a different argument type
  (`static_cast<const char*>(text)`) so the first instantiation is single-use. Confirm with
  `/d2inlinelogfull`. fn_12132 +0.022 (34745).
- **lvalue vs rvalue map key.** One lvalue-key site and one rvalue-key site instantiate both
  `operator[]` overloads, so `_Find_lower_bound` has two users and isn't inlined. Use the
  original's key form at every site. fn_48632 exact (local result, not merged).
- **Wrong owner class shows in `ecx`.** When every original caller passes `ecx = this` (or
  `&g_session`) to a "free"/other-class function, it is a member of that class:
  `AutomaticSkills::Complete` -> `CGameMode::CompleteAutomaticSkill` (fn_21406, exact),
  `IsNavigationActive` -> `CSession::IsNavigationActive` (fn_23579).

### 2.4 Steer the per-function budget with source form
Each form costs a different number of inline steps, with identical codegen. Change the form at
or before the site where the budget should run out.
- **Heavier equivalent spelling at earlier sites.** Signature: the same STL call is inlined at
  early sites and called at later ones in the original, but inlined everywhere in ours. Use
  spellings that inline more at the EARLIER sites to raise FuncSize. CLoginMode::ShowLoginError
  fn_22289 0.9274 -> 0.9998 (34524): `message.clear()` at two early sites -> `message = ""`
  (operator= inlines the whole assign path, folding to the same clear code); the later
  `assign("")`/`= ""` sites became out-of-line `assign(g_emptyText, 0)` and size hit 4609 =
  original. CSession::GetTalkType fn_23478 0.9560 -> 0.9618 (34538):
  `parts[0].append(token.c_str(), token.size()); parts[0].append(" ");` -> `parts[0] += token;
  parts[0] += " ";` pushed the 38th `operator==(string, const char*)` and a later TokenCount out
  of line. Candidates: `= ""` vs `.clear()`, `operator=` vs `assign`, `+=` vs `append`.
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
  `append(...,4)`. Conflicting note: `std::string(p, p + n)` was also seen to call `assign`
  while `std::string(p, n)` inlines construction; check which the diff shows.
- Removing invented temporaries before a call moves the budget point.
- **`do { if (!c) break; ...; } while (false)`** got a late, "rejected" STL call inlined:
  `if (pos != npos) tail = s.substr(..)` in fn_11306 0.90 -> 0.9555 (34755).
- Prelude `extern template ~X();` seesaw (one caller inlines X, another calls it): drop the
  extern line and raise FuncSize at the calling site past its threshold step with an
  equivalent heavier spelling. `tokens.emplace_back(std::string(t))` -> `tokens.push_back(...)`
  (+1.9k FuncSize, same code) kept LoadRoute fn_03631 exact while Paint fn_03588 inlined
  `~vector<string>`: 0.9165 -> 0.9593 (34594). Step found by padding: 24.2k-24.3k there.
- **Forceinline real `// INLINED` helpers to spend budget.** Our function inlines a late dtor or
  assign that the original calls, and the unit's `// INLINED` helpers are inlined by callgraph
  decision. Make those helpers `__forceinline`: forced inlining comes first and uses up budget,
  so the late site is called out of line again. fn_19746 0.9362 -> 0.9949 (34597). Only for real
  helpers the original inlines at every site (AGENTS.md); never invent one for it (section 21).
- **Keep an inlined CRT helper out of line by making an argument non-constant at inline time.**
  With constant arguments the compares inside `memcpy_s` fold, the savings beat the threshold
  and it inlines; the threshold also grows with the function size accumulated so far.
  `memcpy_s(packet + 4, 24, target, std::min<std::size_t>(24, sizeof(target)));` has the same
  value but stays a call, as in the original (fn_45487 whisper case: -52 B and the tail merge
  after it restored; the inlined/called sets then matched: 32 `c_str`, 4 `_freea`, 7 `memcpy_s`).
- Limit: string-temporary FORM sweeps (named local, const&, static_cast, .assign, inline
  expression) are closed: whether a string dtor/assign is out of line comes from the budget;
  only use these forms on a diff-proven site.

### 2.5 Helper boundaries: reproduce where the original inlined a function
- **Helper context decides inlining.** Each call is decided at the FuncSize of the function it
  is written in; inlining is bottom-up, so a small helper decides its own callees at its small
  size and is then inlined whole. If the original calls out of line what ours inlines inside a
  forceinline helper, the helper didn't exist: write its body in the caller. If the original
  inlines what ours rejects in a big function, the call sat in a small helper: add one.
  Signature of the latter: in a big function every `std::string` ctor/assign/dtor is out of
  line but ONE site has the ctor (strlen loop + assign), move-assign and temp dtor inlined.
  Proofs: fn_09312 exact (34593), fn_21244 exact (34607), fn_17253 0.8753 -> 0.9569 (34596;
  single-use `// INLINED` static `SetWhisperCode(window, code)` with
  `window->m_code = std::string(code);`; an earlier variant hit the original size 2550 but RA
  and slot drift dropped it to 0.8082). Diagnose with `/d2inlinelogfull:<sym>
  /d2inlinelogdetails:2`.
- **Two syntactic calls tail-merged into one.** A single-use member called out of line through
  one call instruction reached by two compare paths = two calls, each followed by its own
  `break`, that the backend tail-merged (the inliner saw two sites). fn_10055 ClearChecks +0.012
  (34617).
- **Forceinline orphan helper.** A helper that exists out of line in the original with no call
  sites was inlined into its one caller. If cl rejects inlining it (1291 B, even with `inline`),
  replace the hand copy with the real call and put `__forceinline` on the helper's definition:
  the orphan's code doesn't change and the caller's EH states line up. fn_13870 0.955 -> 0.9859
  (34550). Compare with a tuned copy first; it can be better (fn_19018, fn_07099).
- **Real-helper replacement vs equal size.** Before replacing hand-inlined code with the real
  helper call, check whether it makes the size exactly equal to the original. At equal size the
  score is positional and can fall sharply (fn_16994, fn_19139); a one-byte difference keeps the
  more forgiving LCS scoring.
- **Hand-copied helpers.** A faithful copy compiles to the same code as the inlined helper, so
  replacing it only pays where the copy differs, or where the copies hide callers from the inliner
  (section 3.5); most similarity-scan candidates were false positives.
- **Two hand-tuned copies of one body** (a standalone function plus an inlined `...Body` or
  `...ForProcess` variant with other statement order): the original usually had one body. Write that
  one from the disassembly and use it in both places. fn_07544 0.870 -> 0.977 (`8d5c100fc`), exact
  together with the standalone fn_46087 later (`64bf51ffd`). Limits: one body for fn_46206 and
  fn_07039 keeps the first exact but gives the second 0.813 against 0.973, and fn_46022 and
  fn_19225 are exact with two bodies.
- **Code without a symbol can prove a helper.** The original holds bodies between known functions
  that nothing calls: helpers the compiler inlined everywhere and still emitted. If such a body has
  the calls, fields and constants of a block in your function, that block was this helper. Take its
  boundary, parameters and return type from there. fn_09727 0.835 -> 0.971 with five helpers exact
  (`b98fe3cc4`). Most of these bodies are dead code left out of the symbol database on purpose: use
  them as evidence, register one only together with its port.
- **Packet and message dispatchers: one method per case.** The original called one `Receive*`
  method per packet and inlined them; written-out cases give other frame slots and other inline
  decisions. CLoginMode: 28 handlers exact in one batch (`c00b3e8f5`).
- **Undo invented helpers the original wrote inline.** Ours shared ReadPalette/DecodeIndexedRows
  forceinline helpers between two branches; dhxj LoadBMPData writes each copy literally (palette
  loops per branch, `int padded = (width + 3) & ~3`, width re-read every inner iteration).
  Writing them out removed the hoists: fn_07869 0.8459 -> 0.9664.
- **Partly inlined helper.** The original open-codes only the first call and calls the rest out
  of line: drop `__declspec(noinline)` and use dhxj's `int key = 1; f(key, ..); f(++key, ..)`
  form. fn_22338/22339 exact (34636).
- **Two identical inlined blocks = one inline helper.** The original threaded
  `cmp 0xcc; jnz <visited check>; jmp <continue>` in both copies of a 15-line skip condition;
  two hand-written copies gave `je continue` fall-through. One `static bool IsLinkBlocked(...)`
  with `if (...) return true;` returns (not `return a != b;`, which materializes `setne`) used
  by both loops reproduced the threading. fn_19390.
- **Cross-jumped call sites** (arguments pushed per case, then a jump into one shared call): the
  `// INLINED __forceinline` member helper variant is in section 7.1.
- **Inlined helper reaching a member through an early-bound reference** should be an inline
  member using `this->member`, so the original's `lea ecx,[esi+off]` appears
  (CCashEmotionMgr::AddSearchKey; fn_03035 exact).
- **An inlined helper and its standalone copy must both match; change both halves together.**
  Inlined callee and caller are one body. fn_48442 standalone dropped to 0.63 with plain
  `Add(emitter->offset, pos)`; `const vector3d& offset = emitter->offset; Add(offset, pos)` made
  both exact (fn_07211 + fn_48442, batch 34462); the CherryBlossom and Level99Orb2 pairs all went
  EXACT the same way. Score with `td check` on the unit when the original size is null. Limit: if
  the original used different register strategies for the inlined and the standalone copy, no
  single form satisfies both.
- **Inlined member helper + member-read index.** UIMenuWnd::OnLBtnUp open-coded the separator
  count; HighPriest has it as `GetNumBoundary(seq)` (`if (n == 0) return 0; clamp; loop`).
  Adding it as an inlined member (`// INLINED`, header declaration only) and reading the index
  through `m_selected` (`m_selected = ItemAt(); if (m_selected == -1 ||
  IsSeparator(m_selected)) return;`) instead of a local copy fixed the register choice.
  fn_12285 exact (34501).
- **Recursive insert/helper.** Write `root.InsertObject(x, 0)` instead of an open-coded first
  recursion level; MSVC inlines one level itself (unit placement for it: section 3.1).
- **Tagged ctor for an out-of-line base ctor.** When an inlined derived ctor calls the base ctor
  out of line in one unit and inline in another, add an inline-only tagged derived ctor that runs
  the plain base ctor, and use it at that site. fn_45573 +0.052 (34587).
- **Inlined by-value-returning helper.** Signatures: an out-struct local above the scalar slots
  in our frame but below them in the original; an aligned frame + `movaps` init + `movups` copy
  with no `alignas` on the type; a `$T` flag cleared right after use. Write an `// INLINED`
  helper that returns the struct (dhxj TransformVert) and assign straight from the temporary
  (`verts[i] = TransformVert(wtm, v);`; a named local loses it). The helper must be inlinable:
  find its callers by `E8` scan and move it into the caller's unit (fn_19933 ->
  EffectPrimitiveRendering.cpp). Replaces alignas(16) stand-in vertex locals. fn_20085 exact
  (34648), fn_19925 exact (34927), fn_11305 (34749). In the CEffectPrim render family,
  `// INLINED static RenderVertex ProjectedVertex(const matrix&, const vector3d&)` fixes the
  +0x20 frame gap, and the `const&` parameter fixes the operand order of the `pos + rot` adds:
  fn_19852/19859 exact (local result, not merged), fn_19862 0.82 -> 0.98.
- **IIFE (immediately-invoked `[&]` lambda, inlined).** Signatures and proofs:
  - The original pushes a by-value struct argument (POINT for PtInRect) only after the stores
    that build a local RECT, while ours interleaves them: `const BOOL onScreen = [&] { RECT
    bounds{...}; return PtInRect(&bounds, pos); }();` fn_14555 exact (34912); a static
    `// INLINED` helper (POINT by value or by reference) did not reproduce it.
  - Original `lea edx,[eax+4]` sub-object address + integer `mov` copy of a float = the member
    copy statements were in an inlined lambda: fn_48676 exact (34831), fn_07271 +0.017.
  - **Tail block reloads `this` from its spill slot.** In the last block the original keeps a
    local (here `g_session.storeSearchX`, live across a `std::string` build) in edi and reloads
    `this` from the stack for the final member call, while ours keeps `this` in edi and spills
    the local; the `this`/counter spill slots of the whole function also come out swapped.
    Wrapping only the tail in `[&]() { ... }();` (`this` now comes through the closure) fixed
    both (fn_21253 exact, merged 34751). Rigid without it: named x/y locals, early return, `&&`,
    function-scope decls, and a file-static helper taking `CGameMode*` (the param merges back
    into `this`).
  - **Mid-function pointer reload + early nested call.** fn_46326 BuildLegacyActorEntryPacket
    0.9806 -> exact (merged 34791): the original reloads a pointer local (`entry`) from its spill
    inside a mid-function block AND calls a nested arg (`timeGetTime()`) before pushing the other
    args (`&x/&y/&metadata`). A `now` local fixed the call order but kept `entry` in esi (worse);
    wrapping the block from `entry.moveStartTime` through the last `moveData` store in
    `[&]() { ... }();`, plus declaring `metadata` before x/y, gave exact.
  - Limits: the IIFE extent matters (one statement more or less: 7-43 instrs off). Over ~500
    improvables the signature is rare; most `lea ecx`/`ecx` reload differences are inline budget
    (`_Adjust_manually_vector_aligned`, vector ctor) or scheduling. An IIFE around a large block
    (loops, a forceinline helper inside) is NOT inlined (size drops), so the lever only fits
    small straight-line blocks. No help for the no-ebx / one-more-spill class (fn_05278,
    fn_05455, fn_19044, fn_21975, fn_01856, fn_03436: IIFE probes neutral or worse; all six are
    exact now, see section 5.9).

### 2.6 Linkage prelude lines (`Source/Linkage/Source/<path>.cpp.h`)
Mechanism: per-TU explicit instantiations, force-included by `td check`:
- `template __declspec(noinline) <member>;` forces that instantiation out of line for the
  whole TU;
- `extern template <decl>;` keeps an instantiation out of line with no other side effects;
- `template __forceinline <decl>;` forces it in.
Rules:
- It is per INSTANTIATION, not per call site, and TU-wide. **Valid only when the original
  calls (or inlines) that member at EVERY site in the unit.** Check every call site in the TU
  (td disasm) first, and `td check` the whole unit: a line that fixes one function may break
  siblings.
- Valid wins: fn_48402 `_Erase_head` `__forceinline` -> `noinline` 6.8 -> EXACT and fn_06044
  99.4 -> EXACT, 0 losses. For newly scored STL instances: forceinline callee
  (fn_06306/06307 `~list` via `_Free_non_head` 50.8 -> 100; fn_02527 `_Find_last` needed ALL
  four layers forced), noinline callee (fn_19421 vector copy ctor via `allocate` 59.1 -> 100;
  fn_23726 sort via partition/insertion/heap helpers 36.8 -> 93.2), noinline on an annotated
  user dtor (fn_03488 52 -> 100). `vector<RenderVertexPool::Vertex>::~vector` noinline helped
  fn_02161 go exact.
- **One late out-of-line STL call:** `template __declspec(noinline) std::string&
  std::string::operator=(const std::string&);` when no sibling needs it inlined. fn_12750
  +0.024 (34639).
- **Allocate stubs.** A function ending in `_Throw_bad_array_new_length` + `_Xlen_string` +
  `_Xran` had `allocator<char>::allocate` inlined:
  `template __forceinline char* std::allocator<char>::allocate(const std::size_t);`. fn_10262
  +0.063 (34549). Only if no sibling drops (UIEditCtrl: 10 drop).
- **`_Traits_compare` in the original where ours calls `basic_string::compare`** = compare was
  inlined: `template __forceinline int std::string::compare(const std::string&) const noexcept;`.
  fn_06478/06479 identical (local result, not merged).
- Losers: map `_Find_lower_bound` (fn_17500 37.5 -> 34.4), `list::erase` (fn_17222 56.6 ->
  22.8, fn_17183 92.5 -> 76.1), `assign(const char*,size_t)` (fn_10362 65.2 -> 37.8, 5 exacts
  broken), `~basic_string` extern template over 113 units (101 unchanged, 12 worse),
  `allocator::allocate` (breaks ctors sharing the allocator).
- **Remove-and-retune**: an override that "keeps the score" may hide a bigger gain. Removing
  the std::function noinline dropped fn_45488 55.2 -> 25, then three source fixes
  (address-taken `const std::int64_t& x = (std::max)(cur, max)`, default case moved to the
  original's position, per-case scoping) gave 98.4 (see the `default:` note in section 7.2).
  Stale line: fn_09733's original inlines `~basic_string` at each loop end but the prelude
  forced it out of line; removing it restored inlining and the original's `this` spill,
  0.84 -> 0.90 (34766). `this` spilled at entry in the original but enregistered in ours = look
  for missing inlining or other pressure first (only setjmp, `__try`, or catch-uses-this force
  it structurally). Counter-example: UIControl.cpp.h's `__forceinline` is real
  (CUITab::SelectIndex 100 -> 84.3 without it).
- The existing 440 noinline and 70 forceinline lines were all audited as justified: don't
  re-sweep them wholesale (individual stale lines like fn_09733's still turn up).
- **Forced-in leaf raises a caller's per-site cost (fn_19758/fn_19759, batch 34347).** When
  the original calls a member out of line at ONE site that ours inlines (and the 2nd/3rd sites
  match), the per-site threshold is the gap, not the source. `template __forceinline void
  std::basic_string<char>::_Tidy_deallocate() noexcept;` grows the inline cost of
  `operator=(basic_string&&)` (via `_Move_assign`), so its late site in a big function is
  rejected like the original's while earlier sites still inline: fn_19758 0.9547 and fn_19759
  0.9527 -> EXACT. Probe one forceinline/noinline line per callee layer of the out-of-line call
  (here `_Tidy_deallocate`, `_Move_assign`, `_Take_contents`, `deallocate`); only one layer
  flips it. Watch the rest of the unit: the same line inlined `assign(&&)` into fn_19755 and
  changed its out-of-line helper's body ("different helper code"). The fix was to give the two
  functions their own unit (`WeaponResources.cpp`, the tail of the original object) with that
  prelude, rather than pinning `assign` noinline.
- **`extern template` of a dtor breaks EH funclet targets**: see section 13.2.
- **Link safety of prelude specializations.** `td check` compiles units one at a time and never
  links, so it can't see this: a full `td compile` failed with 78 LNK2005 duplicates because the
  same std instance (`_Tree_val::_Insert_node`, `~list<X>`, `_Hash_vec::_Assign_grow`, `~_Tree`,
  `~deque`, `std::format<const char*>`, ...) was explicitly specialized NON-inline in two or more
  preludes. Rule: every non-constexpr `template <>` specialization is `inline` (`template <>`
  newline, `inline` before the return type; `inline template <>` is C2059). It stays a COMDAT, so
  each unit still emits and scores it. A prelude must never include C headers (lua.h, lualib.h,
  lauxlib.h) without the `extern "C"` wrapper its .cpp uses: the prelude is read first, the
  decls get C++ linkage and the link fails unresolved (13 lua externals in AchievementMgr).
  Before a large prelude batch, run `td compile --out build/exe` once and grep link.log for
  LNK2005/LNK2019.
- Duplicate per-key copies of a header template: delete plain `inline` copies; replace
  `__declspec(noinline)` copies with a prelude `template __declspec(noinline) <sig>;` (28
  `EncryptedName::Text()` copies, batches 33545/33547).
- Mechanics: name the `.cpp.h` (and the unit `.cpp`) in `td check`; noexcept members need
  `noexcept` in the instantiation (C2382); constexpr container member instantiations
  (`assign<..., 0>`) placed before any implicit use trigger a spurious C4716: move them to the
  END of the .cpp.

### 2.7 Include set per unit
- Adding `#include "Resource/Json/JsonCppLoader.h"` (pulls jsoncons) changes inline/COMDAT
  choices: once `jsoncons::json::parse` is instantiated, `~basic_string` becomes
  `jmp _Tidy_deallocate` and callers CALL `_Tidy_deallocate` (0x4f98a0) instead of inlining the
  dealloc body. EnchantMgr fn_05543 74.4 -> 92.1, fn_21253 91.2 -> 95.2.
- Unit-specific: across 154 units a net LOSS (one 99.8 -> 20.5). Test per unit, keep winners.
- Use it when the diff is "ours inlines the string-dealloc body where the original calls
  0x4f98a0". Forcing that from the linkage header instead is a big loss.
- Literals read from memory instead of immediates in inlined string copies = header-defined
  data in the original TU (ATL `statreg.h` made fn_22122 exact).

### 2.8 `~basic_string` rule
Only fix sites where ONE side has the inline dtor body (`cmp [s+14h],10h ... cmp 1000h ...
call ??3`) and the other a call. Predictor: string returned by a call -> usually called;
built inline (literal, ctor, assign) -> usually inlined. Named-vs-temporary is refuted. Never add
dtor noinline/extern lines unless the original inlines it nowhere in the unit.

---

## 3. Translation-unit composition moves

Finding the callers of an address: scan `.text` for `E8` calls whose target is that address, and
map each call site to its unit by address range. Read inline decisions with `/d2inlinelog`.

### 3.1 Move a caller so a callee stops (or starts) being inlined
- **Single-caller inlining.** The original calls a helper; ours inlines it, the inline log says
  `(callgraph decision)`, and one of our callers is the helper's ONLY caller in its unit -> move
  that caller (with its local enums/structs) to the unit holding the helper's other callers; the
  log flips to `(rejected)`. Proof: fn_21612 80.4 -> 100 (moved next to fn_21790, batch 33382);
  fn_21643 0.9066 -> exact; fn_07958 0.9891 -> 0.9991 (batch 34785: the original calls the
  compiler-generated vector deleting dtor `??_E` out of line, ours inlined it as single use; moving
  the other `delete[]` user, a small dtor, into the unit fixed it).
  - Unregistered caller: the helper's only other original caller is an UNREGISTERED function (gap
    in the OFFSET sequence, the call scan attributes it to a neighbour): register it
    (`td symbol new function 0xADDR`) and reconstruct it.
  - The call must resolve to a named symbol: fn_07958 needed fn_07999 (0x756E70) named as the
    `??_E` of `basic_string`.
- **Destructor variant.** When the original calls the child's deleting dtor out of line, move the
  dtor to the unit with the child class's code and write `delete this->root` instead of an explicit
  dtor call plus sized delete (fn_45813 ~UITreeView 88.8 -> EXACT).
- **Reverse: original inlines a real member, ours calls it or uses a copy.** If a callee is
  open-coded in unit A but called out of line everywhere else (`E8` scan: every caller in other
  units calls it, none sits in A's address range), the caller lived in the member's original unit.
  Move the member's definition, unchanged, into the caller's unit and call the real member. A
  hand-written lambda, local copy or free static copy taking a pointer does not reproduce the code.
  - fn_23916 0.9792 -> exact (merged 8d902f2d8): `g_session.FindAchievementRecord(id)` (fn_23766)
    moved in, stays exact. Signature: an inlined `map::find` + `!= end()` that is NOT
    jump-threaded (`mov ecx,[head]` after the lookup call, then `mov eax,ecx; cmp eax,ecx; je`),
    knock-on preheader scheduling and a missing 16-byte loop-head alignment pad later on; the
    local copy threads the compare and loses the pad. The body also needed
    `if (found != end) {}` (not an early return) for the preheader order.
  - fn_11512/fn_11515 exact (batch 34523); fn_19885 0.73 -> 0.97 (local result, not merged).
  - Recursive helper (MSVC inlines one level at the depth-0 call, section 2.5): move the helper
    into the caller's unit and replace a hand-inlined loop with the call (fn_17660 exact, batch
    34728).
- **Out-of-unit callee hides EH flag bits.** A by-value-returning callee that is declared
  `__declspec(noinline)` or defined in another unit gets no conditional-EH-temp flag bit in the
  caller. Signature: the original's first conditional temp flag is bit 4 and one temp slot is
  shared; ours starts at another bit. Check the callee's address: DisplayUrlTextTag (0xA7FEC0) lies
  inside the UIWindow.cpp block; moving it there unchanged (still exact) and dropping `noinline`
  restored flags and slots (fn_16978 0.8741 -> 0.9994, fn_16977, batch 34497). Same-function
  shape evidence:
  - `cmp ecx,eax; je` before the string assign = `s = Func(s);` (operator= self check on the
    returned temp).
  - Global object pointer loaded before a by-value argument copy = it was a local
    (`Parser* p = g_parser;`).
  - A separate copy-constructed result string returned at the end =
    `std::string fitted(display); ... return fitted;`.
  - A byte-temp slot mismatch around a shrinking loop: write `resize(size() - 2)` /
    `resize(size() - 1)` per branch, not one resize with a computed length.
- **IPRA static-unit lever.** A caller-saved register (edx) kept live across a cdecl call means
  the callee was `static` in the caller's unit: inter-procedural register allocation knows it
  doesn't clobber edx -> move the callee into that unit as `static`. fn_17688, fn_17673,
  fn_17676 exact (IntersectsBounds into WorldObjects.cpp) (local result, not merged).

### 3.2 Merge units whose addresses interleave
- **Name order reveals units.** Within a unit the exe orders functions by METHOD NAME, then class.
  Interleaved addresses of two of our .cpp files = one original unit. A unit of ours ordered by
  method name across classes (UIMessageBox.cpp: OnCreate..., OnDestroy..., Paint...) mixes several
  original units.
- **Merge.** `td maintenance submit --files <kept.cpp> --delete <removed.cpp>` (naming the deleted
  file in `--files` errors ENOENT). Proof: ModelResourceV2.cpp -> ModelResource.cpp, 4 functions
  +1.4..+4.0, 0 exact lost. ReadVersion3 needed `ModelNode* const& node = *it` to keep its size.
- **Misplaced function.** A function whose address lies INSIDE another unit's contiguous block
  belongs to that unit (DecodeSprite -> SpriteAtlas.cpp; fn_01828 87.2 -> EXACT).
- **Alphabetical run.** The exe's SendMsg overrides sit in class-name order (UINewChatWnd ..
  UIQuickSlotWnd .. UIShortCutWnd), so UIQuickSlotWnd::SendMsg (fn_12752, also an out-of-line
  `~ITEM_INFO` caller) shared UIShortCutWnd's unit. Ours inlined `~ITEM_INFO` at the item-case exit
  of fn_12760 (single user in UIShortCutWnd.cpp); moving fn_12752 unchanged restored the call and
  the EH states: fn_12760 0.9349 -> 0.945 (batch 34801).
  - A header-inline COMDAT routed to the old unit (fn_12543 CSkillInfo::operator=) then shows in
    `td check` only under the unit named first; the server withdrew the unchanged moved function
    and kept the payload.

### 3.3 Split a unit when same-TU callee bodies let the optimizer cache a value
- **Symptom.** The original reloads a singleton/global/field (or keeps EH states around an inlined
  `GetInstance()`) after a call; ours keeps it in a register or CSEs the reload, because the callee
  body is visible in our TU and proven not to write memory. Example: the original tests a field,
  calls `ServiceOptions::Get`, then reloads the field (fn_06380 0.8734 -> exact, local result, not
  merged).
- **Scratch-delete test.** In a scratch variant delete the same-unit callee bodies (keep
  declarations). Target +5 or more (or exact) -> bisect the callee and split the original's
  contiguous address block into a new unit at the address gap (fn_06380: the STL tail
  0x6C2B10-0x6C40A0 ends unit A); linkage `.cpp.h` copy, same shape, cross-unit accessors made
  `inline` in the header. Target drops -> the original inlines it, don't split.
- **Verify** (a) the callee is OUTSIDE the target's contiguous block, (b) the gained instructions
  exist in the original (fn_06203 was a false positive: `sar` where the original has `shr`).
- **Proofs.** ClientMessenger -> EquipmentProperties (fn_05620 77.0 -> 93.7, three exacts);
  WorldViewMgr.cpp (fn_04376 69.9 -> EXACT); GameModeActorPick.cpp (fn_21328 78.5 -> EXACT).
- **Best candidates:** callees returning a struct or string BY VALUE (GetEquippedItemAt,
  SkillUseTextPercent/Flat). Hit rate is low (2 of 327 targets), test every move.
- **Inline prelude specializations follow the code.** Ones only the moved code uses stop being
  emitted in the old unit, so their DB unit must move too (fn_06344, fn_06408; needs maintainer:
  DB unit change).
- `/EHsc` nothrow inference: one opaque out-of-unit leaf restores EH frames, so a missing TU split
  can look like a wrong EH flag.
- Gate rejects `extern` declarations inside a unit: put them in the subsystem header.
- A split that changes codegen is "function work": submit under the function's task id.

### 3.4 New unit to scope a prelude line
- **Unit-scoped prelude via a new unit.** A prelude line (see section 4.2) fixes the target but
  drops co-unit functions (fn_03818 `string::assign` extern template; fn_16962 `_Traits_find`
  forceinline). Move the target (and the callers that need the line, with their statics) into a new
  unit whose own prelude carries the line. It merges as an ordinary function batch with the new
  .cpp and prelude in `--files`. Proofs:
  - fn_16962 0.726 -> exact (batch 34629): TextLinkInfo.cpp +
    `template __forceinline std::_Traits_find<...>`.
  - fn_11750 0.8521 -> exact (batch 34447): the original calls
    `?allocate@?$allocator@D@std@@QAEPADI@Z` out of line where ours inlined operator new;
    `template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);` in
    UIMessageBox.cpp dropped 10 neighbours, so the function moved to
    Source/UI/Replay/UISelectReplayDataWnd.cpp with that line (it also uses a literal path prefix
    instead of the extern array, so the length is known). fn_11820 (same class) moved in after:
    0.9988 -> 0.9992 (batch 34465, one inlined `_Calculate_growth` `lea` operand order flipped). No
    other UIMessageBox.cpp function showed an out-of-line STL helper.
  - fn_05604 exact (batch 34744): own prelude with `template __declspec(noinline)`
    `_Find_lower_bound`.
  - fn_04822/fn_04824 exact (batch 34474): ~SecureByteBuffer is inlined into some original callers
    (they call `~vector<uint8_t>` out of line), its standalone copy inlines `~vector`/`_Tidy`, and
    its address neighbour ~CipherModeBase calls it out of line; ours had the opposite. A
    GPak.cpp-wide forceinline dropped 70 neighbours. Fix: define the helper inline in the header
    (annotation moves with it), move ~CipherModeBase into Source/Archive/GPakCipherModeBase.cpp
    whose prelude has `template __forceinline std::vector<std::uint8_t>::~vector() noexcept;` and
    the same for `_Tidy() noexcept`.
- **Copy the source unit's prelude lines that matter.** A moved function identical but "different
  EH code or metadata": copy the old unit's `__forceinline ~map/~_Tree/_Erase_tree` lines into the
  new prelude (fn_14559 0.9962 -> exact, local result, not merged).
- **List the new prelude in `td check` files:** untracked files are not copied to build-head.
- **Check address neighbours first.** If the functions a prelude line drops sit right next to the
  target in the address range, they shared its original unit: the gap is per-site inline budget,
  not a unit split (fn_10406, fn_10763, fn_09748).
- **Move template instances to another unit through a header** (fn_04889 exact, batch 34491).
  Move the template member definition, with its annotations, into the shared header; move the
  instantiating specializations (`make_shared`, `_Ref_count_obj2`) between unit preludes, leaving
  declarations behind.
  - Move virtual template members (IsForwardTransformation) too, or nothing instantiates them.
  - Callees from a third unit that lose callers need `noinline`.
  - A header-inline function that the new unit now emits needs its task held: `td region claim`
    on its unit (`td claim` of a done task returns 409).

### 3.5 Header functions: a displaced address and a `noinline` marker

- **Symptom.** A small function lies between the functions of another unit, several units call it
  out of line, and our source needs `__declspec(noinline)` on it or a hand-written copy of its body
  at some sites.
- **Cause.** It was an inline function in a header. Every unit with several calls emits a copy, the
  linker keeps the first, so its address shows the unit that emitted it. A copy written by hand
  hides a caller: the remaining single call is then inlined, which is what `noinline` repaired.
- **Source form.** Define it in the class in the header (the `// OFFSET` and `// FUNCTION` lines
  move with it), write **every** hand copy as the call, remove `noinline`. Moving the definition
  alone lowers the units that still hold copies (measured for one helper: two callers at 0.681 and
  0.922, exact again with their copies written as calls).
- **Proof** (all byte-identical): `UIWindowMgr::SetChatInputText` fn_11818 (`994ae94f1`),
  `CRenderObject::GetElapsedFrames` fn_21056 without `noinline` (`15f46f67a`), the
  `CenterOnViewportX/Y` helpers, which replaced local duplicates in many files (`553b9a937`).
- **When it is not one.** No caller and no vtable entry, or callers only in units other than the
  surrounding one: an inline function would not have been emitted there, so it is an ordinary
  function of the surrounding unit (76 of 120 displaced functions). A caller unit with a single
  out-of-line call also speaks against it, unless our split of that unit is wrong. Refused:
  `CSession::SetTraitStat` fn_21599 (two callers fall to 0.097 and 0.866),
  `CSession::IsMonsterClass` fn_21065 (six exact callers fall).
- An inline virtual is kept from the first unit that emits the vtable; its address says nothing
  about hand copies.

### 3.6 Limits
- Early TU moves done WITHOUT the inline log were 4/4 net losses (fn_03506 76.7 -> 23.3); each
  unit's prelude encodes per-TU choices the moved function doesn't share.
- Of 22 (function, helper) pairs, only 5 fit the single-caller pattern and all 3 moves prototyped
  lost ~-24 net. Treat unit membership as closed on current main unless the inline log and the
  call scan both prove it.
- **Placement is mostly exhausted.** Of 796 improvable functions, 83 have callees missing on one
  side; moving 34 functions to their address-cluster unit improved none. Most remaining flags are
  per-site inline budget, tail merging or folding.
- Definition ORDER inside a .cpp changes nothing.
- Orphan copies (no xrefs, body inlined elsewhere) are normal .cpp functions; making them inline
  or moving them to a header drops the copy (NaviNpcLook -43, UIWindow::Destroy -36).

---

## 4. Scoring and shaping STL/template instances

### 4.1 Binding an STL instance to its task
- **Explicit specialization with the header body.** `// OFFSET` + `// FUNCTION` directly above a
  `template <> std::X<...>::member() { <body copied from MSVC 14.29 header> }` binds (td binds to
  the compiled function starting within 12 lines). A bodyless `template ...;` never binds; struct
  wrappers score the wrapper. WhisperBlockMgr fn_47696 78.0 -> 96.8, fn_47701 66.3 -> 93.0.
- **Write `inline` explicitly.** Members defined inside the class in the header are implicitly
  inline (GPak fn_05093 69.8 -> 100, fn_05132 66.3 -> 100).
- **Twins that SOME callers inline:** make the specialization `inline` (34 iterator `operator++`
  exact; callers keep inlining AND the COMDAT is emitted). Spelling: `template <>` on its own
  line, then `inline` before the return type; `inline template <>` is C2059 (section 2.6, link
  safety). If no caller inlines it, `inline` can stop emission (fn_17866, fn_03495): use the
  plain form, but only in one prelude, or the link fails with LNK2005 (section 2.6). A plain
  specialization makes every caller call it (iterator `operator++` -20 exacts, ~UIWindowMgr
  100 -> 75).
- **Syntax rules.** Member templates need two `template <>` lines; protected return types need a
  trailing return type; private `_Mybase` needs an alias; keep `constexpr`/`noexcept` exactly;
  compiler-generated members can't be specialized (C2995). Never copy header comments or
  `_ENABLE_STL_INTERNAL_CHECK` blocks.
- **C2908/C2910 (specialization after instantiation).** Move the definition above anything that
  instantiates it; when includes instantiate it first, declare the specialization (`template <>` +
  signature + `;`) right after `#pragma once`, before the triggering includes, with forward-declared
  element types, and keep the definition at the end. 25 of 26 recovered (batch 33880). Not
  possible for private nested element types (fn_02068).
- **Symbol-record fixes.** When a `// FUNCTION` sits on a wrapper whose original address IS the
  STL body, fix the record: `td maintenance symbol <id> --size N --decorated <mangled name from our
  .cod PROC line>` (fn_47693/47696-47701 35-77 -> 65-90).
- **Explicit-instantiation mangling follows parameter spelling.** Top-level const turns `PBD` into
  `QBD`; non-const `_Traits_compare` prelude lines give an unresolved callee.

### 4.2 Prelude lines: inline/out-of-line per callee
- **forceinline/noinline per callee.** In the unit prelude add `template __forceinline <callee>;`
  when the original inlines it, `template __declspec(noinline) <callee>;` when it calls it. Five
  37-59% instances to 100. Fails when the same callee is inlined in one function and called in
  another in the same unit; then scope the line with a new unit (see section 3.4).
  - noinline (not extern) let the key-size hoist happen: fn_17856/fn_17996 exact (local result,
    not merged).
  - Skipped STL bodies: noinline `_Traits_equal` makes `_Find_last` / `_Forced_rehash` exact
    (0.49-0.51 -> 1) in units without that line; dropping a stale forceinline `_Umove` made
    `_Insert_range` exact; noinline `_Change_array`/`allocate`/`_Umove` made 8 out-of-line vector
    growth helpers exact (needs maintainer: skipped tasks accept admin patches only). Of 1,952
    annotated skipped tasks, 79 differ only by the noexcept +5 `int3` padding and 73 are
    instruction-identical with the DB extent including the catch funclet.
- **Extern copy-ctor blocks store merging.** Ours zeroes `[ecx]`, `[ecx+10h]` and `[ecx+14h]`
  before the `movups` where the original stores `[eax]=0` once -> remove
  `extern template std::string::basic_string(const std::string&)` from the unit prelude
  (fn_12835/fn_46632 exact, local result, not merged). Unit-specific: removing it from the other 17
  preludes breaks an exact function in each.
- **One-line ablation.** A prelude line can be stale for one function and needed by the rest of the
  unit: remove one line at a time and compare the whole unit. Rarely a pure gain (fn_10777 +0.013,
  batch 34776; fn_00918 exact, needs maintainer: admin patch).
- **Measuring prelude edits.** Use `td check`; a prelude-only change must also name the unit .cpp
  in `--files`. For new preludes, name the new `.cpp.h` AND the owning `.cpp`, `git add -N` them,
  and measure the baseline in a second slot (`git stash -u` fails with intent-to-add entries).
- **Rebasing prelude patches.** After a conflict at the file end, re-check that every block still
  has its leading `template <>` line (one rebase lost 13 exacts silently).
- **Call-list triage:** ignore `_Tidy_deallocate` vs `??1basic_string` differences (ICF).

### 4.3 Picking the right instantiation
- **Local exact but server not = callee identity.** Check the names in the call relocations: e.g.
  `m[i]` calls the `tuple<const K&>` pair ctor where the original uses `tuple<K&&>`
  (`m[std::move(i)]`, fn_11353).
- **Hidden callee mismatch.** An STL callee's "different EH code" only shows once the caller's size
  matches; compare our instance body directly with the original address.
- **Insert argument spelling picks the emplace instantiation.**
  - "different EH code" on an emplace whose original builds the node before hashing = the
    non-key-extractable path: the pair's first type differs from the key. Write
    `insert(std::pair<unsigned int, T*>(key, new ...))`; `{}`, `make_pair` and `pair<int,...>` take
    the extractable path (fn_06201 exact, batch 34559).
  - Extra stack copy of `&_List` + 12 B dword copy = `std::make_pair`; string copy ctor on the key =
    `value_type(k, v)`; EH state +2 = `try_emplace` (piecewise). fn_05974/05975, fn_02887,
    fn_00909/00912 (needs maintainer: DB renames, names were derived from our code).
- **push_back-sized copy returning the element (`add eax,8` before `ret`, or element in eax) =
  `emplace_back`.**
  - Non-const lvalue: use `emplace_back` so it gets its own `_Emplace` instantiation, and add
    `template __declspec(noinline) decltype(auto) std::list<T>::emplace_back<T&>(T&);` (only
    compiles with `decltype(auto)`) (fn_06197, batch 34553).
  - Const lvalue (C++17 `emplace_back<const T&>`): `emplace_back(constLvalue)` at one site +
    `push_back(constLvalue)` elsewhere gives two references: rejected at the direct site, inlined
    inside push_back, no prelude line needed (fn_19549; needs maintainer: DB rename; fn_19541 is
    `_Emplace_reallocate<const PathCell&>`).
- **`s.erase(s.begin())` and `s.erase(0, 1)` inline differently** (a two-branch clamp vs a cmov):
  pick the one the original shows.
- **Inline map find.** `cmp node, head; jz` then use of `node+0x14` =
  `auto it = m.find(k); if (it != m.end())` inline, not a pointer-returning Find helper (`cmovne`)
  (fn_19852).

### 4.4 Element type fingerprints
- **Mapped type from the emplace value copy.** `mov al,[arg]; mov [node+0xc],al` = a 1-byte mapped
  type. One STL copy shared by several units means they all use the same element type.
- **Enum element type.** A vector instantiation whose `_Xlength` copy belongs to one unit holds an
  enum element type (`std::vector<MSGSTRINGID>`, fn_09748 +0.03, batch 34547).
- **Element-by-element copy where ours calls memmove = element not `is_trivial`.** v142
  `_Uninitialized_move` memmoves only for `_Really_trivial` (is_trivial + trivially assignable);
  default member initializers (or a `std::pair` element) give the loop while keeping the aggregate
  (fn_07917, fn_02138, fn_02159 exact, needs maintainer: admin patches).
- **Special-member fingerprint.** Out-of-line copy loop + memset value-init + `T x{}` zero-fill in
  callers = user copy ctor with `T() = default` (fn_02400); member copy ctor (e.g. string) inside
  `_Umove` = user-declared dtor suppressing implicit move (fn_10237/10238); memset then member ctors
  in `_Ufill` = defaulted/implicit default ctor (fn_07803/07769). Pick the variant whose
  `--includers` check leaves callers alone (DMIs dropped ~20 SpriteAtlasRecord callers).
- **C array vs `std::array` for non-trivial elements.** When the original dtor/ctor calls
  `eh_vector_destructor_iterator`/`eh_vector_constructor_iterator` directly,
  `std::array<std::string,N>` -> `std::string v[N]` (fn_47692 76.9 -> 100). The reverse also
  happens: fn_08774 proved the original uses `std::array` (it emits `~array`); check which.

---

## 5. Locals and temporaries

MSVC keeps a named local in a stack slot or register exactly as long as the source makes it live,
and it re-reads memory the source re-reads. Most levers below are about matching the original's
set of locals: remove the ones it didn't have, add the ones it did, and give them the right scope.

### 5.1 Remove invented locals; re-read instead of caching

- **Remove locals/temporaries the original doesn't have.** fn_10762 90.8 -> 99.95 (read
  `text[position]` directly), fn_17556 10.1 -> 16.0 (recompute corner positions in each
  SetPoint), fn_19771 34.9 -> 37.3 (drop `height`). Remove invented helper boundaries too.
- **Cached field local vs re-read.** Drop the cache only when the original's disasm reloads
  `[reg+off]` at each use (fn_11353 88.7 -> 91.6, fn_19566, fn_46216, fn_19144; fn_19874, where a
  `movzx` reload plus `cwde` for `/2` shows it, and removing the local frees a callee-saved
  register). `mov [ebp-x],9; idiv [ebp-x]` with repeated global field loads also means the source
  re-read the fields at each use (fn_24372). Limit: over 235 cached locals, most LOST heavily when
  removed (fn_01839 99.4 -> 18.4); count the field loads first. fn_19917 does cache it.
- **Case-local member pointer steals the `this` register.** Symptom: a whole-function register
  rotation (original `this` in edi, a case temp in ebx; ours the reverse) in a big SendMsg switch.
  One case had `UITabControl* tabs = this->m_tabs;` used twice; reading `this->m_tabs` directly
  restored the original assignment everywhere (fn_13825 0.9558 -> exact, 34855). Find it with a
  register-permutation diff (map original registers to ours per instruction; a consistent
  permutation = rotation), then look for a pointer local caching a member inside one case. Same
  idea for any long-lived pointer local the original lacked.
- **Constant global copied into a local** gets spilled; read the constant inline so MSVC reloads
  it (fn_12602 69.0 -> 69.9). Limit: only when the original RELOADS after a call; in short math
  functions the local is correct.
- **No temp between computing and storing.** Write `*it = ...` in each branch, not `next = ...;
  *it = next;`: the temp blocked hoisting of loop-invariant constants (fn_45459).
- **Single-read local gets rematerialised.** The original loads a field inside a branch and again
  from memory after the join, while ours hoists one load into a register (often an extra
  `push ebx`). The original read the field once into a local (`int alpha = p->alpha;`), and MSVC
  re-loads the unmodified memory at each use; two separate field reads instead get merged into one
  hoisted register. Aliasing stores ruled out. fn_45936 0.84 -> 0.95 (34558), fn_18872 exact
  (local result, not merged).
- **Uninitialized local in the original.** `int emotion;` not `= state` when constant-folded tails
  merge where the original's don't (CNpc::SetState 0.48 -> 0.995). Same for a local assigned only
  on success and read on the failure path: the original loads a slot with no store on that path
  (fn_22349 exact, 34630, dhxj `l_TraceAI`). Initializing it to a fallback value changes register
  use and layout.

### 5.2 Add the named locals the original had

- **Hold a value in a named typed local.** `HRESULT hr = Direct3DCreate9Ex(...)` instead of
  inline in `FAILED(...)`; `auto cookie = ...`; three 99.7 -> 100 merges. Use when 0.1-0.3% off
  and the difference looks like operand order of an inlined call.
- **Early field read into a local.** A `this->field` load placed early and spilled in the original
  means the source read it into a local at that point (fn_13823 +0.02, 34555).
- **Cache a repeated global load in a loop-local.** With a third use the allocator stops spilling
  across a call (fn_10763 +20.9 points, net zero bytes).
- **Cached member pointer across a loop.** The original spills a member pointer across a loop but
  reloads the member inside the body: cache it in a local for the loop start and the tail, keep
  `this->member` in the body, and read the entry count into an int local (fn_13810 0.79 -> 0.96,
  34657). Under the alignment scorer, structurally closer variants of a different size can beat
  equal-size ones.
- **Loop-scoped member/container alias.** `auto& items = this->m_items;` scoped to EXACTLY one
  loop when the original keeps `lea reg,[this+off]` live across it (fn_09662 86.2 -> 95.4,
  fn_21257 82.9 -> 91.8). Never function-wide; hit rate ~1 in 65 loops.
- **Field reference base.** `lea reg,[p+off]` once then `[reg]` everywhere = a function-entry
  `const T& f = p->field;` (fn_21334). More generally a reference alias (`State& s =
  this->state;`) pins a base register; caching a global pointer (`CMode* mode =
  g_modeMgr.currentMode;`) is the mirror case. Read the original's addressing to decide.
- **Store through a reference local keeps it ahead of a later load.** The original stores a member
  before loading another member of `this` that ours hoists above the store. Writing that one store
  through a reference local (`std::uint32_t& actorId = this->balloonActorId; ... actorId = id;`)
  blocks the hoist (fn_21310 exact, 34658). Fits where the function already uses reference locals.
- **Const-ref rhs local for compound assignment.** A lone `addss` operand swap in an inlined
  `vector3d::operator+=` where the original loads the lhs first: `const vector3d& rhs = member;
  lhs += rhs;` (fn_21097, fn_20054 exact, 34628/34634; fn_20054 also needed dhxj's `a = b + a`
  with a unit-local inlined `operator+`). Works in both directions: a const-ref local on the second
  operand flips the memory-operand load order either way (fn_19941 exact, 34655). It does not
  change destination-register choice or xmm naming.
- **Use the returned reference.** When an inlined helper fills an out-param and returns `T&`,
  bind and use the returned reference: `matrix s; const matrix& r = GetScreenRotation(s);`
  (fn_18826 0.8511 -> 0.9537, 34551). Using `s` directly compiles like a hand-written copy.
- **Named local when the original materialises a value before the pushes** or doesn't
  reassociate: `const std::size_t packetSize = length + 4; char* packet =
  static_cast<char*>(_malloca(packetSize));` gives the original's `lea eax,[len+4]; lea
  ecx,[eax+8]`; without the local MSVC folds to `lea ecx,[len+12]` (fn_45487, two sites).
- **Name the arguments before a call with several of them** when only the registers of the pushed
  values are swapped (ecx/edx). fn_19755, fn_21993, fn_12132 exact (`3bd7a821a`, `f07ce2fc2`,
  `792812fba`; the commits also change other lines). The reverse exists: a name that
  keeps a value in a slot or evaluates it too early has to go; fn_21194, fn_13420 (`54a05444b`,
  `6518208e8`: `LookupMessage(...)` back inside the call).
- **Name a condition once and derive the second value from it after the branch:** `const bool
  mipmapped = a && b; if (mipmapped) {...} const UINT levels = mipmapped ? 0 : 1;` instead of
  setting `levels` in both arms (fn_02480 exact, `70061647b`).
- **Named intermediates keep idiv + imul unfolded.** Re-read the field and name the steps:
  `const int row = (y - 17) / rowHeight; const int rowTop = row * this->m_rowHeight; y = rowTop +
  4;` (fn_12287 exact, 34604).
- **Early `c_str()` = a `const char*` local.** Signature: the SSO select (`cmp cap,0x10 /
  cmovae`) is scheduled before unrelated arithmetic. Hoist `const char* text = s.c_str();` and use
  it at the first call only; using it everywhere changes the frame (fn_11266, 34424).
- **Eager flag computation.** If the original computes `flags & mask` before the state compares,
  set a `char` flag with an if-statement and test it with `== 1` (dhxj style). A bool local sinks
  the load (fn_21121 exact).
- **Ternary found-pointer.** A `mov ecx,edi` copy of the value `list::remove` compares against
  means `T* p = it != end ? *it : nullptr; if (p) {...}` (fn_09367, fn_09393 exact, 34528).
- **Double result kept in its stack home.** The original stores `double result` to its home and
  reloads it on the unassigned path: assign the result in each branch, then `if (result != 0.0 &&
  (A || B || C)) result = 0.0;` (dhxj shape), not a bool flag plus a ternary (fn_22343 exact,
  34624).
- **Paired sign locals assigned in every branch.** Two sign locals set by an if/else-if chain:
  `float sx = 1.0f, sz = 1.0f;` and assign both in every branch, X first, including the 1.0f ones
  (fn_22406 exact, 34678, dhxj).
- **Shared stack slot = one reused variable.** Two same-type slots swapped/merged vs the original:
  the original reused one variable (map find result and copy-loop iterator were one `it`,
  reassigned in `for (it = saved.begin(); ...)`; fn_12761 exact, 34915).

### 5.3 Parameters

- **Copy a parameter to a local at the top** when the original loads it into edi/esi at entry
  (fn_23815 93.8 -> exact, with `talks.clear()` after last use). Doesn't carry over to scalar
  params (only a two-word by-value span showed it).
- **Local copy instead of reassigning the parameter** when the original keeps the value in a stack
  slot, not a callee-saved register: `int skillLevel = argument3;` (fn_45487 MM_USE_SKILL, batch
  34212). Reverse: the original stores a full 32-bit result straight into the parameter's incoming
  home -> the source reused the parameter (`argument2 = 4 + count * 4;`, REQ_SELL block became
  instruction-identical).
- **Parameter used directly in one branch.** The original pushes the parameter home slots in one
  branch while the local copy is still made at entry: only that branch used the parameter (GPak
  bodies).
- **Mutate the parameter instead of a flags local.** fn_10110's HighPriest rotation shape, then
  `blend |= this->blendFlags; Submit(p, blend);`: the original keeps the parameter in a register
  from an earlier compare (fn_21106 0.89 -> exact, 34675).
- **Explicit `vector3d(x)` temporary for a by-value argument** keeps an int param in its stack
  slot (fn_21296). Such a temporary is also a register-form trigger (5.7).
- **By-value class parameter first.** An extra class-typed EH state with parent 0 for an argument
  temporary disappears when the by-value class parameter comes first in the single-caller static
  helper (fn_19465 +0.025, 34554).
- **Register arguments without `/GL`: a file-local helper taking a small struct by value.** An
  original that receives arguments in eax/ecx/edx with no `push`, while other arguments stay on the
  stack and the caller cleans up, is not proof of `/GL` link-time code generation. For a `static`
  function the compiler picks its own convention, and a struct passed by value stays on the stack
  even when scalars move into registers. `FindEntry` (fn_46728, VC 2008 unit) took `(table, count,
  nameHash, fileHash)` and the compiler moved a hash into ebx; `static ... FindEntry(const
  GGHashEntry* table, DWORD count, GGHashEntry key)` with `const GGHashEntry key = {crc, hash};` at
  the call gave all 67 bytes (batch 37009). `/GL` and `/arch:SSE2` each matched only part of the
  prologue and were not needed. Before changing compiler flags, try `static` plus by-value
  aggregate arguments.

### 5.4 Call results and argument evaluation

- **Pass a call result straight into the argument list** when the original calls it after
  pushing later args: `ActorNameColor(actor->GetEffectiveJob(-1), aid)` (fn_46324 96.1 -> exact).
  Same for `rand()` in the original's order (0.79 -> 0.99) and `timeGetTime()`
  (BuildLegacyActorEntryPacket 95.6 -> 98.1, per function only).
- **Hoist a call into a local when the original calls it before the pushes.** `{ const char* text
  = LookupMessage(X); SendNotice(..., text, ...); }` at exactly those sites un-merges tails (13
  sites: 46.8 -> 49.4). Classify a site by counting outer pushes after the lookup call (3+ =
  early). Not a sweep. Likewise an argument loaded before the `mov ecx,this` / vtable setup was
  computed into a local first: `const int y = g_mouse.y + 1; menu->Move(g_mouse.x + 1, y);`
  (fn_21307 exact, 34705).
- **Implicit argument conversion keeps argument order.** `f(std::string_view(p), ...)` hoists
  `strlen` ahead of all pushes; passing `p` evaluates it in argument order (fn_18127).
- **Single-expression message.** `Confirm(Format(Lookup(id), x.c_str()).c_str(), ...)` matches the
  original's use of eax and out-of-line `~basic_string` (fn_13433, see 5.8 and 7.1 for its other
  levers).
- **Pass dword fields without a narrowing cast** when the original pushes the dword (fn_19925).

### 5.5 Small aggregates and arrays as locals

A one-element array or pair around a scalar is a sign that the real form has not been found: nobody
writes it, and the exact bytes do not prove it. Use it to learn that a value must look like memory,
then search for the form that explains it (a vector, a struct member, a buffer). fn_46022 became
exact when two such arrays were replaced by whole vectors (`4b276821b`).

- **Read a value through a one-element aggregate.** `char* buffers[1] = {s_buf}; _itoa(v,
  buffers[0], 10);` (also `std::pair`, `std::array`): the value becomes constant only after SROA,
  which renumbers temps (fn_17181 exact, unit 7/7; IntToString exact). `const int sex[1] =
  {packet->sex};` before the job store restores load order (fn_21765, 34930); `Map* entries[1] =
  {&...};` with `it != entries[0]->end()` threads `cmp node,[head]` where a ref/pointer does not
  (fn_23484 exact, 34933).
- **Structured binding over `make_pair`.** `const auto [kind, value] = std::make_pair(x % 10, x /
  10);` keeps the values in a hidden aggregate, so a later `value % 10` isn't folded and the
  original's fresh idiv comes back (fn_21796 exact, 34595).
- **Local array keeps values in slots.** `float v[3]` to normalize in place (`movss xmm,[slot];
  mulss; movss [slot],xmm` per component after an x87 `1/sqrt` store; scalars or `vector3d *=` get
  enregistered; fn_21183 +0.062). `int rgb[3]` instead of three ints: the original stores them at
  entry and reloads with movzx (fn_12777 exact). HighPriest `float waterLevel[3]` instead of three
  float locals fixes x87 spill-slot order (fn_46292 exact). (fn_12777, fn_46292: local result, not
  merged.)

### 5.6 String and class temporaries

- **String temporary slot count follows lifetime.** Two temporaries alive in one full-expression
  (`a = F(...), b = F(...);`) give a second slot; copy the exact sibling's form (fn_21309 74.7 ->
  98.6, frame back to 0x78). Reverse: an extra slot often comes from a NON-string local declared in
  a block; declare it at function scope (fn_21691 92.4 -> 98.8).
- **Keep string/class temporaries named.** Folding them into calls always loses heavily.
- **`$T` flag bits mark inlined by-value returns.** `or flag,bit` after a string is built and
  `and ~bit` at destruction = `x = s.substr(...)`; use the ctor spelling only where the original
  has no flag (fn_16950 0.78 -> 0.9835, 34788; fn_11624 0.88 -> 0.93, 34775). If
  `/d2inlinelogfull` reports "after recursive inlining: can't return by value", wrap the body in
  `do { } while (false)`.
- **rvalue map key without a temp copy = `std::move(var)`.** Signature: the inlined
  `map::operator[]` calls the `pair<const K, V>` piecewise ctor with `tuple<K&&>` (`$$QAH`) and
  passes the address of the loop variable's own slot (`lea eax,[ebp-N]`, no copy).
  `m[static_cast<int>(i)]` makes a temporary (extra slot + copy); `m[i]` binds `const K&` and
  calls the `tuple<const K&>` ctor (`ABH`), which td check reports as exact but is a different
  callee (server penalty). `m[std::move(i)]` gives both (fn_11353 exact, 34510). Compare the call
  relocation symbol names in the object, not only bytes. Same function: HP `UIComboBox::OnDraw`
  shape (`int firstItem = m_vertViewOffset;`, rows at `(i - firstItem)`).
- **const& push of a temporary.** If the original calls `_Emplace_reallocate<const T&>`
  (decorated `@AB...`) where ours calls `<T>` (`$$Q...`), the push bound a const reference. When a
  named local reshuffles the frame, bind the temporary instead: `v.push_back(static_cast<const
  T&>(T(a, b, c)))` keeps the temporary's slot/dtor stores and the const& callee; the const&
  instantiation in the same unit then compiles like the original (fn_19390 0.9267 -> 0.9444,
  fn_19360 0.6842 -> exact, 34530).
- **`push_back(std::move(local))`.** The original stores the new object to its slot and passes
  that slot's address: no extra copy variable (fn_07420/07421 +0.009, 34621).
- **Block-scoped tuple temporary.** `int index; { EquipSlots s = ...; index = std::get<0>(s); }`
  shares the frame slot with later temporaries and pushes from the slot before the ecx load
  (fn_21691 exact, 34589).
- **View->world round trip through the same copy.** xmm swap in a hand-inlined transform with
  identical instructions: `const float*` view/inverse, non-const `vector3d position` copy,
  `TransformToView(viewPos, position, view)`, adjust, `MatrixMult(position, viewPos, inverse)`
  back into the same copy (as `CEZ2STREffect::ApplyHeadOffset`). A fresh `world` local keeps the
  swap (fn_06970 exact, 34817).

### 5.7 Virtual-call register form: class temporaries and float negation

- **Signature.** An int/pointer-returning virtual call is `mov eax,[obj]; mov ecx,obj; mov
  eax,[eax+N]; call eax` in the original and `call [eax+N]` in ours, while void virtual calls in
  the same function stay `call [eax+N]`. Second signature: the trigger also stops the function
  using ebx (no `push ebx`; the original keeps a pointer in esi/edi and spills a copy to the
  frame). An original without `push ebx` but with register-form calls, where ours pushes ebx,
  points to a missing trigger. Proof: fn_22189, fn_21156 exact, fn_22192 0.83 -> 0.94
  (34494/34495).
- **Per call.** A virtual whose result needs a conversion (returns bool/char/uchar/float/u64)
  always uses the register form; short, int, unsigned, long and pointer results do not.
- **Per function: triggers.** Every value-returning virtual call switches to the register form
  when the function also contains (anywhere, even after the call):
  - a class-type prvalue built in a `$T` slot passed by value to a member call or multi-argument
    call (`ZeroVector3d()`, `vector3d(x)`, an `IV()` with a user ctor; `ge->S(gid, x, ZV(), 0)`,
    `ge->M1(ZV())`);
  - a live float/double negation or `fabsf` (`xorps`/`andps` with a 16-byte mask; `-x`,
    `-ClientSin(a)`);
  - a derived-class lvalue (a `ZeroVector3d` local or array element) passed to a by-value
    `vector3d` parameter (implicit slicing copy);
  - a named local direct-initialized through a user ctor with float members (`const ScreenPoint
    start(a, b);`, not `start{a, b}`; fn_12603 exact, 34504); a `const UnitTextureRegion region;`
    local (flips fn_17239 but lowers its score).
  In the mini TUs the object also had to sit in a callee-saved register.
- **Not triggers.** Named locals of the same types (`ZeroVector3d z; f(z)`, `vector3d v = p;
  f(v)`); aggregates (`vector3d{}`, `vector3d{0.0f, 0.0f, 0.0f}`); the temporary as the only
  argument of a free function (`UV(ZV())`, built in place); `static_cast<vector3d&>(zv)` as the
  argument; address-taken int locals; int negation; sqrt/cvt/mul; volatile locals; 16-byte xmm
  constant loads; packed SSE alone; dead or constant-folded negations (`-1.0f`, `0.0f - x`); a
  trivial `NaviCell() {}` ctor on an int-only struct; explicit `NaviRouteLine(...)` temporaries
  (non-trivial dtor); a `const vector2d&` bound to a by-value virtual return.
- **Tally over the original.** 639 register-form vs 12500 memory-form virtual calls in 4171
  functions. All 16 GetStateFlags->IsX register-form sites sit in 8 functions (fn_21156, 22189,
  22192, 22341, 22342, 21959, 17955, 45487), always all of the function's sites; the 48
  memory-form sites are in 15 other functions. Push-set sweep over 819 improvable functions
  (prologue callee-saved pushes): 49 differ, 32 in ebx only (18 original-without-ebx, 14
  original-with-ebx). A sweep compiling 826 improvable functions found 5 with the form swapped.
- **Fix: find the temporary in the original.** Spawn/LaunchEffect zero vectors with `mov
  [ebp-x],0; mov eax,[ebp-x]` for z = `ZeroVector3d()`; a copied position =
  `Spawn(..., vector3d(this->placement.position), ...)`. Add `EffectLists* effects =
  g_effectMgr;` when the original loads ecx before the pushes. Results: fn_05551
  `Spawn(..., ZeroVector3d(position), ...)` 0.849 -> 0.9504 (34521); fn_21970
  `Spawn(..., vector3d(actor->placement.position), ...)` 0.8174 -> exact (34532); fn_22670 every
  `LaunchEffect(id, vector3d{0.0f, 0.0f, 0.0f}, 0.0f)` -> `ZeroVector3d()` 0.8478 -> 0.9427
  (34531); fn_17682 `vector3d(record->position)` plus classic `std::list` loops that reload
  `end()` exact (34502); fn_02081 exact (34537) by passing the temporary straight into a call whose
  object is held across another call in the same expression: `GetGameMode()->DrawTexture(...,
  Load(...), UnitTextureRegion())` (neither half works alone; `UnitTextureRegion()` as the
  argument without the chain did not flip it). AiHomunGetV/AiMercenaryGetV (fn_22341/22342) get it
  from `-ClientSin(angle)`.
- **Remove an extra trigger.** Our `ZeroVector3d` stand-in (the real vector3d evidently has a
  zeroing default ctor) passed to RenderTeiRect's by-value `vector3d` parameters is a
  derived-to-base conversion the original never had. Passing `static_cast<vector3d&>(corners[i])`
  restores ebx: fn_19917 0.9091 -> 0.9315 (with `if (angle >= 360) angle -= 360;`), fn_19914
  0.9343 -> 0.9493 (34527), fn_19883 0.8474 -> 0.8556, fn_19893 0.7374 -> 0.8100 (34529). The cast
  lowers fn_19868/fn_19884: measure each function.
- **Probe (diagnostic only).** Insert `volatile float probe_ = 1.0f; probe_ = -probe_;` as the
  first statement and run `td check`. If ebx disappears and realdiff drops well below the 4 added
  instructions (fn_02081 80 -> 25, fn_22670 1065 -> 618, fn_19044 30 -> 13, fn_06948 86 -> 35,
  fn_19566 48 -> 22, fn_05278 26 -> 12), the original has a trigger ours lacks; it doesn't say
  which. Originals without `xorps`/`andps` need a temporary, not a negation. Never submit the probe
  (section 21 bans volatile steering).

### 5.8 Scope: per-block and per-case locals

- **Block-scoped address-taken locals shrink the frame.** Same code but larger frame: locals passed
  by address (`input.Read(&bytes, 4)`) were declared per block in the original, so they share
  slots. Map which reads share an `[ebp-X]` slot to choose scopes (fn_08021 0.9257 -> 0.9906,
  34782).
- **Function-scope buffer shared by loops.** One function-scope `char buf[24]` shared by several
  loops (HighPriest) gives the right frame; loop-scope buffers shrink displacements (fn_13433
  0.91 -> 0.9576, 34756; 0.9738 in 34761). Same function: int64 locals feeding `__allmul` declared
  in the original's order.
- **Per-case locals.** N out-of-line ctor calls of one type in a switch means a local declared in
  each case (fn_13129; check the frame size, it can still drop). Each case declaring its own
  `message[256]` and doing its own SendNotice calls (HighPriest `Zc_Boss_Info`; fn_21657 exact,
  local result, not merged).
- **One scoped local per call.** Give each Project call its own scoped `alignas(16)` vertex instead
  of reusing one with `= {}` (fn_19925).
- **Late-declared coordinate local.** A `int x = 60;` the original stores right before
  `ToScreen(x, y)` was declared at the top of the case; moving it next to `y`, with `const int
  height = std::min(count * 16, 48);` replacing `if (height > 48) height = 48;`, made fn_11805
  exact (34464). Angles likewise: declare each next to its first use when the original interleaves
  angle wraps with table loads (fn_19985 +0.062, 34724).

### 5.9 One more spill or no ebx, without a class temporary

The remaining cases of this class had small, different causes. Check these before looking for a trigger
of section 5.7:
- **Convert at the read.** `const int id = static_cast<int>(lua_tonumber(state, -3));` instead of a
  `lua_Number` local that is converted later (fn_05455 exact, `8fbee0c41`).
- **Which of two strings is a `string_view` and which a pointer with its length.** Swapping the two
  forms gave fn_05278 exact (`7745ebae8`).
- **Two related scalars were a pair.** `float scaled[2] = {x, y};` then two member stores (fn_19044
  exact, `a2427bf92`); a `std::pair<int, int>` position parameter instead of `int x, int y`
  (fn_19633 exact, `b4c9b8e9d`, which also gives each `GetCell` call its own buffer).
- **Read the receiver and the arguments of a call into locals first**, plus the `ZeroVector3d()`
  temporary (fn_21975 exact, `582df1623`).
- **The true unsigned type** instead of `int64` plus casts (fn_01856 exact, `b480578ee`), and an
  initialising helper that stores its fields in the natural order (fn_03436 exact, `39b35773e`).

### 5.10 /GS parameter copies (`$GSCopy$`)

- **Symptom.** The original reads a parameter from its home (`[ebp+8]`) after a call; ours loads it at
  function entry and keeps it in a register or in a slot our listing calls `_x$GSCopy$`.
- **Cause.** `/GS` copies a parameter when both hold: (1) the function has a buffer local:
  `char[5]` or larger, `int[3]`, a struct with an array, a 16-byte struct without pointers,
  `std::string`; not `char[4]`, `int[2]`, an 8-byte struct, a 16-byte struct with a pointer,
  `std::vector`. (2) the parameter, or a value read through it, visibly reaches a store address, a
  `memcpy` destination, a call argument, or a local whose address is passed on. Only reading it for
  arithmetic, or copying from it into a global, does not count. The declared type of the parameter
  does not matter.
- **Source form.** The compiler loses the trail in a class object with a constructor.

  | copied | not copied |
  |---|---|
  | `v->front().a`, `v->back().a`, `v->data()`, `(*v)[i].a` | `v->begin()->a`, `v->rbegin()->a` |
  | range-for whose element goes to a call | `for (auto it = v->begin(); ...)` with `it->a` |
  | `memcpy(x, ...)` | `memcpy(std::span(x, n).data(), ...)` |

  One direct use is enough to bring the copy back, so change every use. If the original has the copy
  and ours does not, go the other way.
- **Proof.** fn_51452 0.9644 -> exact by `front()`/`back()` -> `begin()->`/`rbegin()->`
  (`62a0c354b`). All rows were also compiled alone with the unit flags; with `/GS-` none of them
  loads the parameter early.

---

## 6. Statement and declaration order

### 6.1 Store and load order

- **Field copies that come from MEMORY LOADS keep source order.** fn_20137 -> 99.5 (copy x,y,z,
  not y first). Constant stores, computed float stores and commutative operands are scheduled by
  MSVC (closed as a sweep; only plain field-to-field copies).
- **Crossed globals = store order.** Globals that look crossed usually mean our source stores them
  in a different order; check that before changing annotations (fn_23604 +0.10, 34544).
- **Decompiler fields shown as locals.** Compute into the fields in the original's store order
  (fn_22569 +0.08, 34716). Independent field assignment order can also change register allocation
  (fn_08021). Conflict: earlier tests found the order of independent stores to distinct globals
  and of register-resident locals byte-identical (closed); fields with a live base can differ.
- **`a = b = v` stores b first** (fn_24301).
- **Byte color stores in if-chains follow reversed source order** (fn_19879).
- **Field reads into named locals in a sibling's order.** Read rect fields into named locals in the
  order a sibling function in the unit does; reverse commutative operands (`- right - left`)
  (fn_48427 0.9875 -> 0.9995, 34925).

### 6.2 Declaration order

- **Hoist a pointer-field load by moving its declaration.** `auto* camera = mode->camera;` above
  `vector3d light{}` (fn_21185 84.1 -> 85.6). Declaration order only matters for STACK locals
  (arrays, spilled values); when the original's array slot order differs, reorder the statements
  that first compute/use them (fn_19886 68.8 -> 70.5).
- **Locals computed before an inlined helper** change operand order inside it (read
  `quad.image->surface` into `texture` before `image = quad.image`: fn_10110 exact).
- **EH state order gives local declaration order.** Unwind states are numbered in construction
  order; declare locals in that order (`start`, then `values`, then `name`; fn_23509 exact, 34543).
  In switches, case order sets the EH state numbers of temporaries (fn_13433).
- **Early `cvttss2si`.** Convert to an int local at function start (`const int roll =
  (int)state.roll;`) when the original converts early (fn_19783).
- **Ternary initializer -> function-scope zero + later `if`.** Signature: the original stores the
  tested value to its slot, then `test; mov ecx,K; mov eax,0; cmove eax,ecx` (a `mov reg,0` after
  the test), where `int n = v == 0 ? K : 0;` gives `xor` before the test. Declare `int n = 0;` at
  the top of the function and write `if (!v) n = K;` after computing `v` (2008 client shape)
  (fn_11746 0.9506 -> exact, batch 34476). Placing `int n = 0;` next to the `if` did not work.
- **Result in the wrong register.** Declare an early zero-initialised local (`const char*
  jobTabs[4] = {};`) just before its first use so eax is free (fn_13810 85.3 -> 88.7). Rare;
  scattered eax/ecx swaps are register allocation.
- Late declaration of a local next to its first use (coordinates, angles): see section 5.8.

### 6.3 Arithmetic and operand order

- **Constructor arguments evaluate right-to-left; braced `{a, b}` left-to-right.** Switching fixed
  a width/height read order (+2.4%).
- **Accumulation order of a stepwise sum.** `int end = bytes; if (...) ++end; end += absolute;`
  (fn_11260 87.9 -> 91.9; the other order 55.7). One-off.
- **Accumulate in place.** `width += bitmapWidth` before the `maxWidth == 0` default, then
  `maxWidth < width`, instead of `a + b > max` at the end (fn_48518 exact).
- **Additive grouping.** MSVC regroups `d += a; d -= b` as `d + (a - b)`. Write `const int b =
  field; int d = step - b + a;` for the original's sub-then-add order (fn_12678 realdiff 14 -> 4).
- **Float operation order is real** (not associative): match `(end + 1.0f - start)` vs
  `(end - start + 1.0f)` exactly (fn_16922).
- **Scale or offset a vector as a whole first.** Signature: wrong xmm register or load order around
  `a.x * k + b.x + ...` written per component. `const vector3d ahead = forward * k;` and then
  `right.x * step + baseX + ahead.x`: fn_03154 exact (`f1f990d99`, the only change). Build a corner
  as one `const vector3d start = {...};` and copy it to its target: fn_46087, fn_46022 exact
  (`64bf51ffd`, `4b276821b`). Limit: no gain on fn_07056, fn_45459, fn_07039, fn_46193, fn_06930,
  fn_18903.
- **Table reads inside products.** Float products with the wrong operand order where the code reads
  sin/cos tables into named locals: read the tables inside each product (`g_sinTable[tilt] * scale
  * g_cosTable[index]`) and compute the single-factor term first, like the exact sibling (fn_46232
  exact, local result, not merged).

### 6.4 Port the original source's statement order

- **HighPriest 3dlib literal shape for matrix code** (fn_48536, fn_02031, fn_45850, fn_02018
  exact). `QUATERNION_TO_MATRIX` written literally (xx..wz first, values[9..11] last).
  MakeTransform: `omega = rotangle / 2.0f`, the literal `1.0f`, HP statement order. Append*:
  `matrix temp, TM; TM.MakeXxx(...); temp.Compose(*this, TM); *this = temp;` instead of a
  `Rotate(values, m)` helper reproduces the store order and the late values[8]/values[11] loads.
  Limit: AppendX/Translate stay on sin/cos slot register allocation.
- Effect primitives (HighPriest `PP_` cases) and library code: port the whole body, section 17;
  reference loop shapes: section 8.1.
- **dhxj per-case order in big switches.** Port each case's statement order literally; give each
  case group its own full body instead of a shared tail (fn_24301 exact).
- **Case order in giant switches.** MSVC lays out a jump table's case bodies in source order, not
  by case value (repeated in a test file): a block moved in the binary = a case in a different
  place in the original source. Find them by matching jmp-split segments and taking the longest
  increasing subsequence; `.rdata` string order confirms (fn_22208 realdiff 5355 -> 3449).
- **Call-order comparison finds misplaced statements.** Diff the original's call sequence against
  ours; reorder the source statements to match (fn_12750 0.868 -> 0.906, 34809).

### 6.5 Rules

- **If the call order contradicts our declaration, fix the declaration and every caller.** Never
  swap call arguments to match bytes (one merged "exact" sprintf'd into a 32-byte buffer).
- Statement order of independent stores to distinct globals and of register-resident locals is
  byte-identical (closed; see the 6.1 caveat for fields).

---

## 7. Control flow and exit shape

MSVC merges identical tails late (cross-jumping) and sinks calls into joins; most levers here decide
which source blocks exist so that the compiler's merge produces the original's groups. Where the
merged block ends up is the compiler's choice; fix the groups, not the placement.

### 7.1 Tail merging and cross-jumping

- **One shared block reached from N paths = N identical source blocks.** The compiler merges them;
  `||`, a flag or a selected local don't reproduce it. Signatures at a join: an argument of one
  shared call is a phi (`mov esi,0xf19; push esi; jmp` into a shared `LookupMessage` call); a
  constant stored to a dead parameter slot (`mov byte [ebp+8],0` ... `push [ebp+8]`); a register
  copy `mov eax,esi` before the shared pushes; format pointers selected into ebx/edi per branch.
  Fix: write the full call sequence in EACH branch with literal arguments (HP `CNpc::SetSprJob`:
  `sprintf(spr, "NPC\\%s.spr", name)` per branch; RODEX delete result:
  `Confirm(LookupMessage(SUCCESS), ...)` + `SendNotice` per branch). Proof: fn_45487 (MAKE_GUILD,
  swap-equip merchant checks, USE_PACKAGEITEM, SEND_MAIL, CLOSE_STORE, TOGGLE_PLAYERGAGE),
  fn_22021 (batch 34561), fn_22432 (batch 34570), fn_09435 +0.05 (batch 34556; putting the
  not-owned branch first with early returns also fixed the ebx/esi/edi push set), fn_21579 exact
  (batch 34704: failure block falls into the epilogue, success block jumps to it), fn_07881 exact
  (batch 34919, see 7.3); HighPriest UI shape: separate `if`s where the original re-tests a member,
  and per-branch literal call results instead of an id variable plus one call (fn_10753 +0.083
  merged 34656, fn_12171 +0.042; the `RGB()`/unsigned `strlen` parts of the same fix are in
  section 14.2). For if/else arms with a common tail, give each arm its own copy so the call isn't
  the arm's last statement and isn't sunk. Limit: fn_13173 already merges; its gap is register
  allocation. The reverse (a call hoisted into a local before the pushes un-merges tails) is in
  section 5.4.
- **Cross-jumped call sites via a helper.** Arguments pushed per case, then a jump into one shared
  call: an `// INLINED __forceinline` member helper called from both cases (fn_09435 +0.10, 34603).
- **Sibling statement order enables the shared-tail jump.** A block whose statement order differs
  from its siblings (`offset = -1; parts[0] = ...` vs `parts[0] = ...; offset = -1;`) blocks the
  original's shared-tail jump; match the sibling order (CSession::GetTalkType fn_23478, 34538).
- **`break` vs `return 0` in the last case picks which cross-jumped tail copy survives**
  (fn_13433 UIMerchantShopMakeWnd::SendMsg 0.91 -> 0.9576, 34756; 0.9738 in 34761, together with
  `size() <= i`, constant-first `0 == price` (int64: also lo/hi test order), `std::min/max` for an
  int64 clamp = cmov, and the 5.8 buffer scope). See 7.2 for the big-switch version.
- **Undo hand-made call sharing.** A shared second call with a colour variable lost to plain
  duplicate calls under the alignment scorer (fn_19854 D 2961 -> 2459), even though the instruction
  diff count rose.
- **Two calls in the original where ours has one = separate branches.** `A && (!w || (B && C))`
  -> `if (A) { if (w) { if (B && C) call(); } else { call(); } }` (fn_17222).
- **Branch that pushes one argument then jumps into a shared call = if/else with two calls, not a
  ternary.** `test al,al; je L; push A; jmp M; L: push B; M: push ...; call` comes from
  `if (c) f(..., A, ...); else f(..., B, ...);`; `c ? A : B` gives `cmovne`. fn_23895
  PlaySkillEffect SR_TIGERCANNON 0.9647 -> 0.9667 (batch 34359).
- **A resource name chosen by a condition: write the whole call in both arms.** The most frequent
  fix among recent near misses. `const char* name = c ? A : B; Draw(x, y, Load(name));` becomes
  `if (c) { Draw(x, y, Load(A)); } else { Draw(x, y, Load(B)); }`: fn_09209, fn_04314
  (`893dda2e0`, `8039c6c4c`, both with a plain comparison from section 7.4), fn_21153 exact with
  three arms of which two are equal (`b543d2fa5`, the only change). cl may still merge the
  arms into one call with a `cmov`; the argument order then differs (nested call before the constant
  pushes), which is enough to recognise the form.
- **Duplicate a shared tail call into both arms** when the original loads the callee before the
  if/else (fn_09598 97.6 -> 97.9).
- **Per-branch duplicated store keeps the diamond (blocks the cmov).** The original selects two
  string pointers with a real branch (`cmp; jne; mov edi,A; mov eax,B; jmp`) where ours gets
  `cmove`. Fix: each arm also holds the identical field store (`lastPrim->animSpeed = 4;
  SetSpriteName(..); SetActionName(..)` in both). MSVC hoists the store but keeps the diamond, and
  the calls tail-merge with phi registers. fn_20321 exact (batch 34789).
- **Identical if / else-if bodies stay separate.** `if (a) {X} else if (b) {X}` merged into
  `if (a || b) {X}` changes instruction order (fn_19827 exact, batch 34609). Same family as split
  case groups (7.2).
- **Else-if chains of identical calls -> separate `if (...) { call; break; }`** changes which branch
  is tail-shared.
- **Write identical early returns like their siblings** so MSVC tail-merges them.
- **`vector3d{}` vs `{0.0f,0.0f,0.0f}` only at sites the original merges.** Identical arguments let
  MSVC merge them (CGameActor::SendMsg 18.5 -> 22.5); changing all sites lost (PlaySkillEffect
  63.1 -> 19.0). If the original stores zero to a stack temp and reloads before xorps/movq,
  `{0.0f,...}` already matches.
- **Early return enables call sinking.** One call with phi arguments in the original
  (`cmp / jne / jmp`, then a single `call`) needs a join whose ONLY predecessors are the calls:
  `if (!enabled) { return 0; } if (a) F(x); else if (b) F(y); else F(z); return 0;`. Wrapped as
  `if (enabled) {...}`, the false edge is a fourth predecessor and nothing sinks (fn_45487
  MM_QUAKE, GameMode.cpp:1807).

### 7.2 Switches

- **Tail-merge GROUPS, not placement.** Fix which cases share a tail; where the shared block sits
  is the compiler's. Reverse: give a case its own call block where the original has one (OnProcess
  34.4 -> 34.8).
- **A case should `break` into the shared tail, not repeat it**, when the diff shows a missing/extra
  tail: fn_13563 88.5 -> 96.7, size exact. The compiler usually merges tails on its own.
- **...or the opposite, "tail into arm": the original repeats the function's own tail in an arm.**
  An `else`-switch arm's `break;` (which falls into the tail) becomes an explicit copy of it:
  `++this->state.stateCnt; return this->state.stateCnt < this->state.duration;` or a constant
  `return true;`. Behaviour-preserving. Sweep the arms ONE AT A TIME and score each; only some pay.
  fn_20087 0.9282 -> 0.9404 with one arm (EF_SPINMOVE, batch 36690); fn_20088 0.9374 -> 0.9477 with
  three (EF_TOPRANK, EF_HIT1, EF_FALCONASSAULT; best of 340 single/pair and 240 random subsets).
  Never flip all arms: all 462 top-level `break`s of fn_22208 as `return;` -> 0.382. Other
  `OnProcess*` dispatchers are unswept (section 23).
- **Switch case BODY order follows source order, not case values.** Jump-table relocations
  "refers to +0xA but original references +0xB" with the same bodies swapped = the cases were
  written in a different order. Read the original table (value -> body offset) and order the
  `case` blocks by body address: UIMessengerGroupWnd::SendMsg menu switch fn_07718 0.9449 ->
  0.9470 (batch 34421), table relocs fixed. Giant-switch version: section 6.4 (case order).
- **`break;` vs `return 0;` out of a big switch is NOT the same to MSVC**, even when the switch is
  followed directly by `return 0;`. They give different edges into the shared return block, which
  decide the cross-jump groups, which block hosts the shared return, and spill placement. fn_45487
  (52,956 B, ~430 exits): all exits as `break` restored the original's `LookupMessage`/`SendNotice`
  call counts (49/48, batch 34166); flipping three back to `return 0;` took 0.3323 -> 0.7679 (batch
  34212; one flip alone 0.33 -> 0.69). Method: scan exits one at a time, then pairs, score each;
  only flip exits at main-switch level (not inside a nested loop/switch, no live destructibles:
  section 13.3). Re-run old candidates on every new best. Score-judged neutral choice, not evidence
  of the source.
- **Inner switch cases `break` to the outer return so shared bodies cross-jump.** Signature: a
  `push eax` zero-reuse after an inner switch (fn_22313 +0.03, batch 34627), or an inner case
  jumping into an outer case's call block (fn_09417: ID_BUTTON2 into UM_DEFPUSH
  `RefreshCurrentList()`, the shortcut else-branch into ID_CLOSE `CloseWindow`; ours had two of
  each). Write every inner `case ...: X; return 0;` as `break;` (fn_09417 0.841 -> 0.860, batch
  34602).
- **Cross-jumping identical case bodies = separate case groups.** If the original has
  `sub ecx,1; je true; jmp <other block>` and the target block owns an extra copy of
  `xor al,al; ret`, the original listed several case groups with IDENTICAL bodies (one per job
  line) where we merged them. Split them back (dhxj/HP show the job-line order); job membership
  across identical groups doesn't change bytes. fn_23580 HasJobShieldSprite (dhxj
  `IsProperShield`) 0.8855 -> EXACT (batch 34343). Reordering merged groups (720 permutations), a
  result flag with `break` (materializes the flag), `default:` or if-forms don't do it.
  Second form: **an earlier case body cross-jumps FORWARD into a later one** (two bodies look
  swapped). Merged groups always keep the earlier body and make the later one jump, whatever their
  order, labels, helpers or flags. The original had separate per-line groups for every line in
  the chain (fn_23581 IsJobWeaponTypeAllowed = dhxj `IsProperWeapon`: magician/archer after
  swordman, thief after merchant, hunter after blacksmith, wizard after assassin, rogue after
  crusader; a partial split was worse): 0.9788 -> EXACT (batch 34350). To prove a regrouping keeps
  the logic, emulate the original (unicorn) over all inputs against a constexpr truth table
  compiled from our source.
- **Case-group order sweep.** Case order can follow the original's block/jump-table layout; a cheap
  permutation sweep over case groups found it in fn_22192 (REBELLION before ABYSS_CHASER; exact,
  batch 34743). Within one group, `case` value order doesn't matter; identical case bodies merge
  and can't be unmerged except by the group split above.
- **if/else-if chain on one variable -> `switch`** where the original compare-jumps (+0.2 on 45 KB).
- **`default:` position is inert in simple switches.** Case bodies follow source order, but the
  `default:` body comes last wherever it stands (test file with `default:` first and in the
  middle; 11 earlier compiles agree). Moving it was one of three changes that took fn_45488 to
  98.4; the per-case scopes of the same change are the likelier cause. Don't sweep it.
- **Which block holds the shared `return 0`.** Rules from test files, useful to read the original's
  layout: with `return 0;` exits it is the first block in source order that falls through into a
  return; with only `break` exits it sits after the last breaking case; one falling-through
  `return 0` wins over all breaks. If the code after the switch is the same `return 0` and no
  `default:` returns something else, `break` and `return 0` give the same code. In very large
  functions a later merge pass can move the block (fn_45487).

### 7.3 Branch order and exit shape

- **Put the original's first branch first**: invert the condition (fn_06201 92.1 -> 99.0). Branch
  source order decides block layout (fn_17500). Often compiler-decided (identical hashes in
  fn_10912/fn_21332).
- **Inverted condition with an empty then-block.** Over 2 KB (positional score), a failing inner
  test jumps to a sibling block in ours but to the common tail in the original. `if (!a || !b) { }
  else { body }` gives the original's targets (fn_21659 0.837 -> exact, batch 34613). Find these
  with a jump-target-aware positional compare (normalize jump targets to block indices); plain
  fdiff hides jump targets.
- **Branch on the range first** (`if (x >= 100) {100/101/else} else {...}`) to get the original
  block layout (fn_19924).
- **Error branch as an early exit.** When the success path falls straight into the shared exit
  block and the error block comes later and jumps back, write `if (!ok) { err; break; } A;`
  instead of `if (ok) {A} else {err}` (fn_12756 +0.046).
- **Early return for a negated combined condition.** Signature: the original keeps a parameter in
  its stack slot and reloads it after a call; ours caches it in ebx. `if (ext && strcmp(ext,
  ".ebm") == 0) return data;` before the call instead of `if (!ext || strcmp(...) != 0)
  VerifyFile(...)` (fn_18113 0.8323 -> exact, batch 34429).
- **Per-case early returns as HighPriest writes them.** Split a combined `&&`/else-if rejection
  chain into separate `Reset(); return -1;` blocks (fn_18308 exact, batch 34535).
- **Late return-value set = early-return success path.** `mov bl,1` after the last call's
  `add esp` -> positive condition with its own exit (`if (a == Z_OK && b) { cleanup; return true;
  }`), then the failure path with its own cleanup; the compiler tail-merges them (fn_07881 exact,
  batch 34919).
- **Nested if with one trailing `return` vs early returns: pick by the original's exit layout.**
  The original jumping from every path to one shared epilogue while ours duplicates epilogues ->
  dhxj's nested if/else with a single `return result` (fn_21329 +0.05, batch 34651). **Single
  shared cleanup/exit** (flag + break) instead of returning from inside string-owning scopes
  (fn_06194: one cleanup shared by 7 exits; size fix).
- **Call result through a bool flag.** Signature: in an `a && b && call() == true` chain the
  original keeps a pointer in eax (`mov eax,[..]; test eax,eax; mov ecx,[eax+N]`), ours uses ecx.
  `bool sent = false; if (a && b) sent = call(); if (sent == true) {...}` (fn_45610 0.9709 -> exact,
  batch 34849). Nested ifs, early returns, a ref local, an IIFE and dead locals did not change it.
- **`if` wrapping a loop body vs `continue`**: `continue` added an EH state in fn_13426.
- **Redundant in-loop break threads the loop exit.** Signature: ours merges the npos/end constant
  into a phi after an inlined `find` (`or esi,-1; cmp esi,-1; jne top`) and CSEs a string capacity
  load; the original jumps from not-found straight to the exit and tests found with
  `je exit; jmp top`. `while (pos != npos) { ...; pos = s.find(","); if (pos == npos) break; }`
  gives exactly that; do-while/for(;;) only invert the backedge (`jne top; jmp exit`, 1 B shift,
  worse) (fn_10262 0.9742 -> exact, batch 34852).
- **Search exits into a separate "found" block = `std::find_if` lambda.** Signature: an inlined
  search loop whose hit branch jumps FORWARD to `mov ebx,ecx; jmp <join>` placed after the loop,
  with not-found falling through to `xor ebx,ebx`. A range-for helper that returns early loads the
  candidate straight into the result register. Write
  `auto found = std::find_if(c.begin(), c.end(), [x](T* e) { return e->field == x; });`
  `T* r = found != c.end() ? *found : nullptr;` (fn_14686 0.9587 -> exact, batch 34759). Scan: an
  original `mov r32,r32` that is a jump target followed by a backward `jmp`.
- **Compound conditions**: De Morgan and nested-if forms give the same hash; only clause order
  changes code, and every reorder tried lost.

### 7.4 Selects, ternaries and clamps (branch vs cmov)

- **Ternary argument -> `if` overwriting a pre-initialised local**: `int s = A; if (cond) s = A2;
  Call(s, x);` when the original selects with cmov BEFORE loading other args (fn_22650 96.5 ->
  98.6, fn_22651, fn_11266).
- **Ternary for the `xor; cmovl` shape.** `x = q < 1000 ? 14 : 0` as a ternary gives the
  original's `xor; cmovl`, where an if-form gave a reversed cmov (fn_11266, 34424). Pick the form
  by the cmov direction the original shows.
- **Literal if/else assignment pairs set the cmov direction.** `if (r) {w=280;h=260;} else
  {w=140;h=224;}` where a ternary or default-then-override did not. Use the configured constant,
  not a re-read width field (fn_48535 exact).
- **cmov direction via a late const local.** A late-declared const local in the ternary with the
  addition split off: `const int top = this->m_contentTop; y = slot >= 8 ? top : y; y += 18;`
  (fn_12096 exact, 34604).
- **Ternary initializer that the original wrote as zero + `if`**: section 6.2.
- **`if (a == f(x)) g(checked); else g(0);`** instead of a ternary argument gave `cmp [a],reg;
  cmove` (fn_09662). In the same function, `checked = 1; break;` in each matching branch gave the
  flag a second definition and flipped two equal-use stack slots (use count orders slots).
- **assign(ptr, len) with a cmov length = if/else literal assignments**, not
  `s = c ? "a" : "b"` (fn_12346).
- **Per-branch `x = x == 0 ? K : x;` gives one shared `test eax,eax; cmove eax,ecx` at the join**
  with `mov ecx,K` in each branch; the `if (!x) x = K;` form gives per-branch jne (fn_21262 0.8942 ->
  0.9155). Adding the missing second `Default()` call was safe with it because the size no longer
  equalled the original.
- **Two-constant cmov = explicit two-constant ternary.** The original's cmov between 0x400/0x600
  came from `c ? B : A|B`; `(c ? 0 : A) | B` is CSE'd with an earlier `c ? 0 : A` (fn_02480; the
  rest of that function was the named condition of section 5.2).
- **Flag as if/else vs bool expression.** `bool f = false; if (c) f = true;` gives the original's
  `mov ecx,1; movzx; cmovg` + byte compare (fn_12342). HighPriest's `if (caps & F) x = TRUE; else
  x = FALSE;` on the by-value caps result (no caps local) kept a later `this->device` load below the
  store, where `x = (caps & F) != 0` let it move above (fn_02094 exact, batch 34652).
- **Clamps.** `std::max(0, expr)` -> `int x = expr; if (x < 0) x = 0;` (xor + cmovns; fn_12232;
  computing both values then clamping +0.008). std::min/max reference temporaries show as lea/cmov
  on addresses plus extra temps; the original's `if (x < 1) x = 1; if (x > lim) x = lim;` matched
  (fn_12342 +0.04, batch 34819). `std::min(a,(unsigned)b)` gives `cmovb`, a ternary gives a branch;
  match the original.
- **Clamp with a real branch instead of `cmov`:** put the decrement into the condition and leave the
  second test empty: `else if (frame > 50 && --alpha < 0) { alpha = 0; } else if (frame > 50) { }
  else if (frame < 12) { ++alpha; }`. `alpha -= 1;` followed by an `if` or a ternary always gives a
  `cmov` (test file). fn_46022 exact (`f0de69c1d`, finished in `4b276821b`), which older versions
  of this guide called unreachable.
- **`minss`/`maxss` in ours, compare and branch in the original:** the clamp assigned through a
  `float&`. Assign the member through a reference to the struct: `auto& vertex = p->vertices[3]; if
  (b < 0.0f) vertex.v = 0.0f; else if (b > 1.0f) vertex.v = 1.0f; else vertex.v = b;` (fn_07476
  exact, `062146e47`, the only change; repeated in a test file).
- **Write the plain comparison.** cl keeps the spelling: `x >= 1` gives `cmp x,1; jl`, `x > 0`
  gives a test against 0; `i - *s >= 0` gives `sub; js`, `i >= *s` gives `cmp; jl`; a down-counting
  loop with `i != 0` gives `sub esi,1; jne`, with `i >= 1` gives `dec; cmp esi,1; jge` (all in a
  test file). fn_04314, fn_09209, fn_12087 (`robe <= 0`), fn_19868 (loop) exact, each together
  with other changes.
- **Running-angle steps.** `cmovl eax,edx; lea edx,[eax+ecx]` is the HighPriest form on one
  variable: `int angle = a1; angle += 90; if (angle >= 360) angle -= 360; const int a2 = angle;
  ...`, with all angles computed before any table use; per-corner `a + (a < 270 ? 90 : -270)`
  ternaries don't match (fn_19989 exact, batch 34703; fn_19977 exact, batch 34428). Not
  universal: fn_19981 and fn_19982 dropped; try it per function. Candidates: fn_19877, fn_19907.
- **Byte flag at [ebp-1] compared with 1** = a per-branch bool flag assignment, HighPriest style
  (fn_20356, batch 34462). A separate if/else per branch keeps the size, where a ternary or a
  factor local bloated it by 46 B.
- **Hoist a store both branches make into its own if after the block**: `if (kind == 0) f = 100;
  else f = 130;` (fn_20175 95.3 -> EXACT).
- **Several branches store the same member: compute a local, store once**, writing each range test
  in full (`job >= A && job <= B`) instead of a precomputed bool (fn_24221 81.4 -> EXACT).
- **Constants pre-multiplied in if/else chains** (`sector = 0/5/10/15/20`) instead of an invented
  `Category()*5` helper (fn_02404).
- **`if (on == true)`** where the original does `cmp BYTE PTR [...],1`.
- **Hoisted load then `push reg` vs `push 0`**: write one `list.empty()` arm as
  `static_cast<int>(list.size()) == 0` (same cmp, different IR; fn_01854).

### 7.5 Inlined helpers and idioms

- **sete/test/jne = inlined bool helper written `if (cond) { return true; } return false;`.**
  `if (strncmp(...) == 0)` and a `return strncmp(...) == 0;` helper or lambda both give a plain
  `je`; the original's `sete al; test al,al; jne` in a match loop came from the small inlined
  helper in if/return form (fn_18061 0.9223 -> 0.9555, with `std::transform` for the lowercase copy,
  section 8.1, moving the size off the equal-size trap).
- **Reshape a small INLINED helper to fix a big caller**: rewrite the helper in its exact sibling's
  shape (success first) (fn_06581 49.4 -> 61.4).
- **Inlined callee + caller are one body: change both halves together**: section 2.5.
- **Packet header `{id, len}` built in one go**: the original builds the 4-byte header in a stack
  temp and copies one dword. `const std::uint16_t header[2] = {ID, static_cast<std::uint16_t>(
  length)}; std::memcpy(packet, header, sizeof(header));` (or the inlined `memcpy_s`); two 16-bit
  stores don't give it (fn_45487 BATTLEFIELD, BROADCAST, CLAN, both barter purchases). Variable-
  length packets re-read the length from the packet for `Send` (`movsx [pkt+2]`); size packed
  packet structs to the original's frame slots instead of raw byte arrays.
- `mov byte [eax],0; lea eax,[eax+1]; sub ecx,1; jne` is `SecureZeroMemory`.
- **Real logic fixes** (`continue` -> `break` fn_06194 41.6 -> 45.0; missing `break`; wrong job IDs;
  wrong constants; shared effect object + precomputed expiration in fn_21953) are always
  submittable (section 18).

---

## 8. Loops, induction variables, element addressing

### 8.1 Loop shape

- **While loop with the iterator declared outside.** `auto it = m.begin(); while (it != m.end())
  {...; ++it;}` when the diff shows a different loop shape or iterator slot (fn_10560 78.9 ->
  EXACT). Not as a blanket rewrite (fn_07950 60.1 -> 41.8), not in loops with `continue`.
- **`++it`, not `it++`** on container iterators (post-increment calls out-of-line
  `operator++(int)` plus spills).
- **Per-branch increments in a while loop.** A while loop with if/else where each branch
  increments the iterator and the index itself, with the break check after; literal if/else
  `sprintf` calls instead of a ternary (which gives `cmov`) (fn_13077 exact, batch 34600; HighPriest
  shape).
- **Counted for-loop vs remaining-counter do/while.** `for (i = cur; i < n; ++i)` gives a
  different esi/edi assignment than a do/while over a remaining count; pick the one whose
  register roles match (fn_22192).
- **Port reference loops literally, even degenerate ones.** dhxj CEffectPrim code that indexes
  `m_GI[0]` is written as `for (ec = 0; ec < 1; ec++)` over `slots[ec]`; porting that
  single-iteration loop verbatim matched (fn_19818 exact (local result, not merged); fn_19901
  +0.004, batch 34601; whole-body porting of effect primitives: section 17). Likewise use
  HighPriest's iterator loop and read min/max locals *after* the clamp stores
  (`center = (low + high) / 2`) (fn_17704 exact), and the PolishText3/4 loop from dhxj
  `Window/UISys.cpp` (fn_16992 exact).
- **`std::transform` in-place loop.** A store to `[base+delta]` (delta = destination begin minus
  source begin) with movzx means `std::transform(b, e, b, [](unsigned char c){ return
  (char)std::tolower(c); })` (fn_18061, exact with it, `520f8caa3`).
- **Pre-offset the origin outside nested loops.** `cellX -= 9; tileX = cellX + column` instead of
  adding the offset inside; compute u0/v0/u1/v1 in the inner loop with the uv math in two passes
  (rotate all 8, then normalize all 8) (fn_24291 exact; HighPriest shape).
- **Explicit per-element statements instead of a short loop** where the reference writes them out
  (HighPriest `tlvert[0..3]` fields): fixes a pointer-reload schedule slot (fn_20098 exact,
  batch 34926). The reverse also happens: **loop over an array to zero it** when the original
  shows a counted loop, `for (auto& c : corners) c = vector3d{0,0,0};` (fn_19866 64.1 -> 66.9,
  one-off).

### 8.2 Induction variables and counters

- **Up-counting index loop through a local base pointer.** `T** children =
  this->spatial.children; for (int i = 0; i < 4; ++i) ... children[i]` (fn_17660 82.4 -> 86.0).
  No per-element local.
- **Sub-struct reference picks the base of the strength-reduced pointer.** `const vector3d& pre =
  slot.vecBPre;` then index through `pre` (fn_19918 exact; fn_19888 improved; batches
  34422/34426/34427/34434).
- **IV fusion.** MSVC fuses `base + offset` into one pointer IV when `offset += step` is in the
  for-increment. Advance the offset in the body, or write `base + x*step` in each branch with no
  shared `pixel` local (fn_02111 exact).
- **Pointer IV in the for-increment fixes the latch spill-store order.** When the original stores
  the index-scaled IV before the pointer IV at the latch: `Slot* slot = slots; for (int i = 0;
  i < 4; ++i, ++slot)` (the order `++i, ++slot` matters) (fn_19963/fn_19964 exact, batch 34921).
  If the inlined helper then hoists loads, read through a local pointer (`const float* angles =
  slot.height;`).
- **Index-based loops** (`index = 3*(w*y + x)`, `i*8+17`) instead of running pointers; let the
  compiler strength-reduce.
- **`int` counter when the original recomputes per iteration.** The original recomputes `step*5`
  from the counter each iteration (`movzx` + `lea`) where ours strength-reduces it: make the
  counter `int` (fn_21025 0.92 -> 0.98, batch 34725). For counter signedness/width see section 10.
- **Read a value into a local before an `i % 5 < 4` branch** (fn_19915).

### 8.3 Element addressing

- **Literal index arithmetic from the reference for table lookups.** `sinLimit = 90 + (i -
  middle) * m2` with `middle = (21 - 1) / 2; m2 = 90 / middle` as function-scope ints, instead of a
  folded `sample * 9`; it changes how `g_sinTable` is addressed (SIB displacement) (fn_19772,
  fn_19775 exact). Untried candidates: fn_46268, fn_45950, fn_46227, fn_19244, fn_46123, fn_19769.
- **`v[i]` against `*(v.begin() + i)`.** Both directions occur when an element address is cached in
  ours and rebuilt in the original, or the base and index are swapped: fn_12346 needed the iterator
  form, fn_10108 `operator[]` (`43d97308b`, `0f9f1d010`). Try both, and index the member at every
  use instead of holding a reference to the slot (fn_12171, `160956a9f`).
- **Index the member directly, no local pointer alias.** Drop `const float* m = t.values` and
  write `t.values[i]`, including inside inlined helpers (`transform.values[k]`) (fn_08008 0.896 ->
  0.976, with the whole-vector subtraction of section 9.2).
- **SIB base/index swap via element-access form.** One `[ecx+eax+0x18]` vs `[eax+ecx+0x18]` in an
  inlined `string::swap`: `(lines.begin() + index + 1)->swap(remaining)` instead of
  `lines[index+1].swap(...)` (fn_10901 99.89 -> EXACT). Change only that one statement; the
  neighbouring access that already matched keeps `operator[]`. SIB order is otherwise register
  allocation (`a[i]`, `i[a]`, `*(a+i)` all identical): use this only for the operator[] vs
  iterator distinction.
- **Offset kept live, address rebuilt late = two different index spellings.** Signature in the
  original: `imul off, idx, size` once, then `lea ecx, [off+base]` for the first call (e.g. a
  `DisplayName` this-pointer), and `add off, base` just before the later uses. Ours forms the full
  pointer once, early, and keeps it live, often with `this` in the other callee-saved register.
  Fix: write the first access through a raw pointer (`items[slot]`, with `ITEM_INFO* const items
  = this->costumeItems.data();`) and bind the later reference through the container (`ITEM_INFO&
  item = this->costumeItems[slot];`) after the first call. The multiply CSEs and the add doesn't.
  fn_23899 UnequipCostumeItem 0.9228 -> EXACT (batch 34337); fn_23598 UnequipItem 0.9317 -> 0.9596
  (batch 34339). When BOTH pointers stay live, map each use to the register or stack slot the
  original reads it from and give each spelling its own name (`const ITEM_INFO& removed =
  items[slot];` for reads, `ITEM_INFO& item = this->equippedItems[slot];` for the clear/reset).
  Ref vs pointer, where a single spelling is declared, structured bindings, `std::tie`, if-init
  and dead locals at 132 positions are all byte-identical.

### 8.4 Vectorization and vector-typed locals

- **Zero-initialised vector types.** `ZeroVector3d v;` vs `vector3d v{}` anchor strength-reduced
  pointers differently; arrays of a ctor type block vectorization (check with `/Qvec-report:2`).
  Try both (fn_19890 exact; only 2 wins in a sweep).
- **Vectorize a ctor-typed array through a `vector3d*` view.** Signature: the original keeps the
  `ZeroVector3d` ctor zero loop yet loop-vectorizes the four quad vertices (`unpcklps`-built
  `{d,d,-d,-d}`, `mulps`/`subps`, then a second `addps` with `cos * {12,12,12,12}`). Loops
  indexing the `ZeroVector3d vec[4]` array directly fail with C5002 reason 1200; `vector3d* v =
  vec;` and looping over `v[i]` vectorizes. Two loops (rotate, then `v[i].x += cos*12`) reproduce
  the extract/repack between `subps` and `addps` (fn_19995 0.5655 -> 0.6744, batch 34720). A sweep
  of all units found no other packed-SSE mismatch.

---

## 9. Commutative operand order and register choice (temp numbering)

MSVC picks operand order and two-address destination from its internal temp numbering over the
WHOLE function, and the numbering is shared per TU: rewriting fn_21194 flipped operand order in
fn_21185 of the same unit. Always compare the whole unit before and after.

### 9.1 Source order that the original visibly follows

- **`&&` operand order.** Follow the original's compare order: swapping the operands fixed the
  compare order and, as a side effect, a later commutative `mulss` operand order (fn_22651,
  batch 34440).
- **Inlined container swap spelling.** `std::swap(a, b)` vs `a.swap(b)` vs `b.swap(a)` sets the
  inlined swap's operand order. fn_15171 (batch 34472): the original's inlined `std::list::swap`
  did `cmp &data, &lines` and exchanged in that order; `lines.swap(listBox->data)` and
  `listBox->data.swap(lines)` both missed (the second also moved register allocation),
  `std::swap(listBox->data, lines)` is exact. Try all three spellings when an inlined swap differs.
- **Declaration/load order** of locals computed before an inlined helper (fn_10110).

### 9.2 Levers that renumber temps

- A 1-element local aggregate read of a constant pointer (IntToString, fn_17181).
- Loop invariants kept in a **local array/struct** (`const DWORD masks[3] = {r,g,b};`) instead of
  scalars (fn_02109, fn_02110).
- `const float*` params typed as **struct references** (`const vector3d&`, `const ray3d&`) with
  `.x/.y/.z` access (fn_02020).
- Loop variable type `int` vs `DWORD` (fn_02111).
- **Per-component copy instead of struct assignment** (fn_19781 exact; batches
  34422/34426/34427/34434).
- **Whole-vector subtraction gives the x,z,y subtract order.** `v = eye; v -= source;` instead of
  per-component subtracts (fn_08008 0.896 -> 0.976, with the direct `t.values[i]` indexing of
  section 8.3).
- Return type: first load in ecx in the original vs eax in ours, nothing returned -> the function
  returns `void` (fn_02122).
- Restore the **full upstream text** of vendor/library code, including its control-flow shape
  (fn_04411 DecodeBase64; section 17).
- **Seesaw** (two inlined copies flip opposite ways): combine one phase-flipping change
  (`x = cond ? TRUE : FALSE`) with one per-copy change (`const char* file = "..."; path = file;`)
  (fn_01949).
- **Count the initialised locals.** Swapped commutative operands (`[eax+ebx]` against `[ebx+eax]`,
  `lea [a+b]` against `lea [b+a]`) and some scheduling follow the NUMBER of initialised named locals
  in the function, those of inlined functions included.
  - Diagnosis: insert n lines `int zzN = N;` at the function start, n = 0..40, and compare. They
    produce no code themselves. Uninitialised unused ones have no effect.
  - If some n removes the difference and n is small, give n values the code already computes a
    readable name and remove the dummies. If all fixing counts are large, the original had FEWER
    locals: inline redundant ones (fn_08219). If no n helps, the form differs: look elsewhere.
  - Proof: fn_48972 0.9991 -> exact (`11492dda8`) with `textLength`, `mark` and `candidateEnd`, plus
    a pointer to the terminator for the last store. Scan repeated on the version before: n = 3..6
    removes the swap, 7..20 adds others, 24..38 has as many as n = 0.
  - Limits: there is no fixed period (a repeat after 32 was expected and did not come on
    fn_48972; fn_45459 returns to its first state at every multiple of 8). Where the dummies stand
    matters little at small n, but is not neutral at large n. Of about 20 near misses only
    fn_48972 was solved; many do not react at all (fn_17201, fn_21196, fn_23847, fn_07056,
    fn_07039, fn_46193, fn_06930, fn_18903). Scan once, then drop it.
  - **The dummies are a measuring tool. Filler locals, unused values and dead stores are never
    submitted** (section 21), also when they give the exact bytes: fn_19980 has such a form with an
    overwritten `vec1.z = 0.0f` and is therefore still open.

### 9.3 Many identical inlined lambdas (obfuscated-name switches)

Each copy's base/index order follows whole-function counters, not the copy's own source.
Changing any one case shifts the same set of positions wherever the change is. Sweep the
code-identical macro family UNIFORMLY first: `OBFUSCATE_ARRAY(text, key, char).Text()` (Text()
outside the lambda) took fn_23814 GetPetTalkName from 53 to 31 swaps (0.9982 -> 0.9989, batch
34331). Measured as no help: `break` after return, single exit, identifier names, preceding unit
globals, compile shapes 0-5, compiler 30153, lambda-free `thread_local` per case (worse). Moving
`default:` to the top keeps the layout (31 -> 28), and most adjacent case swaps also keep it but
only nudge the counter. Solved since: the function is exact with **one** macro of another family,
`OBFUSCATE_KEY(text, key).Text()`, in every case (`bd5f2896d`). A mix of macro variants that raises
the score is a sign of the wrong family: look for the one macro that fits all cases.

### 9.4 Which value gets which callee-saved register

Rules from test files (one loop, two values; repeated for this guide):
- The value with more references wins, references inside a loop count more, and one extra use, also
  after the loop, breaks a tie.
- On a tie the value defined first wins. Declaration order, the order of the uses and extra calls
  between definition and loop change nothing.
- A parameter loses a tie against a local (it has its own home on the stack).

So exact size with swapped registers means a different number of uses somewhere, often in a helper
that is inlined after the loop; it does not mean another declaration order.

### 9.5 Leave alone

Everything else in this class (lone SIB swaps, esi/edi swaps, `[eax+edi]` vs `[edi+eax]`) is
register allocation: test the local count once (9.2), then go on. Exception: a function-wide
register change with `mov eax,[eax+N]; call eax` virtual calls and no `push ebx` has a source trigger (section 5.7).

---

## 10. Types, widths, signedness

### 10.1 Scalar width and signedness

- **Fix the type, not the shape.** `shl 7`/`setne`/`movzx` -> `bool`; `cmp/jz` instead of signed
  compare -> unsigned; `sar` vs `shr` -> signed vs unsigned. A 16-bit field read into an
  `int16_t` local fixed a cascading 1-byte shift (0.69 -> 0.95).
- **Store width.** Drop `const int x = word;` and write `item.field = static_cast<short>(word);`
  at the store; `movzx`+`movsx` means a `short` local (fn_21585 88.6 -> EXACT). Rare.
- **Counter width and signedness.** `std::size_t` -> 64-bit signed counter changed the
  `xorps`/`movlpd` zero-init, the add/adc chain and a signed three-way test. For a counter the
  original re-multiplies every iteration, see section 8.2 (`int` counter).
- **Signedness of a lookup key.** A mismatch with the map's key type makes `find()` convert into a
  temporary, the slot the original writes. Type the local (`int variable;` against an `unsigned
  int` map), not the map key (fn_06197 64.8 -> 94.4; fn_23333 75.6 -> 82.4 with an `unsigned
  short` loop index plus an `int` helper param). Wins come from loop counters and inlined-helper
  parameter widths.
- **Signed parameters on inlined callees.** A spilled temp lands in a different parameter home
  slot at equal size: the inlined callee's parameters were signed `int`, not unsigned (HighPriest
  `GetAnimation(int,int)`). The bounds check still compiles to one unsigned compare (fn_08004
  exact, batch 34539). Changing the signature may need a DB decorated-name fix (fn_45854 `II` ->
  `HH`; see section 16).
- **32-bit argument computation = `int` callee parameters.** The original computes the arguments
  in 32-bit registers where ours narrows them to bytes: check the HighPriest/dhxj signature and
  widen the parameters (fn_21153; header change, needs maintainer: header patch).
- **Zero-extended value kept wide, used narrow.** `const int x = static_cast<std::uint16_t>(...)`
  instead of a `uint16` local when the original keeps the zero-extended value in a register and
  compares/stores it in 16 bits (fn_45487 MEMBERPOS/POSITIONINFO, USE_SKILL).
- **Unsigned 64-bit multiply.** `mul` with cross-multiplies and no `imul` means the operand was
  unsigned: `static_cast<std::uint64_t>(x) * 10000000` (fn_22309).
- **Caller-side 32-bit math vs an inlined int64 helper.** A two-operand `imul r32, m32` in the
  original means the caller computed the int expression itself instead of calling the int64
  helper.
- **Adjacent args loaded low-then-high = one wider field split at the call.** Keep the int64
  (`GetWeapon()`) whole in the stored record and split it at the call site (fn_21355 exact, batch
  34711).

### 10.2 bool / BOOL

- **BOOL vs bool return.** Signature: the result lives in a callee-saved register (`xor esi,esi`
  ... `mov esi,1` ... `mov eax,esi`) where ours keeps a byte slot (`mov byte [ebp-N],1` / `mov
  al,[ebp-N]`). The original returned `BOOL` (int); dhxj declares `BOOL
  CSession::InitFogParameterTable()`. Return `BOOL` in header and definition and correct the DB
  decorated name (`_N` -> `H`, `td_correct_symbol`) before submitting. With the dhxj body shape
  (early return, switch on `*buf`, `assign(base, buf)`, `erase()`): fn_23492 0.9232 -> exact.
- **`bool` param from `movzx`+`add` without `setne`.** `movzx eax, byte [ebp+8]; add eax, BASE`
  for a message id, with the param reloaded after an earlier store = `if (flag) f(BASE+1) else
  f(BASE)` on a `bool` param; MSVC folds the if/else to `flag+BASE` only for `bool`
  (fn_22103-22106; needs maintainer: header patch and symbol-DB correction, the param type
  changes the decorated name).
- **Bool-cached flag.** `(flags & 0x40000)` folds into `test [mem],imm`; the original's `and
  eax,0x40000` likely comes from a bitfield/typed member (header change).

### 10.3 Struct, union and class types

- **Struct refs vs float pointers** (section 9.2).
- **Named fields vs arrays.** 16 bytes copied as four dword `mov`s = named `card0..card3` fields;
  an array becomes `movups`. `/GS` placement: subscripting an array member of a local struct pulls
  it next to the cookie; named scalar fields restore the order (12 UIEditCtrl exacts).
- **Copy the reference's raw-data struct types.** Use dhxj's types for raw data blocks, copied as a
  whole (`GroundLightmapInfo{intensity[8][8]; specular[8][8][3]}`, `GroundLightmapIndex{4 x
  uint32}`), and write the loop as `info->intensity[i%8][i/8]` (fn_07910 exact, batch 34448).
- **Anonymous unions used as field aliases: remove them.** A defaulted copy at ~80-85 with every
  field copied twice = invented union; replace with the one real field (fn_05419, fn_21567,
  fn_04369 -> exact). Keep the field's real type.
- **Container types from call targets.** Xref the original target and find a known-typed caller
  to recover the real type (`map<int, unsigned long>`).
- **Frame off by 4 or 8 is a type lead.** `BITMAPINFO` vs `BITMAPINFOHEADER`, an 8-byte by-value
  param creating an int64 temp hole.

### 10.4 Parameter and return passing

- **By-value struct return.** The original loads the hidden result pointer into `eax` only at the
  end, and its blend is vectorized where a result reference would block that: return the struct
  by value (fn_46340 0.8494 -> 0.9429, batch 34620; DB decorated name updated, see section 16).
- **By-value vector params in small math helpers.** `static void MatrixMult(vector3d& r, vector3d
  v, const matrix& m)` with a by-value vector and the y-term first (MagnumBreak.cpp shape) fixes
  the matrix element load order (fn_07476, fn_18969).
- **By-value class params load late under /EHa** (non-aggregate `string_view`, `pair`); a plain
  aggregate `{ptr; size}` loads early.
- **Wrong callee overloads / forwarding.** Assign via `assign(ptr,len)` where the original does,
  not `operator=(const string&)` (fn_21434).

### 10.5 Banned

- Narrowing a type the programmer would declare `int` only to shift registers (fn_13810
  rejected).

---

## 11. Zero-init and store forms

### 11.1 Zeroing

- **Value-init shape reveals the default ctor kind.** Member-wise zero stores = user-provided
  ctor; merged `movq`/`movups` zeroing = aggregate; `memset(sizeof)` before the ctor in
  `map::operator[]` = in-class `= default`. When switching to `= default`, drop `member{}` inits
  elsewhere (CTipBoxMgr memset) (fn_07263/08261/09120/12548 exact (local result, not merged)).
- **Member-by-member zeroing.** `m = {}` -> `m.x = 0; m.y = 0;` when the original uses `xor
  eax,eax` + dword stores (fn_17086 95.9 -> EXACT; fn_14556 88.2 -> 97.1).
- **Dead-store zero-init.** The reverse case: the original zeroes part of a local struct with one
  `movlpd`/`movq`. Write `T m = {};` then assign the other fields (the overwritten zero stores are
  dropped) instead of per-field `= 0` (fn_21334 +0.03, batch 34741).
- **`= {}` then explicit first and later fields.** Packed record zeroed as word@0 + two qwords,
  with a later dword zero dropped: `= {}` followed by the field assignments; `{0}` and memset
  forms differ (fn_24201 exact, batch 34822).
- **Zero only element [0].** Make the member a small struct with an NSDMI on its first field only
  (`struct { float r = 0.0f; float g; float b; }`) (fn_20362 96.2 -> EXACT; every array form
  failed).
- **NSDMI zero-initialisers emit `movq`** (HEADER_INIT): header change, check includers.
- **`char buf[N] = "";` then `memcpy` then `buf[N-1] = 0`** reproduces a zero-fill that `= {}`
  elides.
- **`strcpy(text, "")`** to clear a buffer instead of a zero assign (99.7 -> 100).
- **Small packet structs:** `= {}`, `{}`, `T()`, memset, per-field and NSDMI all compile
  identically; don't sweep.

### 11.2 Store forms

- **Merged byte stores.** The original stores an immediate dword/word where ours stores a zero
  register: it wrote the individual byte members, which MSVC merges into one immediate store. Use
  the reference's store order (HighPriest `OnInit`) (fn_21086 exact).
- **Field-wise comma initialization.** `a.shift = 0, a.expansion = 8;` instead of `a = {0, 8};`
  changes scheduling and register allocation after it (HighPriest 3dlib `CreateBuffers`; fn_01894
  exact (local result, not merged)).
- **Literal `memcpy` byte count from the reference.** For an inlined small `memcpy` where the
  original loads both xmm chunks before storing, use the reference's odd count (dhxj
  `memcpy(.., 31)`, not `7*4`) (fn_21069 exact, batch 34729).
- **Compound form.** `r.left -= x;` instead of `r.left = -x;` (fn_01785).

---

## 12. Stack frame levers

### 12.1 Slot order and scope

- **Declaration order does NOT change the layout.** Arrays and address-taken structs sit next to the
  cookie (smaller nearer), then 4-byte scalars, then 8-byte; within a group the local with the most
  references gets the highest address. References are counted, not weighted by loops: three uses in
  straight code beat two uses inside a loop (test file; older versions said loop-weighted). Slot
  mismatches signal a different shape, type or size. Treat the order as a hint: for class-type
  locals it is not monotonic in fn_19991 and fn_12344.
- **Two locals share a slot only if their enclosing blocks don't overlap.** Live ranges don't count:
  a local declared after a loop still gets its own slot next to the loop's temporaries, and `{ }`
  around it lets them share (test file). A frame that is too large by one aggregate often lacks such
  a block. The `$N` suffixes in a listing are assigned after layout and explain nothing.
- **Narrow a local's scope to the case that uses it** when the diff shows mismatched offsets
  (fn_12947 98.8 -> EXACT). On frames that already match it lost every time; never move a local with
  a destructor into a narrower block unless the original has an EH state there.
- **Scope blocks change slot sharing**: `red, green, blue` plus the draw call in its own `{ }`.
- **Function-scope declarations** (old style, at the top) fixed slots where block-scoped ones didn't
  (fn_01839).
- **Scope a checked class-type value to its `if`**: `if (std::optional<T> v = Find(id))`
  (fn_06536 97.5 -> EXACT). For ints/pointers it does nothing; for class types it adds an EH state,
  so only when the original shows one inside the `if`.
- **`this` and a local swap spill slots / a block reloads `this` from its spill** = the block was
  an immediately-invoked `[&]` lambda (fn_21253, fn_46326 exact): see section 2.5 (IIFE).

### 12.2 /GS and frame shape

- **/GS frame order follows the local's TYPE**: an array of a class type with a base class and user
  ctor counts as a buffer next to the cookie; a standalone POD struct moves it (fn_45842
  75.8 -> 86.0 -> EXACT after re-trying earlier idioms). Re-try failed idioms after a frame fix.
- **`$GSCopy` slots** (/GS copies of parameters) cost slots no source local controls, but the way the
  parameter is used does: section 5.10. Check the listing for them before removing a local to shrink
  the frame.
- **`__declspec(safebuffers)` is legit** wherever the original has no `__security_check_cookie`
  (removing it: fn_23600 100 -> 93.8).
- **Aligned frame (`and esp,-16`) comes from an XMM spill**: replace a `vector3d` temp with separate
  scalars and brace-built args (`vector3d{a.x + offX, a.y + 0.0f, a.z + offZ}`)
  (fn_19984 64.6 -> 83.8). Only when the prologue differs.
- **One odd line out in a uniform table**: an `OBFUSCATE_TEXT(...)` among
  `OBFUSCATE_ARRAY(...).Text()` neighbours added 16 B of frame (fn_24178 93.1 -> 95.1).
- **A `volatile` local disables temp-slot sharing** (156 -> 304 B): treat any porter-added volatile
  as suspect and remove it (+0.9).
- **Crossed disp8/disp32 slot** pays only if the rest of the frame doesn't move.

### 12.3 Measuring the frame share

- **Frame-only ranking.** Mask every ebp displacement in our listing, re-align against the original:
  D_raw - D_masked is the frame-only share of the distance. Over 79 improvables only 8 had a frame
  share >= 10 B with small masked D; besides fn_21253 (12.1), all were the "original never uses ebx /
  spills one more value" register-allocation class (fn_05278, fn_05455, fn_21975, fn_46326,
  fn_19598): see section 5.7 for its triggers and fixes.
- The frame-size first-divergence class is otherwise closed: deltas are spills and temp slots with
  no source-visible local.

---

## 13. Exception handling levers

### 13.1 FuncInfo flags and noexcept

- **`noexcept` where the original FuncInfo has the nothrow bit.** Signature: identical code and
  identical unwind map, but `reloc +0x6 __ehhandler$...: different EH code or metadata` at equal
  size = FuncInfo EH flags (+0x20). Flags 4 (bit 2) = the function was declared noexcept; implicit
  noexcept does not set it. Add explicit `noexcept` to the ctor/function whose body can't throw (or a
  defaulted base move ctor so the derived one becomes noexcept). Proof: fn_07988 ModelFace -> EXACT,
  fn_12509 95.3 -> EXACT; a missing defaulted move ctor: fn_05415 + fn_05418 exact (RenewQuestInfo);
  fn_18431/fn_07769/fn_14397 exact (local result, not merged). EH states around `new T[]` with no
  state in the original also point to a noexcept ctor/dtor. To check, compare the unwind maps and
  FuncInfo flags of the original against the object file.
- **Oracle**: the original CALLER's frame size proves the class is noexcept (C3dModelResV1::Load
  `sub esp,0x188` matched only with noexcept).
- **Pair cost**: noexcept re-lays out EH in every constructing function (4 functions in
  ModelResource.cpp lost while becoming structurally right). Submit all affected units together
  (section 19.1).
- **Per-unit exception model from FuncInfo flags**: EHFlags = 1 (FI_EHS) means `/EHs` (compile
  shape 15). ConcurrencyResourceManager fn_25441 82.8 -> 97.8, fn_25504 -> EXACT. Under /EHs use
  `__declspec(nothrow)` not `noexcept`. `data/compile.json` changes need a direct maintainer commit.

### 13.2 Destructors

- **User-declared destructor where ours is implicit**: an empty `~Derived() override {}` when the
  original's inlined dtor stores the derived vptr then the base vptr (fn_05604 76.8 -> 81.2;
  `CEquipmentAttachable` user-declared inline virtual dtor, batches 33678-33681).
- **Out-of-line `X::~X() = default;` is user-provided** (vptr store at entry): if the original has
  none, declare it in-class `~X() override = default;`. In-header `~X() override {}` restores
  inlined base/member dtor chains.
- **A funclet calling a class dtor where our header has loose fields** = missing member type.
- **Wrong EH target from an `extern` template dtor.** "different EH target ??1?$vector@H..." (an
  unwind funclet `jmp` to a member dtor) with identical instructions: the prelude's `extern
  template std::vector<int>::~vector();` keeps the dtor from being instantiated in the TU, so
  inlined dtors call the `~vector` thunk where the original calls `_Tidy<int>` directly and the
  funclet target doesn't resolve to the original's symbol. td accepts the reverse but not this.
  Remove the line per unit, checking the whole unit (3 units regress). fn_03819/fn_06548 exact
  (34582/34583); CReputeMgr::LoadReputeGroupData fn_04294 0.9962 -> EXACT (batch 34420, the other
  30 functions of the unit unchanged). Check the prelude for extern-template dtors first when the
  diff is only an EH target; if the prelude is clean, check the DB name of the funclet target
  (section 16.1, stand-in names).

### 13.3 State numbering signatures

- **Extra unwind states = early exits.** Each `break`/`return` that destroys a live local adds a
  state number (extra EH states with no state stores = one early exit per state); `break;` inside
  `case X: {...}` while destructibles are alive adds a NULL unwind entry. Move the `break` after the
  brace; same for early returns.
- **State-number gap = dead `if (0)` block with `new`.** Signature: identical code, but after some
  point our unwind state numbers sit a constant offset below the original's (the original skips
  numbers). The HighPriest version had `if (0) { AddChild(new UIRadioBtn); ... }`: dead `new`
  expressions still consume EH states and emit no code (fn_12191, merged 34418). Scan the unwind
  maps for numbering gaps; gaps that only touch funclets are harmless.
- **One fewer EH state at the last member of a temporary's ctor = the type was an aggregate.** A
  user ctor adds a state after the last member, where the original goes straight to the
  complete-object state; C++20 brace-init of an aggregate (`push_back({...})`) does not. If the
  original uses the implicit move ctor, there is also no user dtor/operator=. Side effects: `T x{}`
  zero-fills (use `T x;`), init-list `m_x()` value-inits (drop it). fn_02326/fn_02368 exact,
  RenderAdapter (needs maintainer: patch removing 4 annotated implicit members).
- **Two unwind states for one string object, both with parent 0** = the original inlined a callee
  taking `std::string` by value (seen in fn_13870).
- **Function-scope EH flag bit = string returned by value.** `or edi,1` / `and edi,~1` with the
  flag slot zeroed at entry: write `MapName() == "..."`, not `std::string(mapName) == ...`
  (fn_19880).
- **Container value with value-init zeroing + one extra dtor/EH level** = a struct with a container
  member (the derived class only zeroes). fn_05229/05230/05196/05199 identical (needs maintainer:
  10 DB renames).
- Matching the unwind-state COUNT alone doesn't raise the score.

### 13.4 Not steerable

- **A hand-inlined project helper** means the original called it: call the helper.
- **Funclet-body compares** (fn_05738, fn_22599, fn_21286, fn_06201, fn_08774): the checker follows
  funclet jmps and compares the dtor body unless the dtor symbol is known at the original's
  address. These are STL inline decisions, not steerable from the unit's source. Walk the funclet
  jmps by hand to confirm (and rule out a wrong DB name at the target first, section 16.1).

---

## 14. Float and constant levers

### 14.1 Literal vs named constant

- **.rdata "globals" are literals** (`__real@` folds: 0.1 @0x010df4ec 186 refs,
  g_projectionDepthOffset, g_effectIconRadius, ...): write a plain literal; td matches by content.
  A real global lives in writable `.data` or is written somewhere. `g_emptyText` (0x010d4ee8) is
  MSVC's folded `""`: write `""`, don't define it.
- **Per-function literal sweep.** Replace one .rdata float global with its literal inside ONE
  function only (whole-unit replacement changes other functions' hashes at equal score), and test
  every subset of uses: some uses gain, some drop. Gains: 6 functions in 34769-34774 (fn_20003
  exact); effects: fn_19883 0.9325, fn_19909 0.8405 -> 0.8884 (10.0f), fn_19985 0.8261 -> 0.8799
  (13.0f, 34814), fn_07341 0.9506 (merged 34813), fn_48664 exact (180.0f); elsewhere fn_22147
  +0.016 (34820), fn_45488 +0.004 (34821). Most other effects globals went DOWN as literals.
  gl_28552/gl_25986 `g_zeroValue` look like the 0.0f pool constant (needs maintainer: retire them).
- **HighPriest float-literal locals (Tei/GumGang renderers).** `float length = 4.0f` and
  `Rdist = 1.0f/1.2f/2.0f` literals instead of function-scope copies of named .rdata globals; also
  HP statement order (R,G,B then Rdist), and alphaT cached in a local across Tei_TowardScreen, then
  reused for the first `dif` (fn_19883 0.856 -> 0.918, fn_19893 0.81 -> 0.839, 34800). The HP
  `dif = 0/1` flag form and a bool `swap` flag fold the range check (`lea; cmp 0x21c; ja`) but
  duplicate the vec bodies (-0.2): don't use them. Related: fn_19923 0.9579 -> 0.9655 (merged) by
  dropping a uint16 cast on the dword renderFlag argument (the original pushes the dword).
- **Original LOADS a constant from memory where a literal gives `xorps`/an immediate**: read the
  existing named global. `g_zeroValue` fixed fn_19914 88.9 -> 93.3; fn_19886 read three .rdata
  floats. A memory-operand `mulss xmm,[0x010DF4E8]` means a float variable/global holding 0 (a
  literal `0.0f` multiplier becomes `xorps` + register mulss); seen in CloudKill UpdateSprite
  (z row only) and RenderStandingPanels (`sn * z` rotations with z = 0). Not a win by itself: the
  CloudKill swap scored lower (positional), so combine it with the full shape.
- **1.0 literal vs global only matters in x87 code.** MSVC turns a 1.0 literal into `fld1` only in
  x87 code; in SSE code the literal and a named 1.0 global load from the same pool address. As an
  x87 dividend, `g / x87call()` with g == 1.0 gives `fdivr [mem]`, while the original's
  `fld1; fdivrp` means the source had literal `1.0f` (fn_22596, 34453). No x87 use of
  `g_projectionDepthNumerator` is left in the original.

### 14.2 Integer constants

- **`RGB()` macro for color bytes** fixes dh/dl partial-register code; an unsigned `strlen() == n`
  compare (fn_10753 +0.083 merged 34656, fn_12171 +0.042, with the control-flow levers in
  section 7.1).

### 14.3 Float code shape

- **Float add form** (`movaps; addss [mem]` vs `movss [mem]; addss reg`) is spill-vs-register;
  operand order, `+=`, temporaries and escape tricks don't change it (EscapeTest refuted).
- **Float operation order** is real (section 6.3).
- **x87 leaf intrinsics** (`fld; fsin|fcos|fsqrt; fstp`) need their own unit with shape 0 +
  `/arch:IA32 /fp:fast` (ClientTrig.cpp, shape 14): fn_02038/39/40 52-64 -> 100. Mixed
  x87-in-SSE2 functions (fn_02033/02034) can't be fixed by flags. `__asm` is banned.
- `/arch`, `/fp`, `/Qvec-` per unit are otherwise closed.

---

## 15. Class layout levers

### 15.1 Member grouping and types

- **Split a class's members into named sub-structs**: put ctor/dtor-relevant members (virtual-dtor
  members, strings) directly in the class, keep FP-read fields behind named sub-structs
  (`RenderPlacement placement`), and let functions take a local reference. CRenderObject ctor
  fn_20991 87.1 -> EXACT, dtor fn_20998 77.8 -> EXACT, 0 other changes.
- **Named sub-object vs direct member changes FP scheduling** even at identical offsets; bisect
  which fields moved in/out of a named sub-object.
- **Keep the hot struct's NAME when splitting**: the part scheduling-sensitive functions read keeps
  the original member name; retype aliases, never expand them to full paths (-217).
- **Defaulted copy ctor copies by dword = separate scalar members.** An anonymous union, nested POD
  struct or 2-element array makes MSVC copy it as one block (movups/movq); where the original copies
  dword by dword, the members were plain scalars (ITEM_INFO flatten; HighPriest and the 2005 PDB
  agree). fn_03753/fn_11597 exact (local result, not merged).
- **Member types from the HighPriest layout**: `ZeroVector3d` members from the HP objectSegment
  layout instead of a hand-written zeroing ctor (fn_20007 +0.007, 34605).
- **Bitfield/typed member** for flag tests and **pointer member vs array element type** when the
  original re-adds `this + slot*0x15c` at each use (fn_12652) are header-level type leads.

### 15.2 Constructors and return types

- **Non-aggregate return type.** Signature: the original reads fields straight from the return
  slot (`lea eax,[ebp-X]; push eax; call; movss xmm0,[ebp-X]`), while ours copies the returned
  temporary through eax with movups. The return type had a user ctor (HighPriest's `tlvertex3d
  TransformVert`). Return a standalone struct with a zeroing ctor; don't derive it from the old
  type (the derived type adds a /GS cookie). fn_20017/fn_20095 exact (34416).
- **`= default` ctor makes `static const T x{}` constant-initialized** (drops a runtime ctor call);
  keep a non-const default-initialized static (fn_07803/07769).
- Aggregate vs user-ctor types also show up in EH state counts: see section 13.3.

### 15.3 Helpers and call targets

- **Delete invented forwarding overloads**: `// INLINED` overloads that just forward to a same-name
  overload; rewrite call sites to the real overload (fn_21323 size matched; scorer-blocked but
  accepted). Keep forwarders carrying their own `// FUNCTION` id.
- **Write a cleanup loop inline instead of a static helper** when a sibling method does (fn_02161
  CRenderer ctor 83.0 -> EXACT).
- **Copy the idioms of an EXACT twin**: `erase(begin,end)` vs `clear()`, `if` clamps vs
  `std::min/max`, `switch` vs if-chain, no redundant `= 0` (fn_13435 60.9 -> EXACT); `ReadSigned`
  helper as in `GetFieldUIntMap` (fn_48380 79.0 -> EXACT).
- **Library vs local helpers**: local copies of helpers that exist elsewhere,
  `push_back(std::move)` vs `emplace_back`, file-local getters vs `Singleton::GetInstance` made 11
  functions exact (callee identity).
- **Lambda/functor helpers**: `lea ecx,[ebp-N]` before each helper call = lambda `operator()` of
  the caller, not a free function: see section 16.3.

---

## 16. Symbol database and annotation levers

### 16.1 Names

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
  Naming 47 helpers from byte-identical COMDATs this way made fn_07958/08250/06297/06296/05602
  exact (local result, not merged).
- **Stand-in DB names on EH funclet targets.** Code byte-identical, score < 1 only from
  "different EH code or metadata", and the original unwind funclet `jmp`s to a row whose
  decorated name is an invented `??1<Something>Dtor@@QAE@XZ` (a stand-in struct used to make an
  STL dtor compile exact). td resolves funclet targets by DB name, so every caller that destroys
  that STL type in a funclet loses. Fix: rename the row to the real STL decorated name (read it
  from our funclet relocation at the same state). Seven rows
  (fn_47693/47694/47697/47698/47700/48403/48405); the renames alone made fn_47695, fn_22599,
  fn_14335 exact, no other score changed (needs maintainer: DB rename). `td check` does not list
  functions annotated on an explicit instantiation line (`template std::map<..>::~map();`).
- **Misnamed container dtor, found via unwind maps.** Code identical but the original has fewer
  EH states: our caller inlines a dtor layer the original calls out of line. Read the original's
  unwind map: a funclet that jumps to the DB's `~list`/`~PacketLengths` address while a deeper
  state jumps to an unnamed address means the DB name is one layer off. Each inlined dtor layer
  adds one `this` spill + state; out-of-line STL `~_Tree`/`~list` have 0 states. 0xCCEF40
  "~list" is `~WorldRayQuery` (1 state, its funclet jumps to the real ~list at 0xAC6C10);
  0xB01F40 "~PacketLengths" is `~_Tree` (0 states). fn_18384/18381/21231/21286 exact (needs
  maintainer: DB rename).
- **Misnamed class dtor with an inlined member dtor** (fn_21286): a `~list` row that has an EH
  frame and sets state -1 is really the owning class's dtor. Rename it in the DB and give it an
  out-of-line `= default` definition in one unit only.
- **Dtor exact except its call target may be misnamed.** Its unwind-funclet refs (`add ecx,OFF;
  jmp`) identify the real member (fn_48622, batch 34469).
- **Implicit dtors can't carry an annotation** (fn_48633): a compiler-generated
  `std::map<...>::~map` reached only by an unwind funclet needs a DB rename + unit change +
  no-decompile (needs maintainer).
- **Anonymous-namespace `?A0x<hash>` names.** MSVC derives the hash from the absolute source
  path, not content, and the server's hash changes per build (8 hashes in 8 ClientAngles
  submissions). Never refresh these names from local objs. td resolves anonymous-namespace
  names without the hash (0 unresolved among ~2,550 local relocations), so wrong-address
  relocations in that code mean wrong DB row pairings, not hash drift (the EffectLists allocator
  ctor rows were repaired by type: 85/90 name == decorated == bytes). Earlier hash-drift
  explanation is superseded by this audit.
- **Name sole-caller unnamed STL callees** so they score as the right instance (fn_09424
  `map<char,UIWindow*>::find`, fn_06249 `map<unsigned,unsigned>::_Insert_node`, found while
  working fn_09417).
- **`match_unresolved` with matching bytes after a move or rename = stale DB names of the
  function's statics.** Moving or renaming a function changes the decorated names of its
  function-local statics (`Unit.obj|?name@?1??<owner>...`), their init guard (`?$S<n>@` for plain
  statics, `??__J...@51` for `thread_local`) and the atexit destructor
  (`??__F<var>@?1??<owner>...@YAXXZ`). The DB keeps the old names, so the check resolves the
  addresses but finds no ID. Look up each unresolved address with `td symbol <addr>` and correct
  the decorated name to what the check's relocation list prints (maintainer
  `td_correct_symbol`). No code change is needed. fn_24063 (InitJobSpriteNames lambda_241):
  `name` gl_27373, guard gl_27372, dtor fn_44989 renamed -> exact. The other moved lambdas
  (fn_24044-fn_24087, fn_24138-fn_24148) had the same three stale rows each; all 312 were renamed
  the same way and the check shows 300 exact.
- **Identical-COMDAT folding** (`_Find_last<H>` vs `<I>`) is not a type mismatch; ignore.

### 16.2 Sizes

- **Symbol size vs trailing int3.** Code identical except trailing `cc` after a final
  noreturn call / last instruction means the DB size includes padding (or omits it): fix the
  size with `td maintenance symbol <id> --size N` (maintainer). Only when >= ~98% AND the rest
  truly matches (compare bytes yourself with relocs masked), and always test first in a local
  copy of `.td/symbols.json`: the first sweep gained 24 of 83 and lost 58 heavily; a later
  checked sweep made 135 functions exact, and the local test still caught one loss (fn_06201,
  reverse direction). Fill null sizes from the original's `ret` offset.
- **No "+5 int3 for noexcept EH functions" rule.** The DB extent stops at the last instruction;
  the cc run after these functions reaches 16-byte alignment (more than 5 bytes), so it is
  padding. Open for the maintainer (fn_18381, fn_48567).

### 16.3 Records and annotations

- **Stale improvable scores:** resubmit the UNCHANGED unit (`td region claim`, `td submit
  <taskIds> --files <unit.cpp>`) to refresh (ClientSin/Cos/SquareRoot/DecryptPakData -> 100).
  Re-run after big merges. On Windows pass git `--since` without shell-quoted quotes.
- **Annotating registered functions** that already have an out-of-line definition (`// OFFSET` +
  `// FUNCTION`): scores directly (seven exacts in one batch), but needs task ids from the
  maintainer; maintenance rejects it.
- **Unregistered functions** in a unit (gaps in OFFSET sequence, e.g. 0x008A9480, 0x00960F90):
  register and reconstruct (also restores multi-caller conditions, see 3.1).
- **Server record fixes**: stale `func_status.file` vs `symbols.unit` produce false "removed"
  regressions; admin fixes both.
- **`lea ecx,[ebp-N]` before a call = lambda operator(), not a free function.** A call whose
  target is set up with `ecx = &closure`, and which has no other caller, is a lambda of the
  calling function (thiscall, empty closure on the stack). A cdecl free function compiles to the
  same body, so the callee can look exact while every call site lacks the `lea ecx`. Write the
  lambda inline at the site, annotate its ID in place, and remove the misfiled free function. The
  string gate checks encoded OBFUSCATE literals against the bytes of the function that owns the
  line, so the in-place `// FUNCTION:` annotation is required. fn_24178 InitJobSpriteNames
  (`lea ecx,[ebp-0x39]` before each `XxxSpriteName()`/`XxxBodyPath()`): 55 BodyResources
  "helpers" moved in, 0.978 -> 0.992 (batch 34368). After the move, rename the lambdas' statics
  in the DB (stale-names bullet in 16.1).

---

## 17. Library code: use the upstream source

- **Write recognisable library code exactly as that version's upstream text**, including
  hand-unrolling and plain loops: RC4 44.4 -> 64.1 (OpenSSL rc4_enc.c), ShaTransform 89.0 ->
  EXACT (SEAL g()), BuildSboxLookup 84.2 -> EXACT (MacGuffin), DecodeBase64 (full upstream
  helper shape). Identify by constants (crc32 0xedb88320, MD5 T, SHA1 K). Exception: Lua lcode.c
  scores lower pristine.
- **HighPriest (RagEffect2.cpp / RagEffectPrim.cpp) is the upstream for effect primitives.**
  For an invented-name CEffectPrim function, find its `case PP_xxx:` in our dispatch, then the
  HighPriest function in the same case. Port its body literally (`m_GI[ec]` ->
  `this->state.slots[ec]`): keep HighPriest's declarations, nested ifs instead of `continue`,
  statement order and multi-step stores; keep the 2026 additions. PP_ ids up to 128 map
  one-to-one to HighPriest's Prim* functions; ids from 135 up (Arcs/Sweeps/Slots) have no
  counterpart. 11 exacts in EffectPrimitiveRendering/Motion (batches 34632/34640/34646/34653/34661).
- **Vendored C units built against the non-DLL CRT.** `call rel32` to a linker import thunk vs
  our `call [__imp_X]` (1 byte shorter per site): `#undef _DLL` before the includes, as pngmem.c
  does. fn_25125/fn_25187 exact (needs maintainer: tasks are skipped for workers).

---

## 18. Real logic differences

- **Compare the decompile branch by branch against `td disasm`.** Found: not-found path returning
  a copy instead of `{false, std::vector<T>()}` (fn_05369 67.7 -> 88.8, fn_05370 72.6 -> 81.3);
  float add order; `continue` vs `break`; missing `break`; wrong job IDs; wrong colour constants;
  shared effect object across timer branches (fn_21953, exact since `da231647e`).
- **Yield is low.** ~230 manual audits found 2 bugs; an automated diff of call targets,
  immediates, message ids and constants over 971 functions found none. Best place: low-scoring
  SMALL functions. Always submittable, but not a score lever below ~80%.
- **Trap: a real missing call can drop a >2048 B function.** Adding the original's second
  `g_texMgr.Default()` (cross branch) to fn_21262 made the size equal, so td switched to
  positional scoring: 0.894 -> 0.650 from float register-allocation shifts. Don't submit such a
  fix alone (see section 0 on equal-size scoring).

---

## 19. Submission mechanics that protect the score

### 19.1 Regression gate and batch contents

- **Regression gate has zero tolerance**: any merged function whose score drops, or whose code
  changes at equal score, returns the batch. Check `--includers --json` before/after header
  changes.
- **Solve the pair**: if a fix moves a neighbour, `td check` the whole unit and fix both; if both
  can't improve, hand the patch and its evidence to the maintainer.
- **Payload trick**: the "breaks N functions" gate counts by FILES IN THE BATCH. Include every
  file whose functions moved, even unedited (batch 33677 passed after adding ModelResource.cpp).
  A revision whose code changes only through a header must still list its .cpp in `--files`,
  otherwise it is withdrawn as "not written" and a cross-unit batch returns whole (34740,
  fn_22297).
- **Radius is transitive**: repeat `td check --includers` until the affected list stops growing.
- **List every changed function's task.** A changed helper not on your list, or a changed
  function that was peer-confirmed (not only exact), still needs its task ID in the submit
  (`td claim --unit <file>`), or the batch comes back needs_cleanup.
- **Exact-subset unit-move trap.** When a batch moves non-exact functions together with
  functions that become exact, the exact subset lands without the movers and the gate reports
  them as "removed". List only the non-exact moved tasks; the exact ones ride along unlisted
  (34516 returned, then 34525 accepted).
- **Rebase whole-file payloads.** After ANY merge touching those files, including your own,
  rebase on main, or the payload reverts peer-confirmed changes and returns needs_cleanup (34753).
- **Prelude batches: link once before submitting.** `td check` compiles units one at a time and
  never links; run `td compile --out build/exe` and grep link.log for LNK2005/LNK2019 (rules in
  section 2.6, link safety).
- **Clean-ups with identical machine code.** A rewritten function that is byte-identical to the
  original merges as a normal batch, also when its code does not change (fn_16950, batch 39582;
  46 more in the same series). A function that is not exact and compiles to the code on main is
  withdrawn ("not changed"), so put helpers in place before its first submission. A patch that only changes
  declarations or includes comes back whole and needs a maintainer.
- **Otherwise identical compiled code -> `td maintenance submit`; changed code -> task revision.** Any
  newly scored id counts as function work. compile.json changes need a direct maintainer commit.

### 19.2 Return reasons and follow-up

- **Five return reasons**: `breaks N functions that matched before` (real, your defect);
  `changes the compiled code ... function work`; `no longer eligible` (someone landed first);
  `not changed: ... compiles to the same code`; `author withdrew`. `superseded` is not a
  rejection. Relocation-only changes are returned as "same code" unless the function becomes
  exact.
- Reasons live in `returned`, `mergeFailure`, `functions[].summary` or `td result <attemptId>` ->
  `lintErrors`. Confirm every submission with `td batch`.
- Approved is not merged and can't be withdrawn: wait, re-sync, resubmit on top.
- **A withdrawn submission is not lost.** If it was correct, say so and hand the batch id to the
  maintainer, who can admin-merge it after verifying (fn_19886 68.8 -> 70.5 was merged by hand
  after being withdrawn).
- **Patch hygiene for maintainers:** never rebuild prelude patches with a 3-way text merge;
  append the FUNCTION blocks to main's file and drop stray `#include` lines that came from a
  whole-file snapshot (one patch carried 727 of them).

### 19.3 Lint and source rules

- **Never reject anything for mojibake Korean filenames**: main contains four forms of the same
  filename and none matches the original's EUC-KR bytes.
- Header function definitions need `// INLINED` above them. No blank line between
  `// FUNCTION:` and the definition (34748 rejected). String literals must exist as data in the
  exe (folded immediates like `memcmp(p,"GIF",3)` don't count).
- Audit permuter output: minimizers delete/duplicate statements; permuting dependent statements
  changes behaviour; a store may only cross a call the call can't observe.

---

## 20. Closed levers and dead ends (don't spend builds)

| lever | verdict |
|---|---|
| Compile flags `/Ob1 /Ob3 /Os /O1 /Ot /Oy /Gy /GS- /Zc:inline`, `_ITERATOR_DEBUG_LEVEL` | current flags optimal (flag sweep) |
| `/GL` + `/LTCG` | worse everywhere; original not WPO |
| Profile-guided optimization (PGO) as the cause of mixed per-site inlining | no evidence in the target: the linker's COFF group record (debug type 13, RVA 0xdeaf80) lists only `.text`, `.text$di`, `.text$mn`, `.text$x`, `.text$yc`, `.text$yd`; no PGO hot/cold groups (`.text$lp`, `.text$np`, `.text$zy`, `.text$zz`) |
| fn_21595 ProcessIncomingPackets (0.8058): unit-wide inlining control | whole-unit `td check`, fn_21595 score: `basic_string(const char*)` noinline 0.4828, forceinline 0.6541; `~basic_string` noinline 0.5041 (all three break exact siblings); `__forceinline` on `ReceiveHomunculusInfo4` 0.8021. noinline `basic_string` ctors `(const char*)`, `(const char*, size_t)`, range and copy, in 12 single and combined runs: best 0.8021 (copy ctor alone, 14 siblings drop). The original mixes calls and inlined copies of the same callee inside this function |
| fn_21595: missing inliner-visible size before the first divergent call (0x7c44) | refuted with a scratch padding build: no amount flips all five divergent sites together (`basic_string(const char*)` 0x7c44, `~ITEM_INFO` 0x7eae and 0x928d, range ctor 0x86d3, `(ptr, len)` ctor 0xa0ac), and `ReceiveHomunculusInfo4` stays rejected at every size. `inline` on that handler gives identical code |
| fn_21595: original file boundary, case order, shared case bodies, `default:` position | nothing to fix: address neighbours on both sides belong to the same unit; 534 direct calls in the same order; 399 jump-table entries to 234 bodies, grouped alike. A scoped unit (section 3.4) was not built: no prelude line raised the function |
| fn_21595: local source forms | `ITEM_INFO` default + assign at 0x7eae 0.7964, at 0x928d 0.7996, both 0.6305; extra scope (0x7eae), `const` and `const&` (0x928d) and two spellings of the 0x1298 angle expression give identical code. Before 0x7c00, 1056 stack displacement bytes differ (frame 0x46F0 vs 0x46E8), 911 of them slot swaps; no source change found that moves them |
| `/arch`, `/fp`, `/Qvec-` per unit | lose; only ClientTrig needs x87 flags |
| Compiler build 30040..30154, x86 vs x64 host | identical or worse; 30159 pin right |
| `-std:c++latest/17`, `_HAS_EXCEPTIONS=0`, `_CONTAINER_DEBUG_LEVEL` | identical or worse |
| c2 inliner knobs `/d2inl*`, frame-size switches | closed |
| `/d2ReducedOptimizeHugeFunctions`, `/d2ReducedOptimizeThreshold:N` | no change at sane values; giant functions weren't built in that mode (fn_45487) |
| `[[msvc::forceinline_calls]]`, `#pragma inline_depth`, `__asm`, invented `__forceinline` helpers | banned (section 21) |
| Definition order in a .cpp | no effect |
| Per-site inlining via any definition-level lever | loses |
| Unit moves without the inline log; unit membership on current main | lost |
| Frame-size first-divergence class (all sizes) | closed |
| cmov/setcc/call-extra-missing, call-target, imm-vs-register, eh-state, block-extra-missing, branch-condition, constant, load-vs-memop, other, push-pop | closed (first-divergence classes) |
| 99.0-99.99% band (equal size) | compiler noise |
| Near-exact small (<300 B, 90-99.9%); small size deltas 1-16 B at 80-98% | closed |
| Exact-size targeting > 2 KB | closed (section 0) |
| Declaration order of register-resident locals | byte-identical |
| Dead locals placed at one site to fix a swap there | the place hardly matters, the count does (section 9.2); never submitted |
| Statement order of stores to distinct globals, computed float stores, vertex order, field copies | closed |
| Compound-condition shape; case value order; identical case bodies | closed (`default:` position is inert, section 7.2) |
| String-temporary form sweeps | closed |
| Struct zero-init form for packet structs | closed |
| `vector3d` default ctor (empty ctor, zeroing ctor, `= default` plus 3-float ctor) | net negative over 14,605 functions (-452 to -3566 bytes); keep the current one |
| `~basic_string` extern template per unit | closed |
| Out-of-line dtor because one site calls it (~ITEM_INFO, ~MessengerMember) | big net loss |
| Redundant `this`/EH-state store pairs in destructors | one pair per MSVC-inlined implicit/STL destructor layer (~map -> ~_Tree) under /EHa; not caused by prelude forceinline; no source lever (236 destructors) |
| Unwind-state count matching | closed |
| Float add form, escape theory, SIB spellings, register-only swaps | not reachable by spelling (local count: section 9.2) |
| Padding toward the original's length | below baseline |
| Re-sweeping existing linkage lines | justified as is |
| Broad permuter sweeps over score bands | thousands of checks for +0.0001 |
| Logic audits as a score lever | coverage complete |
| One-off recipes as sweeps (loop zeroing, accumulation order, LookupMessage hoist, etc.) | 0-1 further cases each |
| fn_22596 RenderModel (0.9817) | `mesh < meshCount` gives the exact size 2101 with one wrong pair (third component: original `movss xmm0,[m8]; mulss xmm0,z`). A named `z` flips every component that uses it, two or more at a time. About 200 spellings, 6 component orders and n = 0..33 locals: never the third alone |
| fn_09727 Draw (0.9851) | `offset = offset + anchor` gives the exact size 2076; left is the argument order of one inlined draw call. Local count and by-value offset: no gain, the latter breaks two exact helpers |
| fn_09590 OnCreate (0.9963) | `index * 4` is kept because of the `AddChild(m_slotButtons[index])` use; 12 loop forms and 10 local counts no better |
| fn_17201, fn_21196, fn_23847 (0.995-0.998) | no reaction to the local count; about 45, 10 and 2 forms, main is best |
| fn_51693, fn_02019 (0.995) | never below 4 differing lines over n = 0..59; fn_51693 also 72 orders of deltas and axes x 34 counts. The third axis block of the original recomputes only `deltaX`; the form is open |
| fn_46108 SetupParticle (0.9866) | only xmm5/xmm6 swapped; 470 temporary and statement orders no better |
| fn_07056, fn_45459, fn_07039, fn_46193, fn_06930, fn_18903 | whole vectors and local count: no gain |
| Compensating rewrites that fix the size by adding a different error (fn_45487 `recordChat` loop, 0.53) | don't use |

---

## 21. Banned (instruction-shaped tricks)

- `volatile` casts/locals/refs used only to force a reload or memory operand; dead volatile locals
  to create a slot. (Legit: anti-analysis store/xor/reload chains the original visibly performs.)
- Narrowing a type only to shift registers.
- Filler that only moves a counter or the inline budget: dummy or unused locals, dead stores, empty
  step macros, a value assigned and overwritten before use. They are for diagnosis on your machine
  only. Existing uses on main are no model. The same holds for `__assume` hints and for one-element
  arrays around a scalar (section 5.5).
- Calling reserved STL internals (`std::_Traits_find`, `_Tidy`, `_Buy_raw`, `_Emplace_reallocate`)
  from a user function body; inline control belongs in the linkage header. (Legit inside explicit
  specialisations of STL templates.)
- Anonymous-union wrapping plus an explicit `this->m.~T()` call to drop an EH state.
- Invented `__forceinline`/helper boundaries that exist only to steer the inliner.
- Swapping call arguments to match bytes.
- Inline asm, `#pragma inline_depth`, `[[msvc::forceinline_calls]]`.
- Compensating rewrites that fix the size by adding a different error (section 20).

---

## 22. Tool index

### 22.1 Committed tools and commands

| purpose | tool |
|---|---|
| refresh the slot before a baseline | `td sync` |
| compile + compare a unit (4-decimal scores) | `td check <unit.cpp> [linkage .cpp.h] [--json] [--includers] [--strict]` |
| merged functions that still differ | `td improvable --all --max-score 100 --limit 500 [--by-unit] [--sort gain] [--json]` (without `--max-score` and `--limit` the list can be empty or stop at 20) |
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

### 22.2 Techniques (write your own helper when needed)

- **Original's callers of an address:** scan `.text` for `E8` rel32 calls (and `FF 15`/`jmp`)
  that resolve to the address.
- **First-divergence classifier:** align our `.cod` against the original's disassembly, find the
  first source-relevant difference, label it (frame size, call target, cmov/setcc, ...) and skip
  classes closed in section 20.
- **Instruction diff:** normalise condition aliases, mask relocation targets, diff mnemonics and
  operands; cross-check with a second disassembler (capstone) because Ghidra and `td disasm` can
  drop instructions.
- **Offline scorer:** reimplement td's `compareFunction` (positional at equal size, Myers byte
  alignment with relocation wildcards and the >= 12-byte anchored-run rule for relocations
  otherwise; section 0) to score variants in seconds.
- **Drift and length accounting:** compare positional vs aligned matches per hunk; count
  disp8 -> disp32 growth and ebp-slot mismatches by masking ebp displacements and re-aligning.
- **Unlined-reloc ranking:** list relocations that fall outside >= 12-byte anchored runs and find
  which edit breaks each run.
- **Fast variant harness:** compile the preprocessed `.i` with the shape's flags, diff one
  function, confirm the winner with `td check`.
- **COFF / jump tables / EH:** read the `.obj` symbol and relocation tables; walk handler ->
  `__ehfuncinfo` -> `__unwindtable` -> funclets as the scorer does.
- **Small test file for one rule:** a few functions that differ in one spelling, compiled with the
  flags of `data/compile.json` and `/FAcs`, plus the same with the suspected switch off (`/GS-`).
  Takes a minute and settles whether a rule exists before you search a large function for it.
- **Behavioural proof:** emulate the original and ours on the same inputs (an x86 emulator such
  as Unicorn) before claiming a logic change is equivalent.

---

## 23. Open leads (not closed, not yet tried or not finished)

Named as possible or partially done work, with no closing verdict. Re-check each against current
main (`td sync`, `td improvable`) before starting: some may already be stale. Fewer than 100
functions are listed as improvable; the leads that became exact were removed.

| lead | state / what's needed |
|---|---|
| fn_21595 ProcessIncomingPackets (0.8058, 61,880 B) | the original has one method per packet, inlined (section 2.5). A build in that shape reaches 61,900 B but 0.73, because one early drift unlines about 2,100 jump-table entries (section 0.2). Needed: the right node count before the late `std::string` constructors, so that they are rejected as in the original |
| fn_22208 (0.9739), fn_20087 (0.9945) | arms of the `OnProcess*` dispatchers: sweep single arms as in section 7.2, never all |
| fn_17556 GroundGeometry::Build (0.9423) | `movss` vs `mov` copy of tile uv fields: `GroundTileRecord` uv fields may have the wrong type. The local count alone moves it only between 0.934 and 0.942 |
| fn_21248 (0.9489) | the original inlines the helper call with `false` at the erase site and keeps the call with `true` out of line; ours does the opposite. One shared helper breaks fn_21363 |
| fn_18826 (0.9822) | plain member reads in the loop give the exact size 2411; left is the second unrolled copy of the rotation loop, which loads `m[0]` and `m[3]` before the point |
| fn_06930 (0.9906) | with the body of the exact fn_46273 inlined, the speed computation is in the right place; left is that `origin.y` must be loaded first |
| fn_19761 (0.9192) | exact with a flat CEffectPrim layout, which lowers 43 other functions: the layout has to be solved for all of them (maintainer: header change) |
| fn_19980 (0.9961) | each addition of the second block flips at its own local count, and the component assigned FIRST in the function decides the order. The original fits `z` before `x` and `y`; a natural statement that does this is missing |
| fn_12344 (0.9965) | the original has a heavier 8-byte local with one store after the select |
| Maintainer-only items | x87 helper for mixed x87/SSE2 functions fn_02033/02034 (rule change); Lua lcode.c; stray `#include` lines copied into preludes (rules in section 2.6, link safety). A server gate that links the full build, or rejects a non-inline, non-constexpr `template <>` in `Source/Linkage/*.cpp.h`, would prevent new link errors |

---

## 24. What still pays off (summary)

1. A diff-proven, function-specific structural lead (first divergence, `--skip-closed`).
2. Unit composition proven by the inline log and callers (move caller, merge interleaved units,
   split along original address blocks after the scratch-delete test). Placement alone is
   mostly exhausted: moving 34 functions to their address-cluster unit improved none.
3. STL/template specializations with bodies, plus callee inline decisions in the prelude (every
   non-constexpr `template <>` must be `inline`; link once before a big prelude batch).
4. Literal ports from upstream: library code and HighPriest effect primitives via the `PP_` case.
5. Symbol-record fixes: placeholder/wrong decorated names, stand-in or one-layer-off dtor names
   found through unwind maps, unnamed STL helpers named from compiled COMDATs, verified sizes.
6. Inlined helper and its standalone copy must both match: small source forms (a `const&` local,
   inline member via `this->member`, per-branch if/else) often fix both at once.
7. Real logic differences in low-scoring SMALL functions (beware the equal-size trap >2048 B).
8. Plain forms first: the whole call in both arms (7.1), the plain comparison (7.4), one whole
   vector (6.3), the real helper instead of a copy (2.5, 3.5). Write the function from the
   disassembly, then search; searching from main's text found nothing in 15 functions.
9. Clean batches: list every changed task, include moved files, rebase whole-file payloads.
10. The open leads in section 23.
