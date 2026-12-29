#include "Contents/Jobs/JobId.h"
#include "Client/Session/Session.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <cstddef>
#include <cstdint>

// OFFSET: 0x00E0B320
// FUNCTION: fn_23814
const char* CSession::GetPetTalkName(int job) {
  switch (job) {
  case JT_PORING: {
    return OBFUSCATE_KEY("poring", 0x0F41EBBDA32D1B17ULL).Text();
  }
  case JT_ROCKER: {
    return OBFUSCATE_KEY("rocker", 0xFBD599E117C547C1ULL).Text();
  }
  case JT_DROPS: {
    return OBFUSCATE_KEY("drops", 0x176F138D5DD7F365ULL).Text();
  }
  case JT_POPORING: {
    return OBFUSCATE_KEY("poporing", 0x452FEF0D7FC95565ULL).Text();
  }
  case JT_LUNATIC: {
    return OBFUSCATE_KEY("lunatic", 0x9FED7DA189490D5DULL).Text();
  }
  case JT_PICKY: {
    return OBFUSCATE_KEY("picky", 0x839B27DF8F5967B3ULL).Text();
  }
  case JT_CHONCHON: {
    return OBFUSCATE_KEY("chonchon", 0xF3CB6F7711A71B6DULL).Text();
  }
  case JT_STEEL_CHONCHON: {
    return OBFUSCATE_KEY("steel_chonchon", 0x7941D76335CFA14FULL).Text();
  }
  case JT_HUNTER_FLY: {
    return OBFUSCATE_KEY("hunter_fly", 0x7321C3814F8799E1ULL).Text();
  }
  case JT_DESERT_WOLF_B: {
    return OBFUSCATE_KEY("desert_wolf_babe", 0x7DE349D717D7F123ULL).Text();
  }
  case JT_SPORE: {
    return OBFUSCATE_KEY("spore", 0x0F15B16B5BAFD57FULL).Text();
  }
  case JT_POISON_SPORE: {
    return OBFUSCATE_KEY("poison_spore", 0x793F370985ED674FULL).Text();
  }
  case JT_PECOPECO: {
    return OBFUSCATE_KEY("pecopeco", 0xE55723712993051DULL).Text();
  }
  case JT_SMOKIE: {
    return OBFUSCATE_KEY("smokie", 0x7115D9F973F913C9ULL).Text();
  }
  case JT_YOYO: {
    return OBFUSCATE_KEY("yoyo", 0xCB1D253B7FE1F563ULL).Text();
  }
  case JT_ORK_WARRIOR: {
    return OBFUSCATE_KEY("ork_warrior", 0x6FE153231D879777ULL).Text();
  }
  case JT_MUNAK: {
    return OBFUSCATE_KEY("munak", 0x39A39F87DD5F535BULL).Text();
  }
  case JT_DOKEBI: {
    return OBFUSCATE_KEY("dokebi", 0xEF6D1D893F2B2DC5ULL).Text();
  }
  case JT_SOHEE: {
    return OBFUSCATE_KEY("sohee", 0x234977DDB54BC71DULL).Text();
  }
  case JT_ISIS: {
    return OBFUSCATE_KEY("isis", 0xA12DAB392545D72FULL).Text();
  }
  case JT_PETIT: {
    return OBFUSCATE_KEY("petit", 0x6BA1C1132F033B75ULL).Text();
  }
  case JT_DEVIRUCHI: {
    return OBFUSCATE_KEY("deviruchi", 0x2FEB8739E5975BD1ULL).Text();
  }
  case JT_BAPHOMET_: {
    return OBFUSCATE_KEY("baphomet_j", 0x33133B977BCD03CDULL).Text();
  }
  case JT_SAVAGE_BABE: {
    return OBFUSCATE_KEY("savage_babe", 0x8D1D0FF1AF2B13F7ULL).Text();
  }
  case JT_BON_GUN: {
    return OBFUSCATE_KEY("bon_gun", 0xB39FA7917BCFBB8DULL).Text();
  }
  case JT_ECLIPSE_P: {
    return OBFUSCATE_KEY("ECLIPSE_P", 0x2DCB7567394DC1ABULL).Text();
  }
  case JT_ZHERLTHSH: {
    return OBFUSCATE_KEY("zherlthsh", 0x4F637DC51307B759ULL).Text();
  }
  case JT_ALICE: {
    return OBFUSCATE_KEY("alice", 0xE52DF30DCBAF7125ULL).Text();
  }
  case JT_EVENT_RICECAKE: {
    return OBFUSCATE_KEY("event_ricecake", 0xCFF3899D95AF355FULL).Text();
  }
  case JT_GOBLINE_XMAS: {
    return OBFUSCATE_KEY("gobline_xmas", 0x9171997D6963C9F7ULL).Text();
  }
  case JT_CHUNG_E:
  case JT_CHUNG_E_: {
    return OBFUSCATE_KEY("CHUNG_E", 0x4F99DF03C3EF31B7ULL).Text();
  }
  case JT_P_CHUNG_E: {
    return OBFUSCATE_KEY("P_CHUNG_E", 0x9949BFD527532943ULL).Text();
  }
  case JT_GOBLIN_1: {
    return OBFUSCATE_KEY("goblin_1", 0xCD8F077123FB7D6FULL).Text();
  }
  case JT_GOBLIN_2: {
    return OBFUSCATE_KEY("goblin_2", 0x13E33FA1A591AB67ULL).Text();
  }
  case JT_GOBLIN_4: {
    return OBFUSCATE_KEY("goblin_4", 0x17A9E5BF39AD4737ULL).Text();
  }
  case JT_DELETER_: {
    return OBFUSCATE_KEY("deleter_", 0x03772763F96D9DA5ULL).Text();
  }
  case JT_DIABOLIC: {
    return OBFUSCATE_KEY("diabolic", 0x0B7109397F6B1387ULL).Text();
  }
  case JT_WANDER_MAN: {
    return OBFUSCATE_KEY("wander_man", 0x23BBD58F8B5FF5C9ULL).Text();
  }
  case JT_BACSOJIN_: {
    return OBFUSCATE_KEY("BACSOJIN_", 0xC517FB932D95BB6DULL).Text();
  }
  case JT_CIVIL_SERVANT: {
    return OBFUSCATE_KEY("CIVIL_SERVANT", 0x75ADC57D87EFBD8FULL).Text();
  }
  case JT_LEAF_CAT: {
    return OBFUSCATE_KEY("LEAF_CAT", 0x2BAD156DE3E1F9D9ULL).Text();
  }
  case JT_LOLI_RURI: {
    return OBFUSCATE_KEY("LOLI_RURI", 0xF161095D0DE18F95ULL).Text();
  }
  case JT_MARIONETTE: {
    return OBFUSCATE_KEY("MARIONETTE", 0xEDC74F6D13DF71EFULL).Text();
  }
  case JT_SHINOBI: {
    return OBFUSCATE_KEY("SHINOBI", 0x758F1D0B4F7705B9ULL).Text();
  }
  case JT_WHISPER: {
    return OBFUSCATE_KEY("WHISPER", 0x891B232D09451965ULL).Text();
  }
  case JT_DULLAHAN: {
    return OBFUSCATE_KEY("DULLAHAN", 0x637B959D55771F69ULL).Text();
  }
  case JT_GOBLIN_LEADER: {
    return OBFUSCATE_KEY("GOBLIN_LEADER", 0xD1413DBB01CD8B51ULL).Text();
  }
  case JT_GOLEM: {
    return OBFUSCATE_KEY("GOLEM", 0xB7FD8F670FC7B96BULL).Text();
  }
  case JT_IMP: {
    return OBFUSCATE_KEY("IMP", 0xE7978FB5A94DD7FDULL).Text();
  }
  case JT_INCUBUS: {
    return OBFUSCATE_KEY("INCUBUS", 0x4941FD9F21BBB9FDULL).Text();
  }
  case JT_MEDUSA: {
    return OBFUSCATE_KEY("MEDUSA", 0x35E5656B5DEDCD75ULL).Text();
  }
  case JT_MIYABI_NINGYO: {
    return OBFUSCATE_KEY("MIYABI_NINGYO", 0x2F8B0F37118D157FULL).Text();
  }
  case JT_NIGHTMARE_TERROR: {
    return OBFUSCATE_KEY("NIGHTMARE_TERROR", 0xAD075B8DB599F1CDULL).Text();
  }
  case JT_STONE_SHOOTER: {
    return OBFUSCATE_KEY("STONE_SHOOTER", 0x2FE993D1DDE1F197ULL).Text();
  }
  case JT_SUCCUBUS: {
    return OBFUSCATE_KEY("SUCCUBUS", 0x39FF7FB50DEB998FULL).Text();
  }
  case JT_WICKED_NYMPH: {
    return OBFUSCATE_KEY("WICKED_NYMPH", 0x83EFBFBB37EDBDBDULL).Text();
  }
  case JT_J_TAINI: {
    return OBFUSCATE_KEY("J_TAINI", 0xBF2B4B31397FF5A7ULL).Text();
  }
  case JT_XMAS_LUNATIC: {
    return OBFUSCATE_KEY("XMAS_LUNATIC", 0xDD3913D5D7F97BE1ULL).Text();
  }
  case JT_TIKBALANG: {
    return OBFUSCATE_KEY("TIKBALANG", 0x050505679903579BULL).Text();
  }
  case JT_MARIN: {
    return OBFUSCATE_KEY("MARIN", 0xF14F79170939C7F1ULL).Text();
  }
  case JT_DOMOVOI: {
    return OBFUSCATE_KEY("DOMOVOI", 0xA5FD29D7AB6DC59FULL).Text();
  }
  case JT_LITTLE_PORING: {
    return OBFUSCATE_KEY("LITTLE_PORING", 0xD97D5DBDBB2F2709ULL).Text();
  }
  case JT_MALE_PORING: {
    return OBFUSCATE_KEY("male_poring", 0xED796785D1DF137FULL).Text();
  }
  case JT_FEMALE_PORING: {
    return OBFUSCATE_KEY("female_poring", 0x9B0F234DEFDF7593ULL).Text();
  }
  case JT_BLUE_UNICORN: {
    return OBFUSCATE_KEY("BLUE_UNICORN", 0xD98F5345098D630DULL).Text();
  }
  case JT_MASTERING: {
    return OBFUSCATE_KEY("mastering", 0x7F2DFFC1ABE91F2BULL).Text();
  }
  case JT_SAVAGE: {
    return OBFUSCATE_KEY("savage", 0xFD69A9B3F311818DULL).Text();
  }
  case JT_GRAND_PECO: {
    return OBFUSCATE_KEY("grand_peco", 0x4B755DB19953E311ULL).Text();
  }
  case JT_HIGH_ORC: {
    return OBFUSCATE_KEY("high_orc", 0xBD2BA1C11B01E73BULL).Text();
  }
  case JT_LITTLE_ISIS: {
    return OBFUSCATE_KEY("LITTLE_ISIS", 0xED15938D333D2DB9ULL).Text();
  }
  case JT_ANGELING: {
    return OBFUSCATE_KEY("angeling", 0xC9712D676B5B3943ULL).Text();
  }
  case JT_DR_EGGRING: {
    return OBFUSCATE_KEY("dr_eggring", 0x9569C9C7E70909AFULL).Text();
  }
  case JT_CHOCO: {
    return OBFUSCATE_KEY("choco", 0xB19D1FA9116F39D3ULL).Text();
  }
  case JT_AM_MUT: {
    return OBFUSCATE_KEY("am_mut", 0x4191BB5531FD3999ULL).Text();
  }
  case JT_HYEGUN: {
    return OBFUSCATE_KEY("hyegun", 0xF715514F5961B75BULL).Text();
  }
  case JT_DR_LUNATIC: {
    return OBFUSCATE_KEY("dr_lunatic", 0xD9452D81E5CD99C1ULL).Text();
  }
  case JT_NINE_TAIL: {
    return OBFUSCATE_KEY("nine_tail", 0xADADEB4DF7813B55ULL).Text();
  }
  case JT_CAT_O_NINE_TAIL: {
    return OBFUSCATE_KEY("cat_o_nine_tail", 0xB195637DAFCB0D59ULL).Text();
  }
  case JT_DIABOLIC2: {
    return OBFUSCATE_KEY("diabolic2", 0xD7A749EB27D5BF6DULL).Text();
  }
  case JT_DELETER_2: {
    return OBFUSCATE_KEY("deleter_2", 0x659975C121557D3DULL).Text();
  }
  case JT_TEDDY_BEAR: {
    return OBFUSCATE_KEY("teddy_bear", 0xBFF5C517A1A77F59ULL).Text();
  }
  case JT_GREMLIN: {
    return OBFUSCATE_KEY("gremlin", 0xAD6153019F93A527ULL).Text();
  }
  case JT_SCATLETON: {
    return OBFUSCATE_KEY("scatleton", 0x85E1F5A7A5755B7FULL).Text();
  }
  case JT_MUMMY: {
    return OBFUSCATE_KEY("mummy", 0x0F61499B4973EB5DULL).Text();
  }
  case JT_WILOW: {
    return OBFUSCATE_KEY("wilow", 0xB127A19D775BF751ULL).Text();
  }
  case JT_ROWEEN: {
    return OBFUSCATE_KEY("roween", 0xA31F69E7EFED01C9ULL).Text();
  }
  case JT_HODREMLIN: {
    return OBFUSCATE_KEY("hodremlin", 0xB7A96F8701BB4B6BULL).Text();
  }
  case JT_METALLER: {
    return OBFUSCATE_KEY("metaller", 0x3789496BE3E1D141ULL).Text();
  }
  case JT_ANCIENT_MUMMY: {
    return OBFUSCATE_KEY("ancient_mummy", 0x0F97E779A933D917ULL).Text();
  }
  case JT_XM_TEDDY_BEAR: {
    return OBFUSCATE_KEY("xm_teddy_bear", 0xD1056FF94D4D2773ULL).Text();
  }
  case JT_SWEETS_DROPS: {
    return OBFUSCATE_KEY("sweets_drops", 0x4331A17F33095FEBULL).Text();
  }
  case JT_MOONLIGHT: {
    return OBFUSCATE_KEY("moonlight", 0x454D31872BB3EDCBULL).Text();
  }
  case JT_PHREEONI: {
    return OBFUSCATE_KEY("phreeoni", 0x81F58DED5D470D01ULL).Text();
  }
  case JT_SKELION: {
    return OBFUSCATE_KEY("skelion", 0x5DE7712FAB613F75ULL).Text();
  }
  case JT_POURING: {
    return OBFUSCATE_KEY("pouring", 0x41CFCB831F6B6B91ULL).Text();
  }
  case JT_MOONLIGHT2: {
    return OBFUSCATE_KEY("moonlight", 0x49D33529F1556333ULL).Text();
  }
  case JT_PHREEONI2: {
    return OBFUSCATE_KEY("phreeoni", 0x792FFD1325418FB5ULL).Text();
  }
  case JT_BACSOJIN2: {
    return OBFUSCATE_KEY("bacsojin2", 0xF15F8785CDE369BFULL).Text();
  }
  case JT_ORK_HERO2: {
    return OBFUSCATE_KEY("ORK_HERO2", 0xE33F2FF779878559ULL).Text();
  }
  case JT_ALIZA: {
    return OBFUSCATE_KEY("ALIZA", 0x1767DDE18D779D8BULL).Text();
  }
  case JT_ALICEL: {
    return OBFUSCATE_KEY("ALICEL", 0xC1BB8111EDD183E1ULL).Text();
  }
  case JT_ALIOT: {
    return OBFUSCATE_KEY("ALIOT", 0xC5B1BBCD9BC9C997ULL).Text();
  }
  case JT_NIGHTMARE_TERROR_MJ:
  case JT_NIGHTMARE_TERROR_H: {
    return OBFUSCATE_KEY("nightmare_terror_mj", 0x01CB4F1DF9D3F931ULL).Text();
  }
  case JT_WANDER_MAN_H: {
    return OBFUSCATE_KEY("wander_man_mj", 0x0B8745519B1F95D7ULL).Text();
  }
  case JT_GLOOMUNDERNIGHT2: {
    return OBFUSCATE_KEY("gloomundernight2", 0xC70319B5EB61598FULL).Text();
  }
  case JT_EP17_2_CHILD_ADMIN1: {
    return OBFUSCATE_KEY("child_admin_b", 0x271B45771F83DD9FULL).Text();
  }
  case JT_EP17_2_CHILD_ADMIN2: {
    return OBFUSCATE_KEY("child_admin_a", 0x8783C33941E15117ULL).Text();
  }
  case JT_WANDERING_DUCK: {
    return OBFUSCATE_KEY("WANDERING_DUCK", 0xD5A78DB38D8DAFABULL).Text();
  }
  case JT_KIEL_D_01_2: {
    return OBFUSCATE_KEY("pet_kiel", 0x0399459DAF454F0FULL).Text();
  }
  case JT_CAPOO_COLLABO_TW: {
    return OBFUSCATE_KEY("capoo_tw", 0xFFABE3D5D1BBEF73ULL).Text();
  }
  case JT_DESERT_WOLF: {
    return OBFUSCATE_KEY("DESERT_WOLF", 0xA597A7E7492B39D5ULL).Text();
  }
  case JT_DARK_PRIEST: {
    return OBFUSCATE_KEY("DARK_PRIEST", 0x51BB39B763BBBD8DULL).Text();
  }
  case JT_FIRE_GOLEM: {
    return OBFUSCATE_KEY("FIRE_GOLEM", 0x87E3D1C50D572DEFULL).Text();
  }
  case JT_ILL_BAPHOMET_J: {
    return OBFUSCATE_KEY("ILL_BAPHOMET_J", 0x3FA3AFA7035DE3FFULL).Text();
  }
  case JT_BAPHOMET2: {
    return OBFUSCATE_KEY("BAPHOMET2", 0xDB27CB557D038759ULL).Text();
  }
  case JT_DARK_ILLUSION2: {
    return OBFUSCATE_KEY("DARK_ILLUSION2", 0x7D5D0F110B6B8371ULL).Text();
  }
  case JT_WILD_ROSE3: {
    return OBFUSCATE_KEY("WILD_ROSE3", 0x114901C7E37F6D49ULL).Text();
  }
  case JT_BLUEMOON_LOLI_RURI2: {
    return OBFUSCATE_KEY("BLUEMOON_LOLI_RURI2", 0xDF8117FF49CFF551ULL).Text();
  }
  case JT_FARMILIAR2: {
    return OBFUSCATE_KEY("FARMILIAR2", 0xADC51BF9C98B413DULL).Text();
  }
  case JT_FARMILIAR: {
    return OBFUSCATE_KEY("FARMILIAR", 0x674D9F3975573D41ULL).Text();
  }
  case JT_CWHITEKNIGHT: {
    return OBFUSCATE_KEY("CWHITEKNIGHT", 0x6BDF334F2BFDAD51ULL).Text();
  }
  case JT_KNIGHT_OF_ABYSS2: {
    return OBFUSCATE_KEY("KNIGHT_OF_ABYSS2", 0x136F2F9915D1DBCFULL).Text();
  }
  case JT_GH_WHITEKNIGHT: {
    return OBFUSCATE_KEY("GH_WHITEKNIGHT", 0x0B23D10F2F49D72BULL).Text();
  }
  case JT_EDDGA3: {
    return OBFUSCATE_KEY("EDDGA3", 0xB3E307A5F753D5E3ULL).Text();
  }
  case JT_PITAYA_R_PET: {
    return OBFUSCATE_KEY("PITAYA_R_PET", 0x192D654D29337BE5ULL).Text();
  }
  case JT_LARVA_VIOLET: {
    return OBFUSCATE_KEY("LARVA_VIOLET", 0xB7AFBD2FD9FD7501ULL).Text();
  }
  case JT_EP20_COPO: {
    return OBFUSCATE_KEY("ep20_copo", 0x79E915E9AF6F55DDULL).Text();
  }
  case JT_EP20_ICEWIND1: {
    return OBFUSCATE_KEY("ep20_icewind1", 0x6B3301E1A3079125ULL).Text();
  }
  case JT_EP20_ICEWIND2: {
    return OBFUSCATE_KEY("ep20_icewind2", 0x2F2701A7E56D3D89ULL).Text();
  }
  case JT_DARK_LORD2: {
    return OBFUSCATE_KEY("DARK_LORD2", 0xC39FB559A17D3963ULL).Text();
  }
  case JT_PITAYA_B_PET: {
    return OBFUSCATE_KEY("PITAYA_B_PET", 0x71B7691737C5A1AFULL).Text();
  }
  case JT_HOSANGTO_PET: {
    return OBFUSCATE_KEY("HOSANGTO_PET", 0x07112F85A39F4FABULL).Text();
  }
  case JT_USAGI_PET: {
    return OBFUSCATE_KEY("Usagi_PET", 0x45E3F103CBB5F157ULL).Text();
  }
  case JT_PISKE_PET: {
    return OBFUSCATE_KEY("Piske_PET", 0x936F3D2FFDFD87F5ULL).Text();
  }
  case JT_VR_CHAO: {
    return OBFUSCATE_KEY("VR_CHAO", 0x2D33791F67AD47DFULL).Text();
  }
  case JT_EP21_ICESEAHORSE: {
    return OBFUSCATE_KEY("ep21_iceseahorse", 0xA7471985F93F9BDFULL).Text();
  }
  case JT_CLB_SS_FC: {
    return OBFUSCATE_KEY("CLB_SS_FC", 0x5FFD7FABB5D1EF57ULL).Text();
  }
  case JT_CLB_SS_TZ: {
    return OBFUSCATE_KEY("CLB_SS_TZ", 0xD3E5516F89F161D1ULL).Text();
  }
  case JT_HORNET: {
    return OBFUSCATE_KEY("Hornet", 0xF535E561137F138DULL).Text();
  }
  case JT_GIANT_HONET2: {
    return OBFUSCATE_KEY("GIANT_HONET", 0x899D11BB83695B0DULL).Text();
  }
  case JT_MISTRESS3: {
    return OBFUSCATE_KEY("MISTRESS2", 0x2B8725D7E95325F5ULL).Text();
  }
  case JT_CLOCK: {
    return OBFUSCATE_KEY("Clock", 0x7989830DE73B9DBDULL).Text();
  }
  case JT_C_TOWER_MANAGER2: {
    return OBFUSCATE_KEY("C_Tower_Manager", 0xBDADDD87C5A50B6BULL).Text();
  }
  case JT_SKEGGIOLD: {
    return OBFUSCATE_KEY("SKEGGIOLD", 0xC7FB6DF18577D34BULL).Text();
  }
  case JT_ANGELGOLT3: {
    return OBFUSCATE_KEY("ANGELGOLT", 0xBD3F430159B551FDULL).Text();
  }
  case JT_DOUGHKUN: {
    return OBFUSCATE_KEY("DOUGHKUN", 0x2B477F9B5B39B301ULL).Text();
  }
  case JT_FUMI_HAUSU: {
    return OBFUSCATE_KEY("FUMI_HAUSU", 0x5B832361BDA77197ULL).Text();
  }
  case JT_TIMEHOLDER3: {
    return OBFUSCATE_KEY("TIMEHOLDER2", 0x0DF5B33D9F21EB79ULL).Text();
  }
  default: {
    return OBFUSCATE_KEY("poring", 0x01E7898D9D235DDFULL).Text();
  }
  }
}

#include "Contents/Pet/PetEnums.h"
// OFFSET: 0x00E0AD10
// FUNCTION: fn_23805
const char* CSession::GetPetTalkActionName(int action) {
  switch (action) {
  case PM_FEEDING:
    return "feeding";
  case PM_HUNTING:
    return "hunting";
  case PM_DANGER:
    return "danger";
  case PM_DEAD:
    return "dead";
  case PM_NORMAL:
    return "stand";
  case PM_CONNENCT:
    return "connect";
  case PM_LEVELUP:
    return "levelup";
  case PM_PERFORMANCE1:
    return "perfor_1";
  case PM_PERFORMANCE2:
    return "perfor_2";
  case PM_PERFORMANCE3:
    return "perfor_3";
  case PM_PERFORMANCE_S:
    return "perfor_s";
  default:
    return "normal";
  }
}
