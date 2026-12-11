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

Refinement (w48, read from `compareFunction`): a relocation counts as matched only inside an
anchored run of >= 12 fixed bytes, and a lined relocation with the wrong target counts as wrong,
so frame drift near a call can unline its relocation (see "Scorer-aware reloc triage" in the
addenda).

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
- Prelude `extern template ~X();` seesaw (one caller inlines X, another calls it): drop the
  extern line and raise FuncSize at the calling site past its threshold step with an
  equivalent heavier spelling. `tokens.emplace_back(std::string(t))` -> `tokens.push_back(...)`
  (+1.9k FuncSize, same code) kept LoadRoute fn_03631 exact while Paint fn_03588 inlined
  `~vector<string>`: 0.9165 -> 0.9593 (34594). Step found by padding: 24.2k-24.3k there.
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
- **`extern template` of a dtor breaks EH funclet targets (fn_04294, batch 34420).** A function whose only failure is `different EH target for ??1...` (unwind funclet `jmp` to a member dtor) can be caused by a prelude `extern template std::vector<int>::~vector();`: the dtor then is not instantiated in the TU and the funclet target does not resolve to the original's symbol. Removing that one prelude line made CReputeMgr::LoadReputeGroupData 0.9962 -> EXACT, the other 30 functions of the unit unchanged. Check the prelude for extern-template dtors first when the diff is only an EH target.
- **Switch case BODY order follows source order, not case values (fn_07718, batch 34421).** Jump-table relocations "refers to +0xA but original references +0xB" with the same bodies swapped = the cases were written in a different order. Read the original table (value -> body offset) and order the `case` blocks by body address: UIMessengerGroupWnd::SendMsg menu switch 0.9449 -> 0.9470, table relocs fixed.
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

- **`lea ecx,[ebp-N]` before a call = lambda operator(), not a free function.** A call whose target is
  set up with `ecx = &closure`, and which has no other caller, is a lambda of the calling function
  (thiscall, empty closure on the stack). A cdecl free function compiles to the same body, so the callee
  can look exact while every call site lacks the `lea ecx`. Write the lambda inline at the site and
  annotate its ID in place, then remove the misfiled free function. The string gate checks encoded
  OBFUSCATE literals against the bytes of the function that owns the line, so the in-place
  `// FUNCTION:` annotation is required. fn_24178 InitJobSpriteNames: 55 BodyResources "helpers" moved,
  0.978 -> 0.992 (batch 34368).
- **`match_unresolved` with matching bytes after a move or rename = stale DB names of the function's
  statics.** Moving or renaming a function changes the decorated names of its function-local statics
  (`Unit.obj|?name@?1??<owner>...`), their init guard (`?$S<n>@` for plain statics, `??__J...@51` for
  `thread_local`) and the atexit destructor (`??__F<var>@?1??<owner>...@YAXXZ`). The DB keeps the old
  names, so the check resolves the addresses but finds no ID. Look up each unresolved address with
  `td symbol <addr>`, and correct the decorated name to what the check's relocation list prints (maintainer
  `td_correct_symbol`; otherwise list them for the admin). No code change is needed. fn_24063
  (InitJobSpriteNames lambda_241): `name` gl_27373, guard gl_27372, dtor fn_44989 renamed, which gave
  match_unresolved -> exact. The other moved lambdas (fn_24044-fn_24087, fn_24138-fn_24148) have the same
  three stale rows each; all 312 were renamed the same way (12-10), and the check shows 300 exact.
- **Branch that pushes one argument then jumps into a shared call = if/else with two calls,
  not a ternary.** `test al,al; je L; push A; jmp M; L: push B; M: push ...; call` comes from
  `if (c) f(..., A, ...); else f(..., B, ...);` (the compiler tail-merges the two calls). A
  `c ? A : B` argument gives `cmovne` instead. fn_23895 PlaySkillEffect SR_TIGERCANNON,
  0.9647 -> 0.9667 (batch 34359).
- **Cross-jumping identical case bodies = separate case groups.** If the original has a block
  like `sub ecx,1; je true; jmp <other block>` and the target block owns an extra copy of the
  `xor al,al; ret`, the original listed several case groups with IDENTICAL bodies (one per job
  line) where we merged them into one. Split the group back (dhxj/HP show the job-line order).
  Job membership across identical groups doesn't change the bytes. fn_23580
  HasJobShieldSprite (dhxj `IsProperShield`) 0.8855 -> EXACT (batch 34343). Reordering merged
  groups (720 permutations), a result flag with `break` (materializes the flag), and `default:`
  or if-forms don't do it.
  Second form: **an earlier case body cross-jumps FORWARD into a later one** (two bodies look
  swapped in layout). Merged groups always keep the earlier body and make the later one jump,
  whatever their order, label order, helpers or flags. The original had separate per-line
  groups for every line in the chain (fn_23581 IsJobWeaponTypeAllowed = dhxj `IsProperWeapon`:
  magician/archer after swordman, thief after merchant, hunter after blacksmith, wizard after
  assassin, rogue after crusader; a partial split was worse). 0.9788 -> EXACT (batch 34350).
  To prove a regrouping keeps the logic, emulate the original (unicorn) over all inputs against
  a constexpr truth table compiled from our source.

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
- **Offset kept live, address rebuilt late = two different index spellings.** Signature in the
  original: `imul off, idx, size` once, then `lea ecx, [off+base]` for the first call (e.g. a
  `DisplayName` this-pointer), and `add off, base` just before the later uses. In ours the full
  pointer is formed once, early, and kept live, often with `this` in the other callee-saved
  register. Fix: write the first access through a raw pointer (`items[slot]`, with
  `ITEM_INFO* const items = this->costumeItems.data();`) and bind the later reference through the
  container (`ITEM_INFO& item = this->costumeItems[slot];`) after the first call. The multiply
  CSEs and the add doesn't. fn_23899 UnequipCostumeItem 0.9228 -> EXACT (batch 34337). Same
  signature in fn_23598 UnequipItem: 0.9317 -> 0.9596 (batch 34339).
  When BOTH pointers stay live, map each use to the register or stack slot the original reads it
  from, and give each spelling its own name (`const ITEM_INFO& removed = items[slot];` for reads,
  `ITEM_INFO& item = this->equippedItems[slot];` for the clear/reset). Ref vs pointer, where a single spelling is declared,
  structured bindings, `std::tie`, if-init, and dead locals at 132 positions are all byte-identical.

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
- **Many identical inlined lambdas (obfuscated-name switches):** each copy's base/index order
  follows whole-function counters, not the copy's own source. Changing any one case shifts the
  same set of positions wherever the change is. Sweep the code-identical macro family UNIFORMLY
  first: `OBFUSCATE_ARRAY(text, key, char).Text()` (Text() outside the lambda) took fn_23814
  GetPetTalkName from 53 to 31 swaps (0.9982 -> 0.9989, merged 34331). Measured as no help:
  `break` after return, single exit, identifier names, preceding unit globals, compile shapes
  0-5, compiler 30153, lambda-free `thread_local` per case (worse). Moving `default:` to the top
  keeps the layout (31 -> 28), and most adjacent case swaps also keep it but only nudge the
  counter. Floors with dead locals: 16 (not natural). Exact not reachable.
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
- **Tail block reloads `this` from its spill slot = immediately-invoked `[&]` lambda (w45, fn_21253 exact,
  merged 34751, 12-11).** Signature: at a function's last block the original puts a local (here
  `g_session.storeSearchX`, live across a std::string build) in edi and reloads `this` from the stack for the
  final member call, while ours keeps `this` in edi and spills the local; the `this`/counter spill slots of the
  whole function also come out swapped. Wrapping only the tail in `[&]() { ... }();` (inlined; `this` now comes
  through the closure) fixed both. Rigid without it: named x/y locals, early return, `&&`, function-scope decls,
  30153, and a file-static helper taking `CGameMode*` (the param merges back into `this`).
  Second case (w45, fn_46326 BuildLegacyActorEntryPacket 0.9806 -> exact, merged 34791, 12-11): the original
  reloads a pointer local (`entry`) from its spill inside a mid-function block AND calls a nested arg
  (`timeGetTime()`) before pushing the other args (`&x/&y/&metadata`). A `now` local fixed the call order but kept
  `entry` in esi (worse); wrapping the block from `entry.moveStartTime` through the last `moveData` store in
  `[&]() { ... }();`, plus declaring `metadata` before x/y, gave exact. The IIFE scope matters (one statement more
  or less: 7-43 instrs off). Sweep limits (12-11, ~500 improvables): signature hits are rare; most `lea ecx`/`ecx`
  reload differences are inline-budget (`_Adjust_manually_vector_aligned`, vector ctor) or scheduling. An IIFE
  around a large block (loops, a forceinline helper inside) is NOT inlined (size drops), so the lever only fits
  small straight-line blocks. No help for the no-ebx/one-more-spill class (fn_05278, fn_05455, fn_19044,
  fn_21975, fn_01856, fn_03436: IIFE probes neutral or worse).
- **edmask frame ranking (w45, 12-11).** Mask every ebp displacement in ours and re-align (tools/edmask.py, sweep
  in _work/w45/fr): D_raw - D_masked is the frame-only share. Over the 79 non-in-flight improvables only 8 had
  a frame share >= 10 B with small masked D; besides fn_21253, all were the "original never uses ebx / spills one
  more value" RA class (fn_05278, fn_05455, fn_21975, fn_46326, fn_19598): see the no-ebx trigger notes above.
  Ranked list: _work/w45/frame-ranked.tsv.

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


## Addenda (measured levers, batches 33862 onward; newest last)
- **C2908 in a prelude (K407):** declare the specialization (`template <>` + signature + `;`) right after `#pragma once`, before the triggering includes, with forward-declared element types; keep the definition at the end. 25 of 26 recovered (batch 33880). Not possible for private nested element types (fn_02068).
- **Callee inlining in specialized STL instances (K397):** add `template __forceinline <callee>;` when the original inlines it, `template __declspec(noinline) <callee>;` when it calls it, in the same prelude. Five 37-59% instances to 100. Fails when the same callee is inlined in one function and called in another in the same unit.
- **Size-only gaps (K393, K401):** 135 functions went exact by correcting the recorded size over trailing 0xCC, after a byte-for-byte check (relocs masked) and a local symbols.json test. The local test still caught one loss (fn_06201, reverse direction), so never skip it.
- **Patch hygiene for maintainers:** never rebuild prelude patches with a 3-way text merge; append the FUNCTION blocks to main's file and drop stray `#include` lines that came from a whole-file snapshot (K402-2 carried 727 of them).
- **Redundant `this`/EH-state stores in destructors (K409):** each MSVC-inlined implicit/STL destructor layer (~map -> ~_Tree) adds one pair under /EHa. Not caused by prelude forceinline; no source lever (236 destructors affected). Closed.
- **Link safety of prelude specializations (td compile, 2026-12-08):** `td check` compiles units one at a time and never links, so it can't see this. A full `td compile` failed with 78 LNK2005 duplicates: the same std instance (`_Tree_val::_Insert_node`, `~list<X>`, `_Hash_vec::_Assign_grow`, `~_Tree`, `~deque`, `std::format<const char*>`, ...) explicitly specialized NON-inline in two or more preludes is two strong definitions. RULE: every non-constexpr `template <>` specialization is `inline` (`template <>` newline, `inline` before the return type; `inline template <>` is C2059). It stays a COMDAT, so each unit still emits and scores it. Also: a prelude must never include C headers (lua.h, lualib.h, lauxlib.h) without the `extern "C"` wrapper its .cpp uses. The prelude is read first, so the decls get C++ linkage and link fails unresolved (13 lua externals in AchievementMgr from commit 98cea237c's stray includes). Before submitting a large prelude batch, run `td compile --out build/exe` once and grep link.log for LNK2005/LNK2019.
- **For the maintainer (2026-12-08):** main's full link was broken by our prelude batches: 78 LNK2005 duplicates and 13 unresolved lua externals (fix in progress by K420). A server gate that links the full build, or that rejects a non-inline, non-constexpr `template <>` definition in Source/Linkage/*.cpp.h, would prevent this. About 3,700 stray `#include` lines copied into preludes by batches 33863/33869/33876 still need a cleanup batch.

- **Out-of-line member inlined only in its original unit (fn_23916, merged 8d902f2d8, 12-10).** Signature: an
  inlined `map::find` + `!= end()` that is NOT jump-threaded (`mov ecx,[head]` after the lookup call, then
  `mov eax,ecx; cmp eax,ecx; je`), plus knock-on preheader scheduling and a missing 16-byte loop-head alignment
  pad later in the function. A hand-written lambda/local copy of the body threads the compare and loses the pad.
  Cause: the original called a real member (`g_session.FindAchievementRecord(id)`, fn_23766) that lived in the
  same original unit, so MSVC inlined it there. Evidence: scan `.text` for `E8` calls to the member; every caller
  in other units calls it out of line, and none sits in this unit's address range. Fix: move the member's
  definition, unchanged, into the caller's unit and call it. Body wrapped in `if (found != end) {}` (not an early
  return) was also needed for the preheader order. 0.9792 -> exact; the moved function stays exact.
- **BOOL vs bool return (fn_23492, 12-10).** Signature: the result lives in a callee-saved register
  (`xor esi,esi` ... `mov esi,1` ... `mov eax,esi`) where ours keeps a byte slot (`mov byte [ebp-N],1` /
  `mov al,[ebp-N]`). The original returned `BOOL` (int). dhxj declares `BOOL CSession::InitFogParameterTable()`.
  Fix: return BOOL in the header and definition, and correct the DB decorated name (`_N` -> `H`) with
  td_correct_symbol before submitting. The dhxj shape (early return, switch on *buf, assign(base, buf), erase())
  closed the rest: 0.9232 -> exact.
- **EH state-number gap = dead `if (0)` block with `new` (fn_12191, merged 34418, 12-10).** Signature: identical
  code, but after some point our unwind state numbers sit a constant offset below the original's (the original
  skips numbers). Fix: the HighPriest version had `if (0) { AddChild(new UIRadioBtn); ... }`. Dead `new`
  expressions still consume EH states and emit no code. Scanner: _work/w44/ehgap.py (gaps that only touch funclets
  are harmless).
- **Early `c_str()` = a `const char*` local (fn_11266, merged 34424, 12-10).** Signature: the SSO select
  (`cmp cap,0x10 / cmovae`) is scheduled before unrelated arithmetic. Fix: hoist `const char* text = s.c_str();`
  and use it at the first call only (using it everywhere changes the frame). Same function: `x = q < 1000 ? 14 : 0`
  as a ternary gives the original's `xor; cmovl` shape, where an if-form gave a reversed cmov.
- **Non-aggregate return type (fn_20017/fn_20095 exact, 34416, 12-10).** Signature: the original reads fields
  straight from the return slot (`lea eax,[ebp-X]; push eax; call; movss xmm0,[ebp-X]`), while ours copies the
  returned temporary through eax with movups. The return type had a user constructor (HighPriest's `tlvertex3d
  TransformVert` has a ctor). Fix: return a standalone struct with a zeroing ctor. Don't derive it from the old
  type: the derived type adds a /GS cookie.
- **Running angle wrap (fn_19977 exact, merged 34428, 12-10).** The HighPriest form `angle += 90; if (angle >= 360)
  angle -= 360;` on one variable, instead of per-corner `a + (a < 270 ? 90 : -270)` ternaries. Not universal:
  fn_19981 and fn_19982 dropped. Try it per function.
- **w42 effects levers (12-10; batches 34422/34426/34427/34434, merged).**
  - Sub-struct reference as the loop base: `const vector3d& pre = slot.vecBPre` picks the base of the
    strength-reduced loop pointer. fn_19918 went exact; fn_19888 improved.
  - Per-component copy instead of struct assignment changes temp numbering. fn_19781 went exact.
  - MatrixMult helper `static void MatrixMult(vector3d& r, vector3d v, const matrix& m)`: by-value vector,
    y-term first (MagnumBreak.cpp shape). Fixes the matrix element load order (fn_07476, fn_18969).
  - Early `cvttss2si`: convert to an int local at function start (`const int roll = (int)state.roll;`),
    as in fn_19783.
  - The fh realdiff doesn't always follow the td score: a realdiff-5 variant scored lower. Always confirm with
    td check.
- **Early return for a negated combined condition (fn_18113 0.8323 -> exact, merged 34429, 12-10).** Signature: the
  original keeps a parameter in its stack slot and reloads it after a call, while ours caches it in ebx. Fix:
  `if (ext && strcmp(ext, ".ebm") == 0) return data;` before the call, in place of
  `if (!ext || strcmp(...) != 0) VerifyFile(...)`.
- **Equal-size trap (w48).** At equal size the score is positional, so a variant much closer in fh realdiff can
  score far lower (fn_02480: 0.8980 -> 0.7354 at realdiff 19; fn_12087: 0.9200 -> 0.8186). Finish such variants to
  exact or drop them; never submit them halfway.
- **Hidden temp numbering is per TU (w46, 12-10):** rewriting one function (fn_21194) flipped operand order in
  another function of the same unit (fn_21185). Always compare the whole unit before and after.
- **w45 UI levers (12-10; 34425/34432/34435/34439, merged).**
  - Port the dhxj loop shape: the PolishText3/4 loop from dhxj Window/UISys.cpp made fn_16992 exact.
  - Accumulate in place: `width += bitmapWidth` before the `maxWidth == 0` default, then `maxWidth < width`,
    instead of `a + b > max` at the end. fn_48518 exact.
  - Literal if/else assignment pairs (`if (r) {w=280;h=260;} else {w=140;h=224;}`) set the cmov direction, where a
    ternary or default-then-override did not. Use the configured constant, not a re-read width field.
    fn_48535 exact.
  - Additive grouping: MSVC regroups `d += a; d -= b` as `d + (a - b)`. Write `const int b = field; int d = step - b + a;`
    for the original's sub-then-add order. fn_12678 realdiff 14 -> 4.
- **`&&` operand order follows the original's compare order (fn_22651, merged 34440, 12-10):** swapping the operands
  fixed the compare order and, as a side effect, a later commutative mulss operand order.
- **Out-of-line `allocator<char>::allocate` = own unit + noinline prelude (fn_11750 0.8521 -> exact, merged 34447).**
  Signature: the original calls `?allocate@?$allocator@D@std@@QAEPADI@Z` out of line where ours inlines operator new.
  A prelude `template __declspec(noinline) char* std::allocator<char>::allocate(const std::size_t);` fixes it but
  dropped 10 neighbours in UIMessageBox.cpp. So the function moved to a new unit
  (Source/UI/Replay/UISelectReplayDataWnd.cpp) with that prelude line. It also uses a literal path prefix instead of
  the extern array, so the length is known. It merged as an ordinary function batch.
  - UIMessageBox.cpp is ordered by method name across classes (OnCreate..., OnDestroy..., Paint...), a sign that it
    mixes several original units. Other functions there may need the same split.
  - Follow-up: fn_11820 (UpdateInfo of the same class) moved into that unit: 0.9988 -> 0.9992 (one of the
    inlined `_Calculate_growth` `lea` operand orders flipped to the original's), merged 34465. No other function
    of UIMessageBox.cpp showed an out-of-line STL helper; its remaining gaps are RA/scheduling.
- **`std::swap(a, b)` vs `b.swap(a)` sets the inlined container swap's operand order (fn_15171, 12-10, 34472).**
  The original's inlined `std::list::swap` compared `cmp &data, &lines` and exchanged in that order;
  `lines.swap(listBox->data)` and `listBox->data.swap(lines)` both missed (the second also moved RA), and
  `std::swap(listBox->data, lines)` is exact. Try all three spellings when an inlined swap differs.
- **Ternary initializer -> function-scope zero + later `if` (fn_11746, 12-10, 34476).** Signature: the original
  stores the tested value to its slot, then `test; mov ecx,K; mov eax,0; cmove eax,ecx` (a `mov reg,0`
  after the test), where `int n = v == 0 ? K : 0;` gives `xor` before the test. The 2008 client declares
  `int n = 0;` at the top of the function and writes `if (!v) n = K;` after computing `v`; that shape is exact
  (0.9506 -> exact). Placing the `int n = 0;` next to the `if` did not work.
- **Late-declared coordinate local + `std::min` clamp (fn_11805, 12-10, merged 34464).** A `int x = 60;` the
  original stores right before `ToScreen(x, y)` was declared at the top of the case; moving it next to `y`, and
  `const int height = std::min(count * 16, 48);` in place of `if (height > 48) height = 48;`, made it exact.
- **Float global 1.0 used as a dividend -> literal `1.0f` (fn_22596, 12-10, 34453).** `g / x87-call()` with g == 1.0
  gives `fdivr [mem]`. The original's `fld1; fdivrp` means the source had the literal. Sweep the other
  `g_projectionDepthNumerator` uses.
- **w41 round 2 (12-10; 34462).**
  - An inlined helper and its standalone copy must both match. fn_48442 standalone dropped to 0.63 with plain
    `Add(emitter->offset, pos)`; `const vector3d& offset = emitter->offset; Add(offset, pos)` made both exact
    (fn_07211 + fn_48442). Use td check on the unit: fh can't score a function whose original size is null.
  - A byte flag at [ebp-1] compared with 1 = a per-branch bool flag assignment, HighPriest style (fn_20356).
  - A separate if/else per branch keeps the size, where a ternary or a factor local bloated it by 46 B.
  - A changed helper not on your list still needs its task ID in the submit (`td claim --unit <file>`), or the
    batch comes back needs_cleanup.
- **w46 round 2 (12-10).**
  - An inlined helper that reaches a member through an early-bound reference should be an inline member using
    `this->member`, so the original's `lea ecx,[esi+off]` appears (CCashEmotionMgr::AddSearchKey; fn_03035 exact).
  - `s.erase(s.begin())` and `s.erase(0, 1)` inline differently (a two-branch clamp vs a cmov).
  - An explicit `vector3d(x)` temporary for a by-value argument keeps an int param in its stack slot (fn_21296).
  - `mov eax,[eax+N]; call eax` vs `call [eax+N]`: MSVC uses the first for virtuals returning bool, char, uchar or
    float. The function-wide trigger is a class temporary or float negation (see "Virtual-call register form" below).
  - A dtor that is exact apart from its call target may be misnamed. Its unwind-funclet refs
    (`add ecx,OFF; jmp`) identify the real member (fn_48622, 34469).
- **Two unwind states for one string object, both with parent 0 = the original inlined a callee taking
  std::string by value (w45, fn_13870, 12-10).** Our MSVC refuses to inline SetTagButtonData there, so it is
  unsolved, but the signature identifies the cause.
- **w42 round 2 (12-10; fn_06880 exact; fn_19924, fn_19874 improved and merged).**
  - Write `*it = ...` in each branch, not `next = ...; *it = next`. The temp blocked hoisting of loop-invariant
    constants (fn_45459).
  - Branch on the range first (`if (x >= 100) {100/101/else} else {...}`) to get the original block layout (fn_19924).
  - Give each Project call its own scoped `alignas(16)` vertex instead of reusing one with `= {}`. Pass dword fields
    without a narrowing cast when the original pushes the dword (fn_19925).
  - Where the original reloads a field at each use (`movzx`, plus `cwde` for `/2`), drop the cached local: this frees a
    callee-saved register (fn_19874). Check first; fn_19917 caches it.
- **1.0f literal vs global only matters in x87 code (w47, 12-10).** MSVC turns a 1.0 literal into `fld1` only in
  x87 code. In SSE code the literal and a named 1.0 global both load from the same pool address. A sweep found no
  x87 use of g_projectionDepthNumerator left in the original.
- **Trailing-int3 DB size (fn_06201).** Code identical except for one trailing `cc` means the DB size includes
  padding. Fix with `td maintenance symbol <id> --size N` (maintainer).
- **dhxj raw-data struct types (w43, fn_07910 exact, 34448).** Copy dhxj's struct types for raw data blocks
  (`GroundLightmapInfo{intensity[8][8]; specular[8][8][3]}` copied as a whole, `GroundLightmapIndex{4 x uint32}`).
  Write the loop as `info->intensity[i%8][i/8]`.
- **Prelude conflicts (w43).** Some fixes make one function exact through a Linkage prelude change but drop
  siblings in the same unit: fn_03818 (string::assign extern template), fn_16962 (_Traits_find forceinline).
  These need a per-site form or a unit split. fh.py ignores prelude edits, so use td check.
- **Normalize in place via `float v[3]` (w46, fn_21183 +0.062).** Signature: `movss xmm,[slot]; mulss; movss [slot],xmm`
  for each component after an x87 `1/sqrt` store. Use a `float v[3]` local; scalars or `vector3d *=` get
  enregistered.
- **Virtual-call register form = a class temporary or a float negation in the function (w46, proven 12-10;
  fn_22189 + fn_21156 exact, fn_22192 0.83 -> 0.94; batches 34494/34495).** Signature: an int/pointer-returning
  virtual call is `mov eax,[obj]; mov ecx,obj; mov eax,[eax+N]; call eax` in the original and `call [eax+N]` in ours,
  while void virtual calls in the same function stay `call [eax+N]`.
  - Per call: a virtual whose result needs a conversion (returns bool/char/uchar/float/u64) always uses the register
    form; short, int, unsigned, long and pointer results do not.
  - Per function: every value-returning virtual call switches to the register form when the function also contains
    (anywhere, even after the call) a class-type temporary (prvalue) built in a `$T` slot, e.g. a `ZeroVector3d()`
    or `vector3d(x)` argument or an `IV()` with a user ctor, or a live float negation (`-x`, `-ClientSin(a)`).
    Not triggers: named locals of the same types (`ZeroVector3d z; f(z)`, `vector3d v = p; f(v)`), `vector3d{}`,
    address-taken int locals, dead or constant-folded negations (`-1.0f`, `0.0f - x`), packed SSE by itself. In the
    mini TUs the object also had to sit in a callee-saved register.
  - Fix: find the temporary in the original. Spawn/LaunchEffect zero vectors with `mov [ebp-x],0; mov eax,[ebp-x]`
    for z = `ZeroVector3d()`; `Spawn(..., vector3d(this->placement.position), ...)` for a copied position. Add
    `EffectLists* effects = g_effectMgr;` when the original loads ecx before the pushes. AiHomunGetV/AiMercenaryGetV
    (fn_22341/22342) already get it from `-ClientSin(angle)`.
  - Tally over the original: 639 register-form vs 12500 memory-form virtual calls in 4171 functions. All 16
    GetStateFlags->IsX register-form sites sit in 8 functions (fn_21156, 22189, 22192, 22341, 22342, 21959, 17955,
    45487), always all of the function's sites. The 48 memory-form sites are in 15 other functions.
  - Second signature: the trigger also stops the function using ebx (no `push ebx`; the original keeps a pointer in
    esi/edi and spills a copy to the frame). An original without `push ebx` but with register-form calls, where ours
    pushes ebx, points to a missing trigger.
  - Sweep 12-10 (w46, 826 improvable functions compiled; 5 with the form swapped). Triggers that worked: a named local
    direct-initialized through a user ctor with float members (`const ScreenPoint start(a, b);`, not `start{a, b}`;
    fn_12603 exact, 34504); `vector3d(record->position)` as the Spawn argument, together with classic
    `std::list` iterator loops that reload `end()` (fn_17682 exact, 34502); a `const UnitTextureRegion region;` local
    (flips the form in fn_17239 but lowers the giant's score). No trigger: a trivial `NaviCell() {}` ctor on an
    int-only struct, explicit `NaviRouteLine(...)` temporaries (non-trivial dtor), a `const vector2d&` bound to a
    by-value virtual return. Unsolved: fn_19633 (no floats in the function), fn_19044.
  - Round 6 (w46, 12-10): push-set sweep over 819 improvable functions (prologue callee-saved pushes, original vs
    ours): 49 differ, 32 in ebx only (18 original-without-ebx, 14 original-with-ebx). Mini-TU rules (3 ints live
    across calls, only function `f` inspected): triggers are a live float/double negation or `fabsf` (xorps/andps
    with a 16-byte mask); a user-ctor temporary passed by value to a member call or a multi-argument call
    (`ge->S(gid, x, ZV(), 0)`, `UV3(.., ZV(), ..)`, `ge->M1(ZV())`); and a derived-class lvalue (a `ZeroVector3d`
    local or array element) passed to a by-value `vector3d` parameter (implicit slicing copy). Not triggers: the same
    temporary as the only argument of a free function (`UV(ZV())`, built in place), `static_cast<vector3d&>(zv)` as
    the argument, int negation, sqrt/cvt/mul, volatile locals, 16-byte xmm constant loads, dead or constant
    negations.
    - Probe: insert `volatile float probe_ = 1.0f; probe_ = -probe_;` as the first statement and run fh. If ebx
      disappears and realdiff drops well below the 4 added instructions (fn_02081 80 -> 25, fn_22670 1065 -> 618,
      fn_19044 30 -> 13, fn_06948 86 -> 35, fn_19566 48 -> 22, fn_05278 26 -> 12), the original has a trigger that
      ours lacks; it does not tell you which. The originals of fn_02081 and fn_19044 contain no xorps/andps, so the
      trigger there is a temporary, not a negation (not found yet; `UnitTextureRegion()` as fn_02081's DrawTexture
      argument does not flip it).
      The probe is a local diagnostic only; never submit it (section 21 bans volatile steering).
    - Missing trigger fixed: fn_05551 HandleEnchantResult `Spawn(..., ZeroVector3d(position), ...)` 0.849 -> 0.9504
      (merged 34521); fn_21970 ReceiveActorStatusValue `Spawn(..., vector3d(actor->placement.position), ...)`
      0.8174 -> exact (merged 34532); fn_22670 ReapplySkillEffects, every `LaunchEffect(id, vector3d{0.0f, 0.0f,
      0.0f}, 0.0f)` -> `ZeroVector3d()` 0.8478 -> 0.9427 (34531; `vector3d{...}` is an aggregate, not a trigger).
      Extra trigger removed: our `ZeroVector3d` stand-in (the real vector3d evidently has a zeroing
      default ctor) passed to RenderTeiRect's by-value `vector3d` parameters is a derived-to-base conversion the
      original never had. Passing `static_cast<vector3d&>(corners[i])` restores ebx: fn_19917 0.9091 -> 0.9315 (with
      `if (angle >= 360) angle -= 360;`), fn_19914 0.9343 -> 0.9493 (34527), fn_19883 0.8474 -> 0.8556, fn_19893
      0.7374 -> 0.8100 (34529). The cast lowers fn_19868/fn_19884, so measure each function.
- **Implicit dtors can't carry an annotation (fn_48633).** A compiler-generated `std::map<...>::~map` reached only
  by an unwind funclet needs a DB rename + unit change + no-decompile, done by a maintainer.
- **Header-inline helper + new unit + unit-only prelude forceinline (w47, fn_04822/fn_04824 exact, merged 34474,
  12-10).** Signature: a small dtor (~SecureByteBuffer) is inlined into some callers in the original (they call
  `~vector<uint8_t>` out of line) but its standalone copy has `~vector`/`_Tidy` inlined, and its address-neighbour
  (~CipherModeBase, 2 calls) calls it out of line; ours had the opposite in both. A GPak.cpp-wide prelude forceinline
  fixed both but dropped 70 neighbours. Fix: define the helper inline in the header (annotation moves with it), move the
  address-adjacent caller into a new unit (Source/Archive/GPakCipherModeBase.cpp) whose own prelude has
  `template __forceinline std::vector<std::uint8_t>::~vector() noexcept;` and the same for `_Tidy() noexcept`. Only the
  new unit changes; it merged as an ordinary function batch with the new .cpp and prelude in --files.
- **Memory-operand `mulss xmm, [g_zeroValue]` = a non-literal zero (w47, 12-10).** A literal `0.0f` multiplier becomes
  `xorps` + register mulss; the original's `mulss xmm,[0x010DF4E8]` means a float variable/global holding 0. Seen in
  CloudKill UpdateSprite (z row only) and RenderStandingPanels (`sn * z` rotations with z = 0). Not a win by itself:
  the CloudKill swap scored lower (positional), so only combine it with the full shape.
- **HighPriest 3dlib literal shape for matrix code (w42, 12-10: fn_48536, fn_02031, fn_45850, fn_02018 exact).**
  - QUATERNION_TO_MATRIX: write it literally (xx..wz first, values[9..11] last).
  - MakeTransform: HP form `omega = rotangle / 2.0f`, the literal `1.0f`, HP statement order.
  - Append*: `matrix temp, TM; TM.MakeXxx(...); temp.Compose(*this, TM); *this = temp;` instead of a Rotate(values, m)
    helper. This reproduces the store order and the late values[8]/values[11] loads.
  - Not every sibling responds: AppendX/Translate stay on sin/cos slot RA.
- **Use count orders stack slots (w41, fn_09662).** Writing `checked = 1; break;` in each matching branch gives
  the flag a second definition and flipped two equal-use slots. `if (a == f(x)) g(checked); else g(0);` instead of a
  ternary argument gave `cmp [a],reg; cmove`.
- **Merged byte stores (w48, fn_21086 exact).** The original stores an immediate dword/word where ours stores a zero
  register: it wrote the individual byte members, which MSVC merges into one immediate store. Use the HighPriest
  OnInit store order.
- **HighPriest loop shape (w48, fn_24291 exact).** Pre-offset the origin outside the loops (`cellX -= 9;
  tileX = cellX + column`). Compute u0/v0/u1/v1 in the inner loop, with the uv math in two passes (rotate all 8,
  then normalize all 8).
- **Move template instances to another unit through a header (w47, fn_04889 exact, 34491).** Move the template
  member definition, with its annotations, into the shared header. Move the instantiating specializations
  (make_shared, _Ref_count_obj2) between unit preludes, leaving declarations behind.
  - Move virtual template members (IsForwardTransformation) too, or they are no longer instantiated anywhere.
  - Callees from a third unit that lose callers need noinline.
  - A header-inline function that the new unit now emits needs its task held: use `td region claim` on its unit
    (`td claim` of a done task returns 409).
- **HP/dhxj geometry ports (w42 r4: fn_17704 exact, fn_08008 0.896 -> 0.976).**
  - Use HP's iterator loop. Read min/max locals *after* the clamp stores (`center = (low + high) / 2`).
  - Whole-vector subtraction (`v = eye; v -= source;`) gives the x,z,y subtract order.
  - Drop pointer aliases (`const float* m = t.values`) in favour of direct `t.values[i]`.
- **Out-of-unit noinline helper hides inline flag bits (w45, fn_16977/fn_16978, 34497).** In the original, the
  first conditional EH temp flag of a caller is bit 4 and one temp slot is shared, while ours started at a different
  bit: a by-value-returning callee that is declared `__declspec(noinline)` or defined in another unit gets no flag
  bit at all. Check the callee's address: DisplayUrlTextTag (0xA7FEC0) lies inside the UIWindow.cpp address block.
  Moving it there unchanged (still exact) and dropping `noinline` restored the flags and slots (fn_16978
  0.8741 -> 0.9994). Same-function evidence for the rest:
  - `cmp ecx,eax; je` before the string assign = `s = Func(s);` (operator= self check on the returned temp).
  - Global object pointer loaded before a by-value argument copy = it was a local (`Parser* p = g_parser;`).
  - A separate copy-constructed result string returned at the end = `std::string fitted(display); ... return fitted;`.
  - A byte-temp slot mismatch around a shrinking loop: write `resize(size() - 2)` / `resize(size() - 1)` per branch,
    not one resize with a computed length.
- **Unit-placement scan result (w47, 12-10).** Of 796 improvable functions, 83 have callees missing on one side.
  Moving 34 functions to their address-cluster unit improved none, so placement is mostly exhausted. Most of the
  remaining flags are per-site inline budget, tail merging or folding.
- **Duplicated call = separate branches (w47, fn_17222).** Two calls to the same function in the original where
  ours has one: write `A && (!w || (B && C))` as `if (A) { if (w) { if (B && C) call(); } else { call(); } }`.
- **IPRA static-unit lever (w48, 12-10).** A caller-saved register (edx) kept live across a cdecl call means the
  callee was `static` in the caller's unit: MSVC's inter-procedural register allocation knows it doesn't clobber
  edx. Move the callee into that unit as static. This made fn_17688, 17673 and 17676 exact locally
  (IntersectsBounds into WorldObjects.cpp).
- **HP recursive insert.** Write `root.InsertObject(x, 0)` instead of an open-coded first recursion level. MSVC
  inlines one level itself.
- **HP inlined member helper + member-read index (w41 r4, fn_12285 exact, 34501 merged).** UIMenuWnd::OnLBtnUp
  open-coded the separator count; HighPriest has it as `GetNumBoundary(seq)` (`if (n == 0) return 0; clamp; loop`).
  Adding it as an inlined member (`// INLINED`, header declaration only) and reading the index through the
  `m_selected` member (`m_selected = ItemAt(); if (m_selected == -1 || IsSeparator(m_selected)) return;`) instead
  of a local copy fixed the register choice.
- **rvalue map key without a temp copy = `std::move(var)` (w41 r4, fn_11353 exact, 34510).** Signature: the
  inlined `map::operator[]` calls the `pair<const K, V>` piecewise ctor with `tuple<K&&>` (`$$QAH`) and passes the
  address of the loop variable's own slot (`lea eax,[ebp-N]` of the variable, no `mov reg,[var]; mov [tmp],reg`
  copy). `m[static_cast<int>(i)]` makes a temporary (extra slot + copy); `m[i]` binds `const K&` and calls the
  `tuple<const K&>` ctor (`ABH`), which td check reports as exact but is a different callee (server penalty).
  `m[std::move(i)]` gives both. Check the call relocation names (`_work/w41/bin/relocs.py obj sym`), not only bytes.
  Same function: HP `UIComboBox::OnDraw` shape (`int firstItem = m_vertViewOffset;`, rows at `(i - firstItem)`).
- **dhxj per-case order in big switches (w42, fn_24301 exact).** Port each case's statement order literally.
  Give each case group its own full body instead of a shared tail. `a = b = v` stores b first.
- **HP literal index arithmetic for table lookups (w42, fn_19772/19775 exact).**
  `sinLimit = 90 + (i - middle) * m2` with `middle = (21 - 1) / 2; m2 = 90 / middle` and function-scope ints,
  instead of a folded `sample * 9`. It changes how `g_sinTable` is addressed (SIB displacement).
  Candidates: fn_46268, 45950, 46227, 19244, 46123, 19769.
- **Anonymous-namespace hash (12-10, disputed; see w45's audit).** MSVC derives `?A0x<hash>` from the absolute
  source path, and the server's hash changes with every build (w45: 8 hashes in 8 ClientAngles submissions). w45
  found td resolves anonymous-namespace names without using the hash (0 unresolved among about 2,550 local
  relocations). So wrong-address relocations in anonymous-namespace code point to wrong DB row pairings, not hash
  drift. The EffectLists allocator ctor rows were repaired by type on 12-10 (85/90 name == decorated == bytes).
- **Local exact but server not = callee identity.** Check the names in the call relocations: e.g. `m[i]` calls
  the `tuple<const K&>` pair ctor where the original uses `tuple<K&&>` (`m[std::move(i)]`, w41 fn_11353).
- **Exact-subset unit-move trap (w48, 34516 returned, then 34525 accepted).** When a batch moves non-exact functions
  together with functions that become exact, the exact subset lands without the movers, and the gate reports them as
  "removed". List only the non-exact moved tasks; the exact ones ride along unlisted.
- **Eager flag computation (w48, fn_21121 exact).** If the original computes `flags & mask` before the state
  compares, set a `char` flag with an if-statement and test it with `== 1` (dhxj style). A bool local sinks the load.
- **Equivalent spelling that inlines more raises the inline cost of later sites (w47, fn_22289 0.9274 -> 0.9998,
  34524 merged).** Signature: the same STL call (here `assign(const char*, size_t)` with a constant 0) is inlined at
  some sites and called at later ones in the original, but inlined everywhere in ours. In CLoginMode::ShowLoginError
  `message.clear()` at two early sites -> `message = ""` (operator= inlines the whole assign path, folding to the
  same clear code) raised FuncSize enough that the later `message.assign("")` and `message = ""` sites became
  out-of-line `assign(g_emptyText, 0)` calls as in the original; size went to 4609 = original. Look for the
  earlier sites whose spelling can be the heavier equivalent (`= ""` vs `.clear()`, `operator=` vs `assign`).
  Limit: fn_09312 (UIAdvenPartyBoardWnd::SendMsg) is far from its threshold; 50 extra statements don't flip it.
  Second case (w47, fn_23478 CSession::GetTalkType 0.9560 -> 0.9618, 34538): `parts[0].append(token.c_str(),
  token.size()); parts[0].append(" ");` -> `parts[0] += token; parts[0] += " ";` (one more inline level each)
  pushed the 38th `operator==(string, const char*)` (/gocp) and a later TokenCount out of line as in the original.
  Diagnose with `/d2inlinelogfull:<fn> /d2inlinelogdetails:1`: the callee's "initial threshold" jumps at a FuncSize
  step (operator== 25 -> 46 between FuncSize 14344 and 14455; assign(QBDI) 152 -> 272 between ~19.5k and ~23.9k);
  only FuncSize accumulated *before* the site counts (heavier code after it does nothing). Also: a block whose
  statement order differs from its siblings (`offset = -1; parts[0] = ...` vs `parts[0] = ...; offset = -1;`)
  blocks the original's shared-tail jump; match the sibling order.
  Not this lever: a callee inlined late but called early in the original (fn_17253 m_code move-assign) means the
  late site sat inside a small inline helper whose callees were decided at the helper's own FuncSize
  (`static void AssignWhisperCode(window, code) { window->m_code = std::string(code); }` gave the original's
  size 2550 but RA/slot drift made the equal-size positional score drop, 0.8753 -> 0.8082, not submitted).
- **const& push of a temporary (w47, fn_19390 0.9267 -> 0.9444 + fn_19360 0.6842 -> exact, 34530).** If the
  original calls `_Emplace_reallocate<const T&>` (decorated `@AB...`) where ours calls `<T>` (`$$Q...`/rvalue),
  the push bound a const reference. When a named local reshuffles the frame, bind the temporary instead:
  `v.push_back(static_cast<const T&>(T(a, b, c)))` keeps the temporary's slot/dtor stores and the const& callee.
  The const& instantiation in the same unit then compiles like the original.
- **Two identical inlined filter blocks = one inline helper (w47, fn_19390).** The original threaded
  `cmp 0xcc; jnz <visited check>; jmp <continue>` in both copies of a 15-line skip condition. Our two hand-written
  copies gave `je continue` fall-through. One `static bool IsLinkBlocked(...)` with `if (...) return true;` returns
  (not `return a != b;`, which materializes `setne`) used by both loops reproduced the threading.
- **Same-unit real member instead of a static copy (w43, fn_11512/11515 exact, 34523).** When the original inlines a
  small member that has no out-of-line callers in its address range, the caller lived in that member's unit. Move
  the caller next to the member and call the real member. A free static copy taking a pointer doesn't reproduce
  the code.
- **Ternary found-pointer (w43, fn_09367/09393 exact, 34528).** A `mov ecx,edi` copy of the value list::remove
  compares against means `T* p = it != end ? *it : nullptr; if (p) {...}`.
- **Stand-in DB names on EH funclet targets (w41 r5, 12-10).** Signature: code byte-identical, score < 1 only from
  "different EH code or metadata", and the original unwind funclet `jmp`s to a row whose decorated name is an invented
  `??1<Something>Dtor@@QAE@XZ` (stand-in struct used to make an STL dtor compile exact). td resolves funclet targets by
  DB name, so every caller that destroys that STL type in a funclet loses. Fix = DB rename to the real STL decorated
  name (read it from our funclet relocation at the same state). Seven rows (fn_47693/47694/47697/47698/47700/48403/48405);
  renames alone made fn_47695, fn_22599, fn_14335 exact locally, no other score changed (_work/w41/patches/db-standin-dtor-names.md).
  Note: td check does not list functions annotated on an explicit instantiation line (`template std::map<..>::~map();`).
- **HP per-case early returns (w45, fn_18308 exact, 34535).** Split a combined `&&`/else-if rejection chain into
  separate `Reset(); return -1;` blocks, as HighPriest writes them.
- **Re-read globals instead of caching them (w45, fn_24372).** `mov [ebp-x],9; idiv [ebp-x]` with repeated global
  field loads = the source re-read the fields at each use.
- **Signed parameters on inlined callees (w48, fn_08004 exact, 34539).** A spilled temp lands in a different
  parameter home slot at equal size: the inlined callee's parameters were signed `int`, not unsigned (HP
  GetAnimation(int,int)). The bounds check still compiles to one unsigned compare. A DB decorated-name fix may be
  needed (fn_45854 II -> HH).
- **Real-helper replacement vs equal size (w43).** Before you replace hand-inlined code with the real helper call,
  check whether it makes the size exactly equal to the original. At equal size the score is positional and can
  fall sharply (fn_16994, fn_19139). A one-byte difference keeps the more forgiving LCS scoring.
- **Class temporary within a call chain (w46, fn_02081 exact, 34537).** The original doesn't use ebx and has no
  xorps/andps, while ours pushes ebx. Pass the class temporary straight into a call whose object is held across
  another call in the same expression: `GetGameMode()->DrawTexture(..., Load(...), UnitTextureRegion())`. Neither
  half works alone.
- **vector3d default ctor measured (w46, 12-10): rejected.** An HP/dhxj empty ctor, a zeroing ctor or `= default`
  plus a 3-float ctor are all net negative over 14,605 functions (-452 to -3566 bytes). Keep the current stand-in.
- **EH state order gives local declaration order (w45, fn_23509 exact, 34543).** Unwind states are numbered in
  construction order. Declare locals in that order: `start` first, then `values`, then `name`.
- **Error branch as an early exit (w45, fn_12756 +0.046).** When the success path falls straight into the shared
  exit block and the error block comes later and jumps back, write `if (!ok) { err; break; } A;` instead of
  `if (ok) {A} else {err}`.
- **Crossed globals = store order (w44, fn_23604 +0.10, 34544).** Globals that look crossed usually mean our source
  stores them in a different order. Check that before changing annotations.
- **Allocate stubs (w44, fn_10262 +0.063, 34549).** A function that ends in `_Throw_bad_array_new_length` +
  `_Xlen_string` + `_Xran` had `allocator<char>::allocate` inlined. Fix it with a unit prelude line
  `template __forceinline char* std::allocator<char>::allocate(const std::size_t);`, only if no other function in
  the unit drops (UIEditCtrl: 10 drop).
- **Enum element type (w44, fn_09748 +0.03, 34547).** A vector instantiation whose `_Xlength` copy belongs to one unit
  holds an enum element type (`std::vector<MSGSTRINGID>`).
- **Use the returned reference (w43, fn_18826 0.8511->0.9537, 34551).** When an inlined helper fills an out-param
  and returns `T&`, bind and use the returned reference: `matrix s; const matrix& r = GetScreenRotation(s);`.
  Using `s` directly compiles the same as the hand-written copy.
- **Hand-copied helpers (w43 r6):** most opencode.txt pairs were false positives. A faithful copy compiles to the
  same code as the inlined helper, so this only pays off where the copy differs.
- **Forceinline orphan helper (w47, fn_13870 0.955->0.9859, 34550).** A helper that exists out of line in the
  original with no call sites was inlined into its one caller. Our cl rejects inlining it (1291 B, even with `inline`),
  so replace the hand copy with the real call and put `__forceinline` on the helper's definition. The orphan's code
  doesn't change, and the caller's EH states line up. Compare with a tuned copy first; it can be better (fn_19018,
  fn_07099).
- **Misnamed container dtor via unwind maps (w47, fn_18384/18381/21231/21286 exact locally; needs DB rename).** Code
  identical but the original has fewer EH states: our caller inlines a dtor layer that the original calls out of line.
  Read the original's unwind map: a funclet that jumps to the DB's `~list`/`~PacketLengths` address while a deeper state
  jumps to an unnamed address means the DB name is one layer off. Each inlined dtor layer adds one `this` spill + state;
  out-of-line STL `~_Tree`/`~list` have 0 states. Examples: 0xCCEF40 "~list" is `~WorldRayQuery` (1 state, its funclet
  jumps to the real ~list at 0xAC6C10); 0xB01F40 "~PacketLengths" is `~_Tree` (0 states). (A "+5 `int3`
  for noexcept EH functions" DB-size rule was proposed here; it is NOT applied, see the coordinator note below.)
- **Aggregate temporary (w41, fn_02326/02368 exact locally; needs admin).** An extra unwind state for the last member
  of an inlined ctor temporary, where the original goes straight to the complete-object state, means the original
  type was an aggregate (`push_back({...})`). Callers that use `T x{}` or `m_x()` must become default-init.
- **Early field read into a local (w42, fn_13823 +0.02, 34555).** A `this->field` load placed early and spilled in the
  original means the source read it into a local at that point.
- **Per-case argument pushes with one shared call (w42, fn_09435 +0.05, 34556).** Each case called the function itself
  and the compiler cross-jumped the calls. A shared argument local with one call is the wrong shape. Putting the
  not-owned branch first with early returns fixed the ebx/esi/edi push set.
- **Wrong emplace instantiation = pair type (w45, fn_06201 exact, 34559).** "different EH code" on an STL emplace call
  whose original builds the node before hashing is the non-key-extractable path: the inserted pair's first type
  differs from the key. Write `insert(std::pair<unsigned int, T*>(key, new ...))`; `{}`, make_pair and
  pair<int,...> take the extractable path.
- **By-value class parameter first (w45, fn_19465 +0.025, 34554).** An extra class-typed state with parent 0 for an
  argument temporary disappears when the by-value class parameter comes first in the single-caller static helper.
- **Single-read local gets rematerialised (w46, fn_45936 0.84->0.95, fn_18872 exact locally, 34558).** The original
  loads a field inside a branch and loads it again from memory after the join, while ours hoists one load into a
  register (often an extra `push ebx`). The original read the field once into a local (`int alpha = p->alpha;`),
  and MSVC re-loads the unmodified memory at each use. Two separate field reads get merged into one hoisted
  register instead. Aliasing stores were ruled out.
- **Extern copy-ctor prelude blocks store merging (w41, fn_12835/fn_46632 exact locally, 34563).** Ours zeroes
  `[ecx]`, `[ecx+10h]` and `[ecx+14h]` before the movups, where the original stores `[eax]=0` once: remove
  `extern template std::string::basic_string(const std::string&)` from the unit prelude. This is unit-specific;
  removing it from the other 17 preludes breaks an exact function in each. A prelude-only change must also name
  the unit .cpp in --files.
- **Misnamed class dtor with an inlined member dtor (w41, fn_21286).** A `~list` row that has an EH frame and sets
  state -1 is really the owning class's dtor. Rename it in the DB and give it an out-of-line `= default` definition
  in one unit only.
- **Unnamed push_back-sized copy that returns the element = emplace_back (w44, fn_06197, 34553).** The copy ends
  with `add eax,8` before ret. Use `emplace_back` with a non-const lvalue so it gets its own `_Emplace`
  instantiation, and add a prelude line `template __declspec(noinline) decltype(auto)
  std::list<T>::emplace_back<T&>(T&);` (it only compiles with decltype(auto)).
- **Per-branch tail calls the compiler merged (w48, fn_22021 merged 34561, fn_22432 34570).** Signature at a
  join: an argument of one shared call is a phi, e.g. `mov esi,0xf19; push esi; jmp` into a shared
  `LookupMessage` call; a constant argument stored to a dead parameter slot (`mov byte [ebp+8],0` ...
  `push [ebp+8]`); a register copy `mov eax,esi` before the shared pushes; format pointers selected
  into ebx/edi per branch. The original wrote the full call sequence in EACH branch with literal arguments
  (HP `CNpc::SetSprJob`: `sprintf(spr, "NPC\\%s.spr", name)` per branch; RODEX delete result:
  `Confirm(LookupMessage(SUCCESS), ...)` + `SendNotice` per branch); the late cross-jump merged them.
  A selected local (`message = cond ? A : B;` or a per-branch format local) then one call does not
  reproduce it. Reverse case seen in fn_13173: there the merge already happens and the gap is RA.
- **Coordinator note on the "+5 int3 size" advice above:** it is not applied. The DB extent stops at the last
  instruction. The cc runs after these functions reach 16-byte alignment (more than 5 bytes), so they're padding.
  This is open for the admin (fn_18381, fn_48567).
- **lvalue vs rvalue map key at different sites (w45, fn_48632 exact locally).** One lvalue key site and one rvalue
  site instantiate both `operator[]` overloads, so `_Find_lower_bound` has two users and isn't inlined. Use the
  original's key form at every site.
- **Hidden callee mismatch (w45).** An STL callee's "different EH code" only shows once the caller's size matches.
  Compare our instance body directly with the original address (_work/w45/scan/scan.py).
- **Mapped type from the emplace value copy (w45).** `mov al,[arg]; mov [node+0xc],al` = a 1-byte mapped type.
  One STL copy shared by several units means they all use the same element type.
- **extern ~vector<int> prelude = wrong EH target (w41, fn_03819/fn_06548 exact, 34582/34583).** "different EH target
  ??1?$vector@H..." with identical instructions: the prelude's `extern template std::vector<int>::~vector();`
  makes inlined dtors call the ~vector thunk, where the original calls `_Tidy<int>` directly. td accepts the
  reverse but not this. Remove the line per unit, checking the whole unit (3 units regress).
- **Tagged ctor for an out-of-line base ctor (w47, fn_45573 +0.052, 34587).** When an inlined derived ctor calls the
  base ctor out of line in one unit and inline in another, add an inline-only tagged derived ctor that runs the plain
  base ctor, and use it at that site.
- **Repeated ctor calls = per-case locals (w47, fn_13129).** N out-of-line ctor calls of one type in a switch means a
  local declared in each case. Check the frame size, though: it can still drop.
- **Forceinline INLINED helpers to spend budget (w47, fn_19746 0.9362->0.9949, 34597).** Applies only to real
  `// INLINED` helpers the original inlines at every site (AGENTS.md); never invent a helper for it (section 21). Our function inlines a late
  dtor or assign that the original calls, and the unit's `// INLINED` helpers are inlined by callgraph decision.
  Make those helpers `__forceinline`: forced inlining comes first and uses up budget, so the late site is called
  out of line again. Later source sites are inlined first.
- **One STL site inlined among out-of-line siblings = small helper (w43, fn_17253 0.8753->0.9569, 34596).** Signature:
  inside a big function every `std::string` ctor/assign/dtor is called out of line (budget spent), but one site has
  the `string(const char*)` ctor (strlen loop + assign), the move-assign and the temp dtor fully inlined. Inlining is
  decided bottom-up: a small callee gets its own STL calls inlined first, and is then inlined whole into the big
  caller. Write that site as a single-use `// INLINED` static helper (`SetWhisperCode(window, code)` with
  `window->m_code = std::string(code);`). Same function: the whisper placement block followed HighPriest's shape
  (ww/wh locals, Move recomputes `x + count*17`, else-branch x2/y2 with `y2 > 0`).
- **Shared case bodies cross-jump when the inner cases `break` (w43, fn_09417 0.841->0.860, 34602).** The original's
  ID_BUTTON2 jumps into the outer UM_DEFPUSH `RefreshCurrentList()` block, and the shortcut else-branch jumps into
  the ID_CLOSE `CloseWindow` call (call list: one of each, ours two). Every inner `case ...: X; return 0;` of the
  nested switch written as `break;` to the outer `return 0` lets MSVC merge them. Also renamed sole-caller unnamed STL
  callees in the DB (fn_09424 map<char,UIWindow*>::find, fn_06249 map<unsigned,unsigned> `_Insert_node`).
- **Real missing call can drop a >2048 B function (w43, fn_21262).** Adding the original's second
  `g_texMgr.Default()` (cross branch) made the size equal, so td switched to positional scoring: 0.894 -> 0.650
  because of float RA shifts. Don't submit; listed as a trap.
- **Helper context decides inlining (w42, fn_09312 exact 34593, fn_21244 exact 34607).** Each call is decided at the
  FuncSize of the function it is written in, and a helper decides its callees at its own small size before being
  inlined whole. If the original calls out of line what ours inlines inside a forceinline helper, the helper didn't
  exist: write its body in the caller. If the original inlines what ours rejects in a big switch, the call sat in a
  small helper: add one. Diagnose with `/d2inlinelogfull:<sym> /d2inlinelogdetails:2`.
  Round 10 sweep (w42): a single-use member called out of line through one call instruction reached by two
  compare paths = two syntactic calls, each followed by its own `break`, that the backend tail-merged (the inliner
  saw two sites). fn_10055 ClearChecks +0.012 (34617). Not this lever: `_Traits_find` with a runtime needle
  (rejected without details even in a 3-line TU; fn_16962/16950), `_Tree::find` of map<int64,...> (same),
  C3dAttr::CellAt in ProcessGroundClick (rejected without details only in that function; fn_21329).
- **dhxj single-iteration slot loop (w44, fn_19818 exact locally, fn_19901 +0.004, 34601).** CEffectPrim code that
  indexes m_GI[0] was written as `for (ec = 0; ec < 1; ec++)` over slots[ec]. Port that loop literally.
- **HP struct member types (w44, fn_20007 +0.007, 34605).** ZeroVector3d members from the HP objectSegment layout,
  instead of a hand-written zeroing ctor.
- **Structured binding over make_pair (w46, fn_21796 exact, 34595).** `const auto [kind, value] =
  std::make_pair(x % 10, x / 10);` keeps the values in a hidden aggregate, so a later `value % 10` isn't folded
  and the original's fresh idiv comes back.
- **Block-scoped tuple temporary (w46, fn_21691 exact, 34589).** `int index; { EquipSlots s = ...; index =
  std::get<0>(s); }` shares the frame slot with later temporaries and pushes from the slot before the ecx load.
- **HP loop shape (w46, fn_13077 exact, 34600).** A while loop with if/else where each branch increments the
  iterator and index itself, with the break check after; literal if/else sprintf instead of a ternary (cmov).
- **Forceinline member helper for cross-jumped call sites (w46, fn_09435 +0.10, 34603).** Arguments pushed per case,
  then a jump into one shared call: use an `// INLINED __forceinline` member helper called from both cases.
- **idiv + imul kept unfolded (w45, fn_12287 exact, 34604).** Re-read the field and use named intermediates:
  `const int row = (y - 17) / rowHeight; const int rowTop = row * this->m_rowHeight; y = rowTop + 4;`.
- **cmov direction (w45, fn_12096 exact, 34604).** A late-declared const local in the ternary with the addition
  split off: `const int top = this->m_contentTop; y = slot >= 8 ? top : y; y += 18;`.
- **assign(ptr, len) with a cmov length = if/else literal assignments (w45, fn_12346).** Not `s = c ? "a" : "b"`.
- **Identical if / else-if bodies stay separate (w44, fn_19827 exact, 34609).** dhxj's `if (a) {X} else if (b) {X}`
  merged into `if (a || b) {X}` changes instruction order. Same family as split case-groups.
- **Gate note:** a changed function that was peer-confirmed (not only exact) must be listed in the batch; otherwise
  the batch comes back needs_cleanup.
- **By-value struct return (w41, fn_46340 0.8494->0.9429, 34620).** The original loads the hidden result pointer
  into eax only at the end, and its blend is vectorized where a result reference would block that: the function
  returns the struct by value. DB decorated name updated.
- **HP literal ports of small, low-scoring functions (w41: fn_17876, fn_23818, fn_10816 exact).** Below 0.85 and under
  1500 B, a literal HighPriest port often fixes the whole function.
- **Inverted condition with an empty then-block (w48, fn_21659 0.837->exact, 34613).** Over 2 KB (positional score),
  a failing inner test jumps to a sibling block in ours but to the common tail in the original. Writing
  `if (!a || !b) { } else { body }` gives the original's targets. Find these with a jump-target-aware positional
  compare (_work/w48/tools/pos.py, scan4/jscan.py); fdiff hides jump targets.
- **Double result kept in its stack home (w44, fn_22343 exact, 34624).** The original stores `double result` to its
  home and reloads it on the unassigned path. Use the dhxj shape: assign the result in each branch, then
  `if (result != 0.0 && (A || B || C)) result = 0.0;`, not a bool flag plus a ternary.
- **Uninitialized local read on the failure path (w44, fn_22349 exact, 34630).** The original loads a slot with no
  store on that path: the local was declared uninitialized and assigned only on success (dhxj l_TraceAI).
  Initializing it to a fallback value changes register use and layout.
- **noinline explicit instantiation for one late out-of-line STL call (w43, fn_12750 +0.024, 34639).** A prelude
  line `template __declspec(noinline) std::string& std::string::operator=(const std::string&);` when no sibling
  needs it inlined. Name the unit .cpp too.
- **break vs return 0 in an inner switch (w43, fn_22313 +0.03, 34627).** A `push eax` zero-reuse after an inner
  switch means the cases ended in `break` to a common return.
- **Unsigned 64-bit multiply (w43, fn_22309).** mul with cross-multiplies, no imul: the operand was unsigned
  (`static_cast<std::uint64_t>(x) * 10000000`).
- **push_back(std::move(local)) (w46, fn_07420/07421 +0.009, 34621).** The original stores the new particle to its
  slot and passes that slot's address to push_back: no extra copy variable.
- **Unit-scoped forceinline via a new unit (w42, fn_16962 0.726->exact, 34629).** When a unit-wide prelude
  forceinline would drop co-unit functions from other original units, move the inlining callers and their statics
  into a new unit with its own prelude (TextLinkInfo.cpp + `template __forceinline std::_Traits_find<...>`). It merges
  as a normal function batch.
- **HP literal port via the PP_ case label (w45, 7 exacts in EffectPrimitiveRendering/Motion, 34632/34640/34646).**
  For an invented-name CEffectPrim function, find its `case PP_xxx:` in our dispatch, then the HP function in the same
  case of RagEffect2.cpp. Port its body literally (m_GI[ec] -> this->state.slots[ec]): keep HP's declarations,
  nested ifs instead of continue, statement order and multi-step stores. Keep the 2026 additions.
- **std::transform in-place loop (w43, fn_18061).** A store to `[base+delta]` (delta = destination begin minus source
  begin) with movzx means `std::transform(b, e, b, [](unsigned char c){ return (char)std::tolower(c); })`. Not
  submitted: it hits the equal-size trap.
- **Const-ref rhs local for compound assignment (w47, fn_21097 and fn_20054 exact, 34628/34634).** A lone addss
  operand swap in an inlined `vector3d::operator+=`, where the original loads the lhs first: write
  `const vector3d& rhs = member; lhs += rhs;`. fn_20054 also needed dhxj's `a = b + a` with a unit-local
  INLINED operator+.
- **Return-by-value projection helper (w47, fn_20085 exact, 34648).** An out-struct local that sits above the scalar
  slots in our frame but below them in the original came from an inlined function returning the struct by value
  (dhxj TransformVert). Write it as an `// INLINED` helper that returns the struct.
- **Check address neighbours before a unit split (w42, 12-10).** If the functions a prelude line drops sit right
  next to the target in the address range, they shared its original unit. The gap is then per-site inline budget,
  not a unit split. fn_10406, fn_10763 and fn_09748 are all this case.
- **td scorer changed 2026-12-10 (w48).** Size-mismatched functions are now scored by a Myers byte alignment
  (relocations are wildcards). If D <= 3072 edits, the score is about (n+m-D)/(n+m). Only above 3072 does it fall
  back to the positional score for functions over 2048 B. Bytes after a shift now earn credit; pushing D over 3072 is
  a cliff (0.9 -> ~0.4). Tools: _work/w48/fs/ed1.py (D per variant), frames.py (ebp-slot mismatch).
  Frame lever: a slot misplaced by one aggregate costs about 2 edits per reference. An object the original keeps below
  the scalars = an inlined callee's by-value return (fn_20088 0.41->0.94, 34642).
- **Single exit via nested if/else (w41, fn_21329 +0.05, 34651).** The original jumps from every path to one shared
  epilogue, while ours duplicates epilogues. Use dhxj's nested if/else with a single `return result` instead of early
  returns.
- **Partly inlined helper (w44, fn_22338/22339 exact, 34636).** The original open-codes only the first call and calls
  the rest out of line: drop `__declspec(noinline)` and use dhxj's `int key = 1; f(key, ..); f(++key, ..)` form.
- **Exact sibling as a template (w44, fn_24158 0.73->exact, 34649).** Port in the body shape of an exact sibling with
  the same logic (result variable plus nested if/else, from fn_24221).
- **Store through a reference local keeps it ahead of a later load (w46, fn_21310 exact, 34658).** The original stores
  a member before loading another member of `this` that ours hoists above the store. Writing that one store through a
  reference local (`std::uint32_t& actorId = this->balloonActorId; ... actorId = id;`) blocks the hoist. Fits where the
  function already uses reference locals (`int& placed`).
- **HP if/else flag store keeps a later load in place (w46, fn_02094 exact, 34652).** `this->fog.supported = (caps & F) != 0`
  let a later `this->device` load move above the store; HighPriest FogSwitch's `if (caps & F) x = TRUE; else x = FALSE;`
  on the by-value caps result (no caps local) matched.
- **bool param from movzx+add without setne (w46, fn_22103-22106, admin patch).** `movzx eax, byte [ebp+8]; add eax, BASE`
  for a message id, with the param reloaded after an earlier store = `if (flag) f(BASE+1) else f(BASE)` on a `bool`
  param (MSVC folds the if/else to flag+BASE only for bool). Changing the param type renames the decorated name: needs
  a symbol-DB correction before submitting.
- **HighPriest RagEffectPrim.cpp holds the Prim* functions (w45, 4 more exacts, 34653/34661).** PP_ ids up to 128
  line up one-to-one with HighPriest's; ids from 135 up (Arcs/Sweeps/Slots) have no HighPriest counterpart. Mapping
  and porter: _work/w45/r15/map2.py, hpprim.py.
- **Lead (w43, unproven): idiv with the divisor hoisted to a stack slot vs the original's magic multiply.**
  `int a = (int)f; a %= 360;` gives `imul 0xb60b60b7`, where the single initializer `(int)f % 360` gave
  `idiv [ebp-N]` (inlined UpdateCircleParticle).
- **HighPriest UI literal levers (w42, fn_10753 +0.083 merged 34656, fn_12171 +0.042).**
  - Separate ifs where the original re-tests a member.
  - Per-branch literal call results instead of an id variable plus one call.
  - An unsigned `strlen()==n` compare.
  - The `RGB()` macro for color bytes (fixes dh/dl partial-register code).
- **Cached member pointer across a loop (w41, fn_13810 0.79->0.96, 34657).** The original spills a member pointer
  across a loop but reloads the member inside the body. Cache it in a local for the loop start and the tail, keep
  `this->member` in the body, and read the entry count into an int local. Under the alignment scorer, structurally
  closer variants of a different size now beat equal-size ones.
  Note: ed1.py's estimate can differ from td check; use it only to rank variants.
- **Const-ref rhs works in both directions (w47, fn_19941 exact, 34655).** A const-ref local on the second operand
  flips the memory-operand load order either way. It does not change destination-register choice or xmm naming.
  Navigation GetCell by-value returns: a dead end (17 exact callers break), _work/w47/navref.
- **sete/test/jne in a match loop = inlined bool helper with if/return true/return false (w41, fn_18061 0.9223->0.9555).**
  `if (strncmp(...) == 0)` and a `return strncmp(...) == 0;` helper or lambda both compile to a plain `je`. The original's
  `sete al; test al,al; jne` came from a small INLINED helper written `if (cond) { return true; } return false;`. With
  std::transform for the lowercase copy, the size moves off the equal-size trap.
- **Undo invented helpers that the original wrote inline (w41, fn_07869 0.8459->0.9664).** Ours shared ReadPalette/
  DecodeIndexedRows forceinline helpers between two branches. dhxj LoadBMPData writes each copy literally (palette loops
  per branch, `int padded = (width + 3) & ~3`, width re-read every inner iteration). Writing them out removed the hoists.
  Equal-size w44 variants now gained size again because the rest of the fix landed together.
- **Shared cmov tail for per-branch `if (!x) x = K;` (w41, fn_21262 0.8942->0.9155).** `mov ecx,K` in each branch plus
  one `test eax,eax; cmove eax,ecx` at the join = `x = x == 0 ? K : x;` in each branch (if form gives per-branch jne).
  Adding the missing second `Default()` call is safe together with it because the size no longer equals the original.
- **HighPriest local array for x87 spills (w46, fn_46292 exact locally).** `float waterLevel[3]` instead of three
  float locals fixes the spill-slot order.
- **Field-wise comma initialization (w46, fn_01894 exact locally).** `a.shift = 0, a.expansion = 8;` instead of
  `a = {0, 8};` changes scheduling and register allocation after it (HighPriest 3dlib CreateBuffers).
- **Per-case sends with a per-case buffer (w46, fn_21657 exact locally).** HighPriest Zc_Boss_Info: each case
  declares its own `message[256]` and does its own SendNotice calls.
- **Table reads inside products (w44, fn_46232 exact locally).** Float products with the wrong operand order where
  the code reads sin/cos tables into named locals. Fix with the exact sibling's shape: read the tables inside each
  product (`g_sinTable[tilt] * scale * g_cosTable[index]`) and compute the single-factor term first.
- **Projection helper takes a const vector3d& (w45, fn_19852/19859 exact locally, fn_19862 0.82->0.98).**
  `// INLINED static RenderVertex ProjectedVertex(const matrix&, const vector3d&)` fixes the +0x20 frame gap
  in the CEffectPrim render family. The const& parameter fixes the operand order of the `pos + rot` adds.
- **Function-scope EH flag bit = string returned by value (w45, fn_19880).** `or edi,1` / `and edi,~1` with the flag
  slot zeroed at entry: write `MapName() == "..."`, not `std::string(mapName) == ...`.
- **Inline map find (w45, fn_19852).** `cmp node, head; jz` followed by use of node+0x14 means
  `auto it = m.find(k); if (it != m.end())` inline, not a pointer-returning Find helper (cmovne).
- **Case order in giant switches (w48, fn_22208 D 5355->3449).** MSVC lays out a jump-table cluster's case bodies in
  source order. A block moved in the binary = a case in a different place in the original source. Find them by
  matching jmp-split segments and taking the longest increasing subsequence; .rdata string order confirms.
- **Local array keeps decomposed values in slots (w43, fn_12777 exact locally).** `int rgb[3]` instead of three
  int locals: the original stores them at entry and reloads with movzx.
- **Caller-side 32-bit math vs an inlined int64 helper (w43).** A two-operand `imul r32, m32` in the original means
  the caller computed the int expression itself.
- **Bool helper with sete/test/jne (w41).** Write the inlined bool helper as
  `if (cond) { return true; } return false;`.
- **Per-branch `x = x == 0 ? K : x;` gives one shared test/cmove at the join (w41).**
- **Scorer correction (w43).** Equal-size functions are still positional locally, also under 2048 B. Alignment only
  applies when sizes differ.
- **Move an inlined member into the unit that open-codes it (w45, fn_19885 0.73->0.97 locally).** If a callee is
  open-coded in unit A but called out of line everywhere else (E8 scan), move its definition unchanged into A.
  Then write the caller in the HighPriest shape with a plain call.
- **Plain duplicate calls under the alignment scorer (w45, fn_19854 D 2961->2459).** Undo hand-made tail-call
  sharing (a shared second call with a colour variable), even if the instruction diff count rises.
- **Exact sibling plus parameter mutation (w44, fn_21106 0.89->exact, 34675).** Use fn_10110's HighPriest rotation
  shape, then `blend |= this->blendFlags; Submit(p, blend);` instead of a flags local. The original keeps the
  parameter in a register from an earlier compare.
- **Search exits into a separate "found" block = std::find_if lambda (w44, fn_14686 0.9587->exact, merged 34759).**
  Signature in the original: an inlined search loop whose hit branch jumps FORWARD to a two-instruction block
  `mov ebx, ecx; jmp <join>` placed after the loop, with the not-found path falling through to `xor ebx, ebx`. Ours,
  with a range-for helper that returns early (`FindButton`), loads the candidate straight into the result register.
  Write the search as `auto found = std::find_if(c.begin(), c.end(), [x](T* e) { return e->field == x; });`
  `T* r = found != c.end() ? *found : nullptr;`. Scan: orig `mov r32, r32` that is a jump target followed by a
  backward `jmp` (script idea: _work/w44/sib/foundscan.py; at 12-11 only in-flight functions also showed it).
- **Paired sign assignments per branch (w41, fn_22406 exact, 34678).** Two sign locals set by an if/else-if chain:
  declare `float sx = 1.0f, sz = 1.0f;` and assign both in every branch, X first, including the 1.0f ones (dhxj).
- **Call-arg local before a vcall (w41, fn_21307 exact, 34705).** An argument loaded before the `mov ecx,this` /
  vtable setup was computed into a local first: `const int y = g_mouse.y + 1; menu->Move(g_mouse.x + 1, y);`.
- **fn_19995 auto-vectorization:** solved by the `vector3d*` view entry below (0.5655 -> 0.6744).
- **Running-angle 90-degree steps (w46, fn_19989 exact, 34703).** The original's `cmovl eax,edx; lea edx,[eax+ecx]` is
  dhxj's `int angle = a1; angle += 90; if (angle >= 360) angle -= 360; const int a2 = angle; ...`, with all
  angles computed before any table use. Ternary forms don't match. Candidates: fn_19877, fn_19907.
- **Adjacent args loaded low-then-high = one wider field split at the call (w44, fn_21355 exact, 34711).** Keep the
  int64 (GetWeapon()) whole in the stored record and split it at the call site.
- **Decompiler fields shown as locals: compute into the fields in the original's store order (w44, fn_22569 +0.08,
  34716).**
- **32-bit argument computation = int callee parameters (w44, fn_21153).** The original computes the arguments in
  32-bit registers where ours narrows them to bytes. Check the HighPriest/dhxj signature. A header change:
  admin patch in _work/w44/patches.
- **Duplicated tail, cross-jumped (w42, fn_21579 exact, 34704).** The failure block falls into the epilogue and the
  success block jumps to it: the shared tail was written in both branches (dhxj servermove) and the compiler merged it.
- **Implicit argument conversion keeps argument order (w42, fn_18127).** `f(std::string_view(p), ..)` hoists strlen
  ahead of all pushes; passing `p` evaluates it in argument order.
- **Parameter used directly in one branch (w42, GPak bodies).** The original pushes the parameter home slots in one
  branch while the local copy is still made at entry: only that branch used the parameter.
- **Vectorized ZeroVector3d array via a `vector3d*` view (w45, fn_19995 0.5655 -> 0.6744, 34720).** Original keeps the
  ZeroVector3d ctor zero loop yet loop-vectorizes the four quad vertices (unpcklps-built {d,d,-d,-d}, mulps/subps, then
  a second addps with `cos * {12,12,12,12}`). Loops indexing the `ZeroVector3d vec[4]` array directly fail with C5002
  reason 1200; `vector3d* v = vec;` and looping over `v[i]` vectorizes. Two loops (rotate, then `v[i].x += cos*12`)
  reproduce the extract/repack between subps and addps. Sweep of all units: no other packed-SSE mismatch left.
- **Angles computed at their point of use (w46, fn_19985 +0.062, 34724).** The original interleaves angle wraps with
  table loads: declare each angle next to its first use.
- **int loop counter (w46, fn_21025 0.92->0.98, 34725).** The original recomputes `step*5` from the counter each
  iteration (movzx + lea) where ours strength-reduces it: make the counter int.
- **Byte color store order follows reversed source order in if-chains (w46, fn_19879).**
- **Literal memcpy byte count from the reference (w44, fn_21069 exact, 34729).** An inlined small memcpy where the
  original loads both xmm chunks before storing: use the reference's odd count (dhxj `memcpy(.., 31)`, not 7*4).
- **Defaulted copy ctor copies by dword = separate scalar members (w42, fn_03753/fn_11597 exact locally).** An
  anonymous union, nested POD struct or 2-element array makes MSVC copy it as one block (movups/movq). Where the
  original copies dword by dword, the members were plain scalars (ITEM_INFO flatten; HighPriest and the 2005 PDB agree).
- **Recursive helper moved into the caller's unit (w45, fn_17660 exact, 34728).** MSVC inlines one level at the
  depth-0 call; replace a hand-inlined loop with the call.
- **Inlined helper indexing `transform.values[k]` directly, not through a local pointer alias (w45, fn_08008).**
- **Branch source order decides block layout (w45, fn_17500).**
- **Dead-store zero-init (w44, fn_21334 +0.03, 34741).** Original zeroes part of a local struct with one movlpd/movq:
  write `T m = {};` then assign the other fields (overwritten zero stores are dropped) instead of per-field `= 0`.
- **Field reference base (w44, fn_21334).** `lea reg,[p+off]` once then `[reg]` everywhere = function-entry
  `const T& f = p->field;`.
- **Case-group permutation sweep (w48, fn_22192 exact, 34743).** Case order follows the original's block/jump-table
  layout; a cheap permutation sweep over case groups found it (REBELLION before ABYSS_CHASER).
- **Counted for-loop vs remaining-counter do/while (w48, fn_22192).** `for (i = cur; i < n; ++i)` gives a different
  esi/edi assignment than a remaining-count do/while.
- **Prelude forceinline vector::_Destroy (w48, fn_22313/22260 locally +).** Blocked for workers (prelude-only + skipped
  task); admin patch _work/w48/patches/fn_22313-destroy-forceinline.patch.
- **Separate instantiation restores single-use inlining (w42, fn_12132 +0.022, 34745).** Original inlines one
  emplace_back site and calls the others out of line: give the other sites a different argument type
  (`static_cast<const char*>(text)`) so the first instantiation is single-use. Confirm with /d2inlinelogfull.
- **Gate note:** a revision whose code changes only through a header must still have its .cpp in `--files`,
  otherwise it is withdrawn as "not written" and a cross-unit batch returns whole (34740, fn_22297).
- **do { if (!c) break; ...; } while (false) gets an STL call inlined (w46, fn_11306 0.90->0.9555, 34755).** A late
  `if (pos != npos) tail = s.substr(..)` site was "rejected" in /d2inlinelogfull; the do-while(false) form inlined it.
- **$T flag cleared right after use = return of an inlined by-value function (w46, fn_11305 MERGED 34749).**
- **Unit split + own prelude with template noinline _Find_lower_bound (w46, fn_05604 exact MERGED 34744).** List the
  new unit's prelude in td check files (untracked files are not copied to build-head).
- **Lint:** no blank line between `// FUNCTION:` and the definition (34748 rejected).
- **Vendored C units built against non-DLL CRT (w47, fn_25125/fn_25187 exact locally).** `call rel32` to a linker
  import thunk vs our `call [__imp_X]` (1 byte shorter per site): `#undef _DLL` before the includes, as pngmem.c does.
  Skipped tasks: admin patch _work/w47/patches/fn_25125-fn_25187-png-undef-dll.patch.
- **fn_13433 UIMerchantShopMakeWnd::SendMsg levers (w41, 0.91->0.9576 MERGED 34756, 0.9738 in 34761):**
  - one function-scope `char buf[24]` shared by several loops (HighPriest) gives the right frame; loop-scope buffers shrink displacements;
  - message as a single expression `Confirm(Format(Lookup(id), x.c_str()).c_str(), ..)` = original's use of eax + out-of-line ~basic_string;
  - `break` vs `return 0` in the last case picks which cross-jumped tail copy survives;
  - case order sets EH state numbers of temporaries;
  - `size() <= i`, constant-first `0 == price` (int64: also lo/hi test order), std::min/max for int64 clamp = cmov;
  - int64 locals feeding __allmul declared in the original's order.
- **Gate note (w42, 34753):** a whole-file payload must be rebased on main after ANY merge touching those files,
  including our own, or it reverts peer-confirmed changes and returns needs_cleanup.
- **Missing second reference (w42, fn_06498 exact locally with a dummy reference).** Original calls out of line, ours
  inlines, and the inline log shows a single use in our unit: the original unit had another user. Find and port it.
- **Stale prelude noinline line (w47, fn_09733 0.84->0.90, 34766).** Original inlines ~basic_string at each loop end;
  the unit prelude forced it out of line. Removing the line restored inlining and the original's `this` spill.
  `this` spilled at entry in the original but enregistered in ours = look for missing inlining or other pressure first
  (mini-TU: only setjmp, __try, or catch-uses-this force it structurally).
- **Unit split EH metadata (w42, fn_14559 0.9962->exact locally).** Moved function identical but "different EH code
  or metadata": copy the source unit's prelude __forceinline ~map/~_Tree/_Erase_tree lines into the new unit's prelude.
- **Named float global at an .rdata pool address -> literal (w48, 6 gains 34769-34774; fn_20003 exact).** Test every
  subset of uses (subset.py): some uses gain, some drop. gl_28552/gl_25986 g_zeroValue look like the 0.0f pool
  constant (retirement candidates, maintainer).
- **Extra EH states with no state stores = one early exit per state (w41).** Each break/return that destroys a live
  local adds a state number.
- **Jump table at the end of a size-mismatched function (w41, fn_13425).** td counts table relocations "unlined"
  when the padding before it shifts, so fewer edits can score lower. Offline scorer: _work/w41/s1211/tdscore.py.
- **One-line prelude ablation (w47, fn_10777 +0.013 34776; fn_00918 exact as admin patch).** A prelude line can be
  stale for one function and needed by the rest of the unit; ablate one line at a time with a full-unit comparison
  (_work/w47/abl/abl.py). Rarely a pure gain. Call-list triage: ignore _Tidy_deallocate vs ??1basic_string (ICF).
- **$T flag bits mark inlined by-value returns (w46, fn_16950 0.78->0.9835 34788, fn_11624 0.88->0.93 34775).** `or flag,bit`
  after a string is built and `and ~bit` at destruction = `x = s.substr(..)`; use the ctor spelling only where the
  original has no flag. "after recursive inlining: can't return by value" in /d2inlinelogfull -> do/while(false) wrap.
  Candidate finder: _work/w46/sw7/flags.py.
- **Skipped STL bodies via prelude lines (w47 12-11).** noinline `_Traits_equal` makes skipped `_Find_last` /
  `_Forced_rehash` exact (0.49-0.51 -> 1) in units without that line; dropping a stale forceinline `_Umove` made
  `_Insert_range` exact. Skipped tasks: admin patches only.
- **Per-branch duplicated store blocks the cmov (w41 12-11, fn_20321 exact, 34789).** The original selects two
  string pointers with a real branch (`cmp; jne; mov edi,A; mov eax,B; jmp`) where ours gets `cmove`. Fix: the
  dhxj per-case shape, where each branch also holds an identical field store
  (`lastPrim->animSpeed = 4; SetSpriteName(..); SetActionName(..)` in both arms). MSVC hoists the store but
  keeps the diamond, and the calls tail-merge with phi registers.
- **HP float-literal locals in the Tei/GumGang renderers (w41 12-11, fn_19883 0.856 -> 0.918, fn_19893 0.81 -> 0.839,
  34800).** `float length = 4.0f` and `Rdist = 1.0f/1.2f/2.0f` literals instead of function-scope copies of named
  .rdata globals. Also: HP statement order (R,G,B then Rdist), and alphaT cached in a local across
  Tei_TowardScreen, then reused for the first `dif`. The HP `dif = 0/1` flag form and a bool `swap` flag fold
  the range check (`lea; cmp 0x21c; ja`), but they duplicate the vec bodies (-0.2). Do not use them.
  Follow-up (34807): per-function literal sweep (replace one .rdata float global with its literal inside one
  function only; whole-unit replacement changes other functions' hashes at equal score) gave fn_19883 0.9325,
  fn_19909 0.8405 -> 0.8884 (10.0f). fn_19923 0.9579 -> 0.9655 MERGED by dropping a uint16 cast on the dword
  renderFlag argument (original pushes the dword). Same sweep elsewhere: fn_48664 exact (180.0f), fn_07341 0.9506
  (34813 MERGED), fn_19985 0.8261 -> 0.8799 (13.0f, 34814). Most other effects globals went DOWN as literals.
- **Compiler-generated ??_E out of line (w42, fn_07958 0.9891->0.9991 MERGED 34785).** Original calls the vector
  deleting dtor out of line, ours inlines it as single use: move the other delete[] user (a small dtor) into the
  unit. DB: fn_07999 (0x756E70) named ??_E basic_string 12-11 so the call resolves.
- **Block-scoped address-taken locals shrink the frame (w44, fn_08021 0.9257->0.9906 MERGED 34782).** Same code but
  larger frame: locals passed by address (input.Read(&bytes,4)) were declared per block in the original, so they share
  slots. Map which reads share an [ebp-X] slot to choose scopes. Independent field assignment order also changes RA.
- **Alphabetical SendMsg run = one original unit (w46, fn_12760 0.9349->0.945, 34801).** Ours inlined ~ITEM_INFO at the
  item-case exit (single ITEM_INFO user in UIShortCutWnd.cpp); the original calls it out of line. The exe's SendMsg
  overrides sit in class-name order (UINewChatWnd .. UIQuickSlotWnd .. UIShortCutWnd), so UIQuickSlotWnd::SendMsg
  (fn_12752, also an out-of-line ~ITEM_INFO caller) shared the unit: moving it unchanged restored the call and the EH
  states. A header-inline COMDAT routed to the old unit (fn_12543 CSkillInfo::operator=) then shows in td check only
  under the unit named first; the server withdrew the unchanged moved function and kept the payload.
- **$T flags never constant-folded in the original (open, w46).** fn_09128/fn_12171: the original keeps the EH flag
  in a register from entry (`xor esi,esi` ... `or esi,1` / `and esi,~1`) in loop-free code; ours stores constants
  (`mov [flag],1`). In mini-TUs only a real loop around the temporaries reproduces the or/and form; do-while(false),
  for(;;){break;}, 30153 and statement order do not. A sweep of exact functions found no loop-free example.
- **`(c ? 0 : A) | B` vs `c ? B : A|B` (w46, fn_02480).** The original's cmov between two constants (0x400/0x600)
  came from the explicit two-constant ternary; the or-form is CSE'd with an earlier `c ? 0 : A`. It made the size
  equal (616) but positional scoring dropped (0.898 -> 0.7354): remaining gaps are one load scheduled before a store
  and a tail-duplicated `xor ecx,ecx`.
- **View->world round trip through the same copy (w42, fn_06970 exact 34817).** xmm swap in a hand-inlined transform
  with identical instructions: `const float*` view/inverse, non-const `vector3d position` copy,
  TransformToView(viewPos, position, view), adjust, MatrixMult(position, viewPos, inverse) back into the same copy
  (as CEZ2STREffect::ApplyHeadOffset). A fresh `world` local keeps the swap.
- **Call-order comparison finds misplaced statements (w45, fn_12750 0.868->0.906, 34809).** Diff the original's
  call sequence against ours; reorder the source statements to match.
- **Partial inline via 2nd reference, again (w45, fn_11370, 34805):** explicit map copy-ctor instantiation.
  DB: fn_11621 (0x89F500) named allocate<_Tree_node<pair<const int,IdListLine>>> 12-11. Open: fn_19541 (0xB90FA0)
  = vector<PathCell>::_Emplace_reallocate<const PathCell&>, unnamed; fn_19573 needs one-site-inline lever.
- **min/max clamps as an if-chain (w44, fn_12342 +0.04, 34819).** lea/cmov on addresses + extra temps in ours =
  std::min/max reference temporaries; original wrote `if (x < 1) x = 1; if (x > lim) x = lim;`.
- **Flag via `bool f = false; if (c) f = true;` (w44, fn_12342):** original `mov ecx,1; movzx; cmovg` + byte compare.
- **Compute both, then clamp (w44, fn_12232 +0.008).**
- **noinline _Change_array/allocate/_Umove for out-of-line vector growth helpers (w47, 12-11, 8 skipped STL bodies
  exact as admin patches, bundle-1211 section 2).** Census: of 1,952 annotated skipped tasks, 79 differ only by the
  noexcept +5 int3 padding and 73 are instruction-identical with the DB extent including the catch funclet
  (evidence/db-extent-funclet-1211.tsv).
- **Standalone push_back returning the element in eax = C++17 emplace_back<const T&> (w45, fn_19549).**
  `emplace_back(constLvalue)` at one site + `push_back(constLvalue)` elsewhere gives emplace_back two references:
  rejected at the direct site, inlined inside push_back, no prelude noinline needed. DB: fn_19541 named
  _Emplace_reallocate<const PathCell&> 12-11; fn_19549 rename pending (admin patch fn_19549-emplace-back).
- **Original calls _Traits_compare where ours calls basic_string::compare = compare was inlined (w41, fn_06478/06479
  identical locally, admin patch).** Prelude `template __forceinline int std::string::compare(const std::string&) const noexcept;`.
- **Per-function .rdata literal sweep outside effects (w41):** fn_22147 +0.016 (34820), fn_45488 +0.004 (34821).
- **`= {}` then explicit first and later fields (w46, fn_24201 exact 34822).** Packed record zeroed as word@0 + two
  qwords with a later dword zero dropped; `{0}` and memset forms differ.
- **Pointer IV in the for-increment fixes latch spill-store order (w43, fn_19963/19964 exact 34921).** Original stores
  the index-scaled IV before the pointer IV at the latch: `Slot* slot = slots; for (int i = 0; i < 4; ++i, ++slot)`
  (order `++i, ++slot` matters). If the inlined helper then hoists loads, read through a local pointer
  (`const float* angles = slot.height;`).
- **One-element aggregate local for load order / jump threading (w43, fn_21765 34930, fn_23484 34933 exact).**
  `const int sex[1] = {packet->sex};` before the job store restores load order; `Map* entries[1] = {&...};` with
  `it != entries[0]->end()` threads `cmp node,[head]` where a ref/pointer does not.
- **Aligned frame + movaps init + movups copy, no alignas on the type = inlined by-value-returning helper (w45,
  fn_19925 exact 34927).** `verts[i] = TransformVert(wtm, v);` assigned straight from the temporary (a named local loses
  it). The helper must be inlinable: E8-scan and move it into the caller's unit (fn_19933 -> EffectPrimitiveRendering.cpp).
  Replaces alignas(16) stand-in vertex locals.
- **Shared stack slot = one reused variable (w41, fn_12761 exact 34915).** Two same-type slots swapped/merged vs the
  original: the original reused one variable (map find result and copy-loop iterator were one `it`, reassigned in
  `for (it = saved.begin(); ...)`).
- **Late return-value set = early-return success path (w41, fn_07881 exact 34919).** `mov bl,1` after the last call's
  `add esp` -> positive condition with its own exit (`if (a == Z_OK && b) { cleanup; return true; }`) then the failure
  path with its own cleanup; the compiler tail-merges them.
- **HighPriest explicit per-element stores (w41, fn_20098 exact 34926).** Where HP writes tlvert[0..3] fields as
  explicit statements, do the same instead of 4-iteration loops; fixed a pointer-reload schedule slot.
- **Field reads into named locals like a sibling (w41, fn_48427 0.9875->0.9995 34925).** Read rect fields into named
  locals in the order a sibling function in the unit does; reverse commutative operands (`- right - left`).
- **IIFE for late by-value argument pushes (w46, fn_14555 exact 34912).** Original pushes a call's by-value struct
  argument (POINT for PtInRect) only after the stores that build a local RECT; ours interleaves the pushes with those
  stores. Fix: `const BOOL onScreen = [&] { RECT bounds{...}; return PtInRect(&bounds, pos); }();`. A static
  `// INLINED` helper (POINT by value or by reference) did not reproduce it.
- **IIFE around a member copy block (w46, fn_48676 exact 34831, fn_07271 rider +0.017).** Original `lea edx,[eax+4]`
  sub-object address + integer mov copy of a float = the copy statements were in an inlined lambda.
- **td scoring detail (w48, read from td.exe compareFunction):** score = 2*same/(n+m); a relocation counts as matched
  only inside an anchored run of >=12 fixed bytes, and lined relocations with a wrong target count as wrong. Lower D
  does not guarantee a higher score. Offline model: _work/w48/fs/al2.js + ed2.py (misses wrong-target relocations).
- **Positional-era patches gain now (w48):** 12-04 force patches with D <= 3072 rose 3/3 (fn_07750 0.92->0.97).
- **Identical code + identical unwind map but "different EH code or metadata" = FuncInfo EH flags (+0x20) (w45).**
  Original flags 4 = function was declared noexcept; implicit noexcept does not set it. Add explicit `noexcept` (or a
  defaulted base move ctor so the derived one is noexcept). fn_18431/fn_07769/fn_14397 exact locally (skipped tasks,
  admin patch noexcept-ehflag-3fn). Missing defaulted move ctor: fn_05415 + fn_05418 exact (RenewQuestInfo).
  Tool: _work/w45/rl/ehcmp.py compares unwind maps/flags orig vs obj.
- **Insert argument spelling picks the emplace instantiation (w41, skipped tasks, admin patches).** Extra stack copy
  of &_List + 12 B dword copy = std::make_pair; string copy ctor on the key = value_type(k,v); EH state +2 =
  try_emplace (piecewise). DB names were derived from our code, so these need DB renames (fn_05974/05975, fn_02887, fn_00909/00912).
- **Value-init shape reveals the default ctor kind (w41).** Member-wise zero stores = user-provided ctor; merged
  movq/movups zeroing = aggregate; memset(sizeof) before ctor in map::operator[] = in-class `= default`. When
  switching to `= default`, drop `member{}` inits elsewhere (CTipBoxMgr memset). fn_07263/08261/09120/12548 exact locally.
- **Closed: clamp branch vs cmov (w44, fn_46022/fn_19225).** Original duplicated the shared store tail into the clamp
  arms before if-conversion; MSVC 19.29 (30153 and 30159) if-converts every faithful spelling (~120 variants). Branch
  survives only with memory-only RMW, a second side effect in an arm, or a conditional join - all unfaithful here.
- **Never refresh `?A0x...` anonymous-namespace names from local objs (w47).** The hash comes from the absolute
  compile path, not content; the server's names match its own build.
- **DB naming 12-11:** 40 unnamed STL helpers named from byte-identical COMDATs (w47 naming-apply-1211.tsv + 7 earlier);
  fn_07958/08250/06297/06296/05602 exact locally after it.
- **Element-by-element copy where ours calls memmove = element type not is_trivial (w42).** v142 _Uninitialized_move
  memmoves only for _Really_trivial (is_trivial + trivially assignable); default member initializers (or a std::pair
  element, per HighPriest) give the loop while keeping the aggregate. fn_07917, fn_02138, fn_02159 exact locally (admin patches).
- **Scorer-aware reloc triage (w48 12-11).** In size-mismatched functions a reloc counts only inside an aligned run
  with >= 12 fixed bytes, so frame-offset drift or a shifted `jmp end` makes every nearby call/global reloc "unlined".
  Tools: `_work/w48/fs/rl.py` + `rl.js` (td compareFunction model, 619/660 within 0.002), `breakers.py`/`fshift.py`
  (what breaks the runs), ranked list `_work/w48/fs/reloc-ranked-1211.tsv`. A uniform -4/+4 frame shift points at
  ONE structural difference, often far from the drift. fn_06596 0.8489 -> 0.9889 MERGED (34846): ctor-zeroed struct
  fields set with `if (v[i] != 0) s.f = true;` (orig `cmovne` from the zero field; `s.f = v != 0` gives setne) plus
  `insert(std::make_pair(id, s))` instead of a const value_type local restored the frame and 67 relocs.
- **Open lead fn_20087 (w48 12-11):** 672 relocs unlined because every case's `jmp end` rel32 is off by 32; +26 of it is
  EF_NEW_CROSSIMPACT_HIT, which ours if-converts into a string select while the original (and our identical
  EF_ABC_CROSSIMPACT_LINE) keeps per-branch calls. Fixing that case is worth about +0.05.
- **One fewer EH state at the last member of a temporary's ctor = the type was an aggregate (w45).** A user ctor adds a
  state after the last member; C++20 brace-init of an aggregate does not. If the original uses the implicit move
  ctor, there is also no user dtor/operator=. Fix side effects: `T x{}` zero-fills (use `T x;`), init-list `m()`
  value-inits (drop it). fn_02326/fn_02368 exact locally (RenderAdapter, admin patch: removes 4 annotated
  implicit members). Tool: _work/w45/eh2/ehscan.py.
- **Call result through a bool flag (w44, fn_45610 0.9709 -> exact, MERGED 34849, 12-11).** Signature: the original
  keeps a pointer in eax (`mov eax,[..]; test eax,eax; mov ecx,[eax+N]`), but ours uses ecx, in an `a && b && call() == true`
  chain. Write it as `bool sent = false; if (a && b) sent = call(); if (sent == true) {...}`. Nested ifs, early
  returns, a ref local, an IIFE, dead locals and 30153 did not change it.
- **A field reload after a same-unit pure callee = the callee was in another original unit (w44, fn_06380 0.8734 ->
  exact locally, admin patch).** Signature: the original tests a field, calls a function, then reloads the field. In
  natural source order, ours CSEs the reload because the callee (here `ServiceOptions::Get`) is defined in the same TU
  and does not write memory. Test it in fh by deleting the callee's body from a variant. If that makes the function
  exact, split the unit at the address gap (here the STL tail 0x6C2B10-0x6C40A0 ends unit A). Inline prelude
  specializations that only the moved code uses stop being emitted in the old unit, so their DB unit must move too
  (fn_06344, fn_06408).
- **Small inline helper called out of line though FuncSize padding doesn't matter = second reference in the original
  unit (w41).** Prelude noinline instantiation of the other user (map::operator[] -> pair piecewise ctor) restores it;
  fn_12547, fn_09968 exact locally (admin patches; DB pair ctors fn_12455/fn_09964 named 12-11).
- **Explicit-instantiation mangling follows parameter spelling (w41):** top-level const turns PBD into QBD; non-const
  `_Traits_compare` prelude lines give an unresolved callee. noinline (not extern) let the key-size hoist happen:
  fn_17856/fn_17996 exact locally.
- **Container value with value-init zeroing + one extra dtor/EH level = struct with a container member** (derived
  class only zeroes). fn_05229/05230/05196/05199 identical (needs 10 DB renames).
- **`= default` ctor makes `static const T x{}` constant-initialized** (drops a runtime ctor call); keep a non-const
  default-initialized static (fn_07803/07769).
- **Element special-member fingerprint (w42 census, _work/w42/census/census.py).** Out-of-line copy loop + memset
  value-init + `T x{}` zero-fill in callers = user copy ctor with `T() = default` (fn_02400); member copy ctor
  (e.g. string) inside _Umove = user-declared dtor suppressing implicit move (fn_10237/10238); memset then member
  ctors in _Ufill = defaulted/implicit default ctor (fn_07803/07769). Pick the variant whose --includers check
  leaves callers alone (DMIs dropped ~20 SpriteAtlasRecord callers).
- **Case-local member pointer steals the `this` register (w46, fn_13825 0.9558 -> exact, 34855, 12-11).** Whole-
  function rotation (orig `this` in edi, a case temp in ebx; ours the reverse) in a big SendMsg switch: one case had
  `UITabControl* tabs = this->m_tabs;` used twice. Reading `this->m_tabs` directly (no local) restored the original
  assignment everywhere. Find it: register-permutation diff (`_work/w46/tr/rot2.py`) shows a rotation; then look for
  a pointer local caching a member inside one case. Same idea for any long-lived pointer local the original lacked.
- **Loop exit not threaded: redundant in-loop break (w46, fn_10262 0.9742 -> exact, 34852, 12-11).** Signature: ours
  merges the npos/end constant into a phi after an inlined `find` (`or esi,-1; cmp esi,-1; jne top`) and CSEs a
  string capacity load into a register; the original jumps from the not-found path straight to the exit and tests
  the found path with `je exit; jmp top`. `while (pos != npos) { ...; pos = s.find(","); if (pos == npos) break; }`
  gives exactly that; do-while/for(;;) only get the backedge inverted (`jne top; jmp exit`, 1 B shift, worse score).
