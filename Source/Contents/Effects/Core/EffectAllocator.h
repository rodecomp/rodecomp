#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTALLOCATOR_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_CORE_EFFECTALLOCATOR_H

#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Particles/CharacterParticleBundle.h"
#include "Contents/Effects/Skills/GravityControlEffect.h"
#include "Contents/Effects/Skills/SkillEffects.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Skills/AMachineEffect.h"
#include "Contents/Effects/Skills/AcidifiedThrow.h"
#include "Contents/Effects/Particles/AnimatedEmitterEffect.h"
#include "Contents/Effects/Skills/AstralStrikeEffect.h"
#include "Contents/Effects/Skills/AxeBoomerang.h"
#include "Contents/Effects/Skills/BezierArcThrowEffect.h"
#include "Contents/Effects/Skills/BindTrapEffect.h"
#include "Contents/Effects/Skills/BlastForge.h"
#include "Contents/Effects/Skills/CaneOfEvilEyeEffect.h"
#include "Contents/Effects/Skills/CartCannon.h"
#include "Contents/Effects/Core/CellRangeEffect.h"
#include "Contents/Effects/Core/ChangeSizeEffect.h"
#include "Contents/Effects/Skills/ChargingPierceEffect.h"
#include "Contents/Effects/Skills/CherryBlossomEffect.h"
#include "Contents/Effects/Skills/ClimaxEffect.h"
#include "Contents/Effects/Skills/CloudEffect.h"
#include "Contents/Effects/Skills/CloudKillEffect.h"
#include "Contents/Effects/Skills/CommonFloorEffect.h"
#include "Contents/Effects/Skills/Competentia.h"
#include "Contents/Effects/Skills/CresciveBolt.h"
#include "Contents/Effects/Particles/EZ2STREffect.h"
#include "Contents/Effects/Particles/EZ2STREffectEx.h"
#include "Contents/Effects/Particles/EmitterEffect.h"
#include "Contents/Effects/Skills/EnergyOrbEffect.h"
#include "Contents/Effects/Skills/EvilLandEffect.h"
#include "Contents/Effects/Skills/EvilsPawEffect.h"
#include "Contents/Effects/Skills/FriggSongEffect.h"
#include "Contents/Effects/Skills/FuumaShouakuEffect.h"
#include "Contents/Effects/Skills/HealEffect.h"
#include "Contents/Effects/Skills/JupitelThunderStormEffect.h"
#include "Contents/Effects/Skills/Level150Effect.h"
#include "Contents/Effects/Skills/Level99Effect.h"
#include "Contents/Effects/Skills/Level99Orb1Effect.h"
#include "Contents/Effects/Skills/Level99Orb2Effect.h"
#include "Contents/Effects/Skills/LightSphereEffect.h"
#include "Contents/Effects/Skills/MagicFloorEffect.h"
#include "Contents/Effects/Skills/MapChainEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Effects/Skills/NyanggrassEffect.h"
#include "Contents/Effects/Skills/PowderingEffect.h"
#include "Contents/Effects/Skills/RectUpEffect.h"
#include "Contents/Effects/Skills/RotateItemEffect.h"
#include "Contents/Effects/Skills/RotateLineEffect.h"
#include "Contents/Effects/Skills/ScatterEffect.h"
#include "Contents/Effects/Skills/ShadowExceedEffect.h"
#include "Contents/Effects/Core/ShowEffect.h"
#include "Contents/Effects/Skills/SmokeEffect.h"
#include "Contents/Effects/Skills/SoulCollectEffect.h"
#include "Contents/Effects/Skills/SoulUnityEffect.h"
#include "Contents/Effects/Particles/SpriteEffect.h"
#include "Contents/Effects/Core/SquareRangeEffect.h"
#include "Contents/Effects/Skills/StarEmperorEffect.h"
#include "Contents/Effects/Skills/StormCannonEffect.h"
#include "Contents/Effects/Skills/StormKickEffect.h"
#include "Contents/Effects/Skills/SunStanceEffect.h"
#include "Contents/Effects/Skills/TalismanMarkEffect.h"
#include "Contents/Effects/Skills/TetraBallEffect.h"
#include "Contents/Effects/Skills/ThrowEffects.h"
#include "Contents/Effects/Skills/TriangleShotArrow.h"
#include "Contents/Effects/Skills/ViolentQuakeEffect.h"
#include "Contents/Effects/Skills/WindEffect.h"

namespace {

template <class T>
struct CEffectAllocator : CAllocator {
  using EffectType = T;

  CEffectAllocator();
  // INLINED
  ~CEffectAllocator() override {}
  CEffect* Create() override;
};

template <>
CEffect* CEffectAllocator<CThunderingOrb>::Create();

template <>
CEffect* CEffectAllocator<CWindBomb>::Create();

template <>
CEffect* CEffectAllocator<CGravityControlEffect>::Create();

template <>
CEffect* CEffectAllocator<CMeteorEffect>::Create();

template <>
CEffect* CEffectAllocator<CShadowExceedNew>::Create();

template <>
CEffect* CEffectAllocator<CSprArrowEffect>::Create();

template <>
CEffect* CEffectAllocator<CChopChopClawMarks>::Create();

template <>
CEffect* CEffectAllocator<CAnimatedEmitterEffect>::Create();

template <>
CEffect* CEffectAllocator<CAMachineEffect>::Create();

template <>
CEffect* CEffectAllocator<CAcidifiedThrow>::Create();

template <>
CEffect* CEffectAllocator<CAstralStrikeEffect>::Create();

template <>
CEffect* CEffectAllocator<CAxeBoomerang>::Create();

template <>
CEffect* CEffectAllocator<CBindTrapEffect>::Create();

template <>
CEffect* CEffectAllocator<CBlastForge>::Create();

template <>
CEffect* CEffectAllocator<CCaneOfEvilEyeEffect>::Create();

template <>
CEffect* CEffectAllocator<CCartCannon>::Create();

template <>
CEffect* CEffectAllocator<CCellRangeEffect>::Create();

template <>
CEffect* CEffectAllocator<CChangeSizeEffect>::Create();

template <>
CEffect* CEffectAllocator<CChargingPierceEffect>::Create();

template <>
CEffect* CEffectAllocator<CChargingPierceNewEffect>::Create();

template <>
CEffect* CEffectAllocator<CCherryBlossomEffect>::Create();

template <>
CEffect* CEffectAllocator<CClimaxEffect>::Create();

template <>
CEffect* CEffectAllocator<CCloud>::Create();

template <>
CEffect* CEffectAllocator<CCloudKillEffect>::Create();

template <>
CEffect* CEffectAllocator<CCommonFloorEffect>::Create();

template <>
CEffect* CEffectAllocator<CCompetentia>::Create();

template <>
CEffect* CEffectAllocator<CCresciveBolt>::Create();

template <>
CEffect* CEffectAllocator<CCrimsonArrowEffect>::Create();

template <>
CEffect* CEffectAllocator<CCurseOfCubeEffect>::Create();

template <>
CEffect* CEffectAllocator<CCylinderEffect>::Create();

template <>
CEffect* CEffectAllocator<CDancingKnifeEffect>::Create();

template <>
CEffect* CEffectAllocator<CEZ2STREffect>::Create();

template <>
CEffect* CEffectAllocator<CEZ2STREffectEx>::Create();

template <>
CEffect* CEffectAllocator<CEmitterEffect>::Create();

template <>
CEffect* CEffectAllocator<CEnergyOrbEffect>::Create();

template <>
CEffect* CEffectAllocator<CEternalSlashAttackEffect>::Create();

template <>
CEffect* CEffectAllocator<CEternalSlashCountEffect>::Create();

template <>
CEffect* CEffectAllocator<CEvilLandEffect>::Create();

template <>
CEffect* CEffectAllocator<CEvilsPawEffect>::Create();

template <>
CEffect* CEffectAllocator<CFallenAngelEffect>::Create();

template <>
CEffect* CEffectAllocator<CFloralFlareRoad>::Create();

template <>
CEffect* CEffectAllocator<CFootprintEffect>::Create();

template <>
CEffect* CEffectAllocator<CFootprintStrEffect>::Create();

template <>
CEffect* CEffectAllocator<CFriggSongEffect>::Create();

template <>
CEffect* CEffectAllocator<CFromTheAbyssEffect>::Create();

template <>
CEffect* CEffectAllocator<CFullScreenEffect>::Create();

template <>
CEffect* CEffectAllocator<CFuumaShouakuEffect>::Create();

template <>
CEffect* CEffectAllocator<CGaleStorm>::Create();

template <>
CEffect* CEffectAllocator<CHawkVumerangEffect>::Create();

template <>
CEffect* CEffectAllocator<CHealEffect>::Create();

template <>
CEffect* CEffectAllocator<CItemDropEffect>::Create();

template <>
CEffect* CEffectAllocator<CJupitelThunderHit>::Create();

template <>
CEffect* CEffectAllocator<CJupitelThunderStormEffect>::Create();

template <>
CEffect* CEffectAllocator<CLevel150Effect>::Create();

template <>
CEffect* CEffectAllocator<CLevel150SubEffect>::Create();

template <>
CEffect* CEffectAllocator<CLevel99Effect>::Create();

template <>
CEffect* CEffectAllocator<CLevel99Orb1Effect>::Create();

template <>
CEffect* CEffectAllocator<CLevel99Orb2Effect>::Create();

template <>
CEffect* CEffectAllocator<CLightSphereEffect>::Create();

template <>
CEffect* CEffectAllocator<CMagicFloorEffect>::Create();

template <>
CEffect* CEffectAllocator<CMapChainEffect>::Create();

template <>
CEffect* CEffectAllocator<CNewCloudKillEffect>::Create();

template <>
CEffect* CEffectAllocator<CNyanggrassEffect>::Create();

template <>
CEffect* CEffectAllocator<CPetitioEffect>::Create();

template <>
CEffect* CEffectAllocator<CPneumaticusProcellaEffect>::Create();

template <>
CEffect* CEffectAllocator<CPowderingEffect>::Create();

template <>
CEffect* CEffectAllocator<CRandomHitEffect>::Create();

template <>
CEffect* CEffectAllocator<CRandomOptEffect>::Create();

template <>
CEffect* CEffectAllocator<CRectUpEffect>::Create();

template <>
CEffect* CEffectAllocator<CRichsCoinEffect>::Create();

template <>
CEffect* CEffectAllocator<CRootTwistEffect>::Create();

template <>
CEffect* CEffectAllocator<CRotateItemEffect>::Create();

template <>
CEffect* CEffectAllocator<CRotateLineEffect>::Create();

template <>
CEffect* CEffectAllocator<CSavageImpactEffect>::Create();

template <>
CEffect* CEffectAllocator<CScatterEffect>::Create();

template <>
CEffect* CEffectAllocator<CServantWeaponEffect>::Create();

template <>
CEffect* CEffectAllocator<CServantWeaponNewEffect>::Create();

template <>
CEffect* CEffectAllocator<CSevereRainStorm>::Create();

template <>
CEffect* CEffectAllocator<CShadowExceed>::Create();

template <>
CEffect* CEffectAllocator<CShowEffect>::Create();

template <>
CEffect* CEffectAllocator<CSmokeEffect>::Create();

template <>
CEffect* CEffectAllocator<CSoulCollectEffect>::Create();

template <>
CEffect* CEffectAllocator<CSoulUnityEffect>::Create();

template <>
CEffect* CEffectAllocator<CSpriteEffect>::Create();

template <>
CEffect* CEffectAllocator<CSpriteMableEffect>::Create();

template <>
CEffect* CEffectAllocator<CSquareRangeEffect>::Create();

template <>
CEffect* CEffectAllocator<CStarEmperorEffect>::Create();

template <>
CEffect* CEffectAllocator<CStemSpearEffect>::Create();

template <>
CEffect* CEffectAllocator<CStormCannonEffect>::Create();

template <>
CEffect* CEffectAllocator<CStormKickEffect>::Create();

template <>
CEffect* CEffectAllocator<CSunStanceEffect>::Create();

template <>
CEffect* CEffectAllocator<CSvgSpiritEffect>::Create();

template <>
CEffect* CEffectAllocator<CTalismanMarkEffect>::Create();

template <>
CEffect* CEffectAllocator<CTetraBallEffect>::Create();

template <>
CEffect* CEffectAllocator<CThrowItemEffect>::Create();

template <>
CEffect* CEffectAllocator<CTriangleShotArrow>::Create();

template <>
CEffect* CEffectAllocator<CTunaPartyEffect>::Create();

template <>
CEffect* CEffectAllocator<CViolentQuakeEffect>::Create();

template <>
CEffect* CEffectAllocator<CWarningPlaneEffect>::Create();

template <>
CEffect* CEffectAllocator<CWindEffect>::Create();

template <>
CEffect* CEffectAllocator<EffectResourceSwitcher>::Create();

}

#endif
