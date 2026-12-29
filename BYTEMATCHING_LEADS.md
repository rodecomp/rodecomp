# Byte matching: open leads and measured dead ends

Project-specific results for this target. `BYTEMATCHING.md` teaches the general techniques, and
its section numbers are used below. Check the current state with
`td improvable --all --max-score 100 --limit 500` before relying on an entry.

When you close a lead, move it to the solved table with its commit. When an experiment fails, add
what you tried and the measured result, so nobody repeats it.

## 1. Open leads

On 2026-12-27 `td improvable` listed no function that still differs, apart from 40 marked
`// VIRTUALIZED:`, which only maintainers change. There is no open function lead.

No maintainer item is open. Three earlier ones are closed:

- All 44 annotated functions of Lua `lcode.c` were exact on 2026-12-27.
- The server now returns batches that define a function twice (LNK2005) or remove the last definition
  of one still in use (LNK2019).
- Unneeded `#include` lines were removed from headers (`3fab4a6f4`), then from sources and linkage
  preludes (`2430bb3f7` to `f46870f81`). Some remaining includes look unused but change the generated
  code (section 2.7): before removing one, compare every affected unit and link the full build.

## 2. Dead ends

Measured on this target without a gain. Reopen one only with new evidence.

### 2.1 Compiler and flags

| experiment | result |
|---|---|
| `/Ob1 /Ob3 /Os /O1 /Ot /Oy /Gy /GS- /Zc:inline`, `_ITERATOR_DEBUG_LEVEL` | The current flags are best. |
| `/GL` with `/LTCG` | Worse everywhere. |
| Profile-guided optimization as the cause of mixed inlining | No evidence: the linker's COFF group record (debug type 13, RVA 0xdeaf80) has no hot or cold groups (`.text$lp`, `.text$np`, `.text$zy`, `.text$zz`). |
| `/arch`, `/fp`, `/Qvec-` per unit | Worse. Only ClientTrig needs x87 flags. |
| Compiler builds 30040 to 30154, x86 or x64 host | Identical or worse. The pinned 30159 is right. |
| `-std:c++latest`, `-std:c++17`, `_HAS_EXCEPTIONS=0`, `_CONTAINER_DEBUG_LEVEL` | Identical or worse. |
| Inliner switches `/d2inl*`, frame-size switches | No gain. |
| `/d2ReducedOptimizeHugeFunctions`, `/d2ReducedOptimizeThreshold:N` | No change at sensible values. |

### 2.2 Units, inlining and destructors

| experiment | result |
|---|---|
| Definition order in a `.cpp` | No effect. |
| Changing one call site through a definition-level override | Loses at the other sites. |
| Moving units without reading the inline log | Net loss. |
| `~basic_string` as `extern template` per unit | No gain. |
| Out-of-line destructor because one site calls it (`~ITEM_INFO`, `~MessengerMember`) | Large net loss. |
| Repeated `this` and exception-state stores in destructors | One pair per inlined implicit or STL destructor layer under `/EHa`. No source form found in 236 destructors. |
| Other `vector3d` default constructors (empty, zeroing, defaulted with a 3-float one) | Net loss of 452 to 3566 bytes over 14,605 functions. Keep the current one. |

### 2.3 Source forms and searches

| experiment | result |
|---|---|
| Declaration order of locals that live in registers | Identical code. |
| Position of `default:` in simple switches | Identical code. |
| Sweeps of store order, string temporaries or packet zero-initialization | No gain as sweeps. |
| One successful recipe applied across all functions | Zero or one further case each. |
| Broad automated searches over score bands | Thousands of checks for about +0.0001. |
| Padding toward the original's length, or a second error that fixes the size | Below baseline, and never acceptable. |

Older notes also called several classes unreachable: functions at 99.0 to 99.99%, small near
misses, base/index swaps and register-only swaps. Functions from these classes are exact now.
Treat such a verdict as "no form found yet", not as proof.

## 3. Solved leads

These were listed as open or closed without a match. None is listed as differing any more. Read
the commit when you meet a similar difference; it is the latest merge naming the function and may
contain other changes.

| function | earlier obstacle | commit |
|---|---|---|
| fn_21595 `CGameMode::ProcessIncomingPackets` | mixed inline decisions in a 61,880-byte dispatcher | `3c579e7aa` |
| fn_45487 `CGameMode::SendMsg` | base/index order in inlined string copies | `ca32afd06` |
| fn_22208 `CGameMode::ReceiveSkillUse` | shape of single dispatcher arms | `7c4870603` |
| fn_20087 `CRagEffect::OnProcess3` | shape of single dispatcher arms | `454902a3d` |
| fn_21248 `CGameMode::UpdatePetFriendlyWindow` | opposite inline decisions at two helper sites | `63b00290b` |
| fn_17556 `C3dGround15::Build` | integer or float copy of texture coordinates | `7ee3b375e` |
| fn_19761 `CEffectPrim::CEffectPrim` | nested state structure or flat class layout | `928b23d27` |
| fn_18826 `CEZ2STRParticle::RenderScreen` | load order in an unrolled rotation loop | `928b23d27` |
| fn_19980 `CEffectPrim::RenderTwinFacingSquares` | component order of vector additions | `3ffd3980d` |
| fn_06930 `CCloudKillEffect::OnProcess` | load order of the origin | `bf50a5e8c` |
| fn_12344 `UIExchangeWnd::SendMsg` | stack order of an 8-byte local | `68237608f` |
| fn_22596 `CGrannyPc::RenderModel` | operand order of one vector component | `8faf78d90` |
| fn_09727 `FuncDrawWNDChar::Draw` | argument order of one inlined draw call | `c085ed8e0` |
| fn_09590 `UINewSelectCharWnd::OnCreate` | index scaling kept in a loop | `c0f1e8a3f` |
| fn_17201 `UIWindowMgr::HasTitleAtActorCell` | no reaction to the local count | `8300fcc99` |
| fn_21196 `CGameActor::ProcessSkillMessage` | no reaction to the local count | `80a9912b2` |
| fn_23847 `CSession::InitPetActionTable` | no reaction to the local count | `dbccc5884` |
| fn_51693 `IntersectRayBounds`, fn_02019 `Intersects` | recomputed deltas in the third axis block | `edb4ac48f` |
| fn_46108 `CFriggSongEffect::SetupParticle` | two swapped XMM registers | `fa0e43c52` |
| fn_07056 `CMeteorEffect::Open` | whole vectors and local count gave no gain | `f869fbe9f` |
| fn_45459 `CCaneOfEvilEyeEffect::UpdateLights` | whole vectors and local count gave no gain | `6c3280fa1` |
| fn_07039 `CHitLineEffect::Render` | whole vectors and local count gave no gain | `65f9533ce` |
| fn_46193 `CMappillarEffect::InitializeParticle` | whole vectors and local count gave no gain | `add74b741` |
| fn_18903 `CHealSp::OnProcess` | whole vectors and local count gave no gain | `ea75b2afa` |
| fn_05593 `_Hash::_Find_last<std::string>` | the linker keeps the `SimpleStringMgr` copy, where `_Traits_equal` was inlined; its prelude needs the `noinline` instantiation | `fed01fe9c` |

The full experiment log, with scores and variants per function, is in the older guide:
`git show d848af600:BYTEMATCHING.md`.
