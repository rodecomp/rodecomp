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
    return OBFUSCATE_ARRAY("poring", 0x0F41EBBDA32D1B17ULL, char).Text();
  }
  case JT_ROCKER: {
    return OBFUSCATE_ARRAY("rocker", 0xFBD599E117C547C1ULL, char).Text();
  }
  case JT_DROPS: {
    return OBFUSCATE_ARRAY("drops", 0x176F138D5DD7F365ULL, char).Text();
  }
  case JT_POPORING: {
    return OBFUSCATE_ARRAY("poporing", 0x452FEF0D7FC95565ULL, char).Text();
  }
  case JT_LUNATIC: {
    return OBFUSCATE_ARRAY("lunatic", 0x9FED7DA189490D5DULL, char).Text();
  }
  case JT_PICKY: {
    return OBFUSCATE_ARRAY("picky", 0x839B27DF8F5967B3ULL, char).Text();
  }
  case JT_CHONCHON: {
    return OBFUSCATE_ARRAY("chonchon", 0xF3CB6F7711A71B6DULL, char).Text();
  }
  case JT_STEEL_CHONCHON: {
    return OBFUSCATE_ARRAY("steel_chonchon", 0x7941D76335CFA14FULL, char).Text();
  }
  case JT_HUNTER_FLY: {
    return OBFUSCATE_ARRAY("hunter_fly", 0x7321C3814F8799E1ULL, char).Text();
  }
  case JT_DESERT_WOLF_B: {
    return OBFUSCATE_ARRAY("desert_wolf_babe", 0x7DE349D717D7F123ULL, char).Text();
  }
  case JT_SPORE: {
    return OBFUSCATE_ARRAY("spore", 0x0F15B16B5BAFD57FULL, char).Text();
  }
  case JT_POISON_SPORE: {
    return OBFUSCATE_ARRAY("poison_spore", 0x793F370985ED674FULL, char).Text();
  }
  case JT_PECOPECO: {
    return OBFUSCATE_ARRAY("pecopeco", 0xE55723712993051DULL, char).Text();
  }
  case JT_SMOKIE: {
    return OBFUSCATE_ARRAY("smokie", 0x7115D9F973F913C9ULL, char).Text();
  }
  case JT_YOYO: {
    return OBFUSCATE_ARRAY("yoyo", 0xCB1D253B7FE1F563ULL, char).Text();
  }
  case JT_ORK_WARRIOR: {
    return OBFUSCATE_ARRAY("ork_warrior", 0x6FE153231D879777ULL, char).Text();
  }
  case JT_MUNAK: {
    return OBFUSCATE_ARRAY("munak", 0x39A39F87DD5F535BULL, char).Text();
  }
  case JT_DOKEBI: {
    return OBFUSCATE_ARRAY("dokebi", 0xEF6D1D893F2B2DC5ULL, char).Text();
  }
  case JT_SOHEE: {
    return OBFUSCATE_ARRAY("sohee", 0x234977DDB54BC71DULL, char).Text();
  }
  case JT_ISIS: {
    return OBFUSCATE_ARRAY("isis", 0xA12DAB392545D72FULL, char).Text();
  }
  case JT_PETIT: {
    return OBFUSCATE_ARRAY("petit", 0x6BA1C1132F033B75ULL, char).Text();
  }
  case JT_DEVIRUCHI: {
    return OBFUSCATE_ARRAY("deviruchi", 0x2FEB8739E5975BD1ULL, char).Text();
  }
  case JT_BAPHOMET_: {
    return OBFUSCATE_ARRAY("baphomet_j", 0x33133B977BCD03CDULL, char).Text();
  }
  case JT_SAVAGE_BABE: {
    return OBFUSCATE_ARRAY("savage_babe", 0x8D1D0FF1AF2B13F7ULL, char).Text();
  }
  case JT_BON_GUN: {
    return OBFUSCATE_ARRAY("bon_gun", 0xB39FA7917BCFBB8DULL, char).Text();
  }
  case JT_ECLIPSE_P: {
    return OBFUSCATE_ARRAY("ECLIPSE_P", 0x2DCB7567394DC1ABULL, char).Text();
  }
  case JT_ZHERLTHSH: {
    return OBFUSCATE_ARRAY("zherlthsh", 0x4F637DC51307B759ULL, char).Text();
  }
  case JT_ALICE: {
    return OBFUSCATE_ARRAY("alice", 0xE52DF30DCBAF7125ULL, char).Text();
  }
  case JT_EVENT_RICECAKE: {
    return OBFUSCATE_ARRAY("event_ricecake", 0xCFF3899D95AF355FULL, char).Text();
  }
  case JT_GOBLINE_XMAS: {
    return OBFUSCATE_ARRAY("gobline_xmas", 0x9171997D6963C9F7ULL, char).Text();
  }
  case JT_CHUNG_E:
  case JT_CHUNG_E_: {
    return OBFUSCATE_ARRAY("CHUNG_E", 0x4F99DF03C3EF31B7ULL, char).Text();
  }
  case JT_P_CHUNG_E: {
    return OBFUSCATE_ARRAY("P_CHUNG_E", 0x9949BFD527532943ULL, char).Text();
  }
  case JT_GOBLIN_1: {
    return OBFUSCATE_ARRAY("goblin_1", 0xCD8F077123FB7D6FULL, char).Text();
  }
  case JT_GOBLIN_2: {
    return OBFUSCATE_ARRAY("goblin_2", 0x13E33FA1A591AB67ULL, char).Text();
  }
  case JT_GOBLIN_4: {
    return OBFUSCATE_ARRAY("goblin_4", 0x17A9E5BF39AD4737ULL, char).Text();
  }
  case JT_DELETER_: {
    return OBFUSCATE_ARRAY("deleter_", 0x03772763F96D9DA5ULL, char).Text();
  }
  case JT_DIABOLIC: {
    return OBFUSCATE_ARRAY("diabolic", 0x0B7109397F6B1387ULL, char).Text();
  }
  case JT_WANDER_MAN: {
    return OBFUSCATE_ARRAY("wander_man", 0x23BBD58F8B5FF5C9ULL, char).Text();
  }
  case JT_BACSOJIN_: {
    return OBFUSCATE_ARRAY("BACSOJIN_", 0xC517FB932D95BB6DULL, char).Text();
  }
  case JT_CIVIL_SERVANT: {
    return OBFUSCATE_ARRAY("CIVIL_SERVANT", 0x75ADC57D87EFBD8FULL, char).Text();
  }
  case JT_LEAF_CAT: {
    return OBFUSCATE_ARRAY("LEAF_CAT", 0x2BAD156DE3E1F9D9ULL, char).Text();
  }
  case JT_LOLI_RURI: {
    return OBFUSCATE_ARRAY("LOLI_RURI", 0xF161095D0DE18F95ULL, char).Text();
  }
  case JT_MARIONETTE: {
    return OBFUSCATE_ARRAY("MARIONETTE", 0xEDC74F6D13DF71EFULL, char).Text();
  }
  case JT_SHINOBI: {
    return OBFUSCATE_ARRAY("SHINOBI", 0x758F1D0B4F7705B9ULL, char).Text();
  }
  case JT_WHISPER: {
    return OBFUSCATE_ARRAY("WHISPER", 0x891B232D09451965ULL, char).Text();
  }
  case JT_DULLAHAN: {
    return OBFUSCATE_ARRAY("DULLAHAN", 0x637B959D55771F69ULL, char).Text();
  }
  case JT_GOBLIN_LEADER: {
    return OBFUSCATE_ARRAY("GOBLIN_LEADER", 0xD1413DBB01CD8B51ULL, char).Text();
  }
  case JT_GOLEM: {
    return OBFUSCATE_ARRAY("GOLEM", 0xB7FD8F670FC7B96BULL, char).Text();
  }
  case JT_IMP: {
    return OBFUSCATE_ARRAY("IMP", 0xE7978FB5A94DD7FDULL, char).Text();
  }
  case JT_INCUBUS: {
    return OBFUSCATE_ARRAY("INCUBUS", 0x4941FD9F21BBB9FDULL, char).Text();
  }
  case JT_MEDUSA: {
    return OBFUSCATE_ARRAY("MEDUSA", 0x35E5656B5DEDCD75ULL, char).Text();
  }
  case JT_MIYABI_NINGYO: {
    return OBFUSCATE_ARRAY("MIYABI_NINGYO", 0x2F8B0F37118D157FULL, char).Text();
  }
  case JT_NIGHTMARE_TERROR: {
    return OBFUSCATE_ARRAY("NIGHTMARE_TERROR", 0xAD075B8DB599F1CDULL, char).Text();
  }
  case JT_STONE_SHOOTER: {
    return OBFUSCATE_ARRAY("STONE_SHOOTER", 0x2FE993D1DDE1F197ULL, char).Text();
  }
  case JT_SUCCUBUS: {
    return OBFUSCATE_ARRAY("SUCCUBUS", 0x39FF7FB50DEB998FULL, char).Text();
  }
  case JT_WICKED_NYMPH: {
    return OBFUSCATE_ARRAY("WICKED_NYMPH", 0x83EFBFBB37EDBDBDULL, char).Text();
  }
  case JT_J_TAINI: {
    return OBFUSCATE_ARRAY("J_TAINI", 0xBF2B4B31397FF5A7ULL, char).Text();
  }
  case JT_XMAS_LUNATIC: {
    return OBFUSCATE_ARRAY("XMAS_LUNATIC", 0xDD3913D5D7F97BE1ULL, char).Text();
  }
  case JT_TIKBALANG: {
    return OBFUSCATE_ARRAY("TIKBALANG", 0x050505679903579BULL, char).Text();
  }
  case JT_MARIN: {
    return OBFUSCATE_ARRAY("MARIN", 0xF14F79170939C7F1ULL, char).Text();
  }
  case JT_DOMOVOI: {
    return OBFUSCATE_ARRAY("DOMOVOI", 0xA5FD29D7AB6DC59FULL, char).Text();
  }
  case JT_LITTLE_PORING: {
    return OBFUSCATE_ARRAY("LITTLE_PORING", 0xD97D5DBDBB2F2709ULL, char).Text();
  }
  case JT_MALE_PORING: {
    return OBFUSCATE_ARRAY("male_poring", 0xED796785D1DF137FULL, char).Text();
  }
  case JT_FEMALE_PORING: {
    return OBFUSCATE_ARRAY("female_poring", 0x9B0F234DEFDF7593ULL, char).Text();
  }
  case JT_BLUE_UNICORN: {
    return OBFUSCATE_ARRAY("BLUE_UNICORN", 0xD98F5345098D630DULL, char).Text();
  }
  case JT_MASTERING: {
    return OBFUSCATE_ARRAY("mastering", 0x7F2DFFC1ABE91F2BULL, char).Text();
  }
  case JT_SAVAGE: {
    return OBFUSCATE_ARRAY("savage", 0xFD69A9B3F311818DULL, char).Text();
  }
  case JT_GRAND_PECO: {
    return OBFUSCATE_ARRAY("grand_peco", 0x4B755DB19953E311ULL, char).Text();
  }
  case JT_HIGH_ORC: {
    return OBFUSCATE_ARRAY("high_orc", 0xBD2BA1C11B01E73BULL, char).Text();
  }
  case JT_LITTLE_ISIS: {
    return OBFUSCATE_ARRAY("LITTLE_ISIS", 0xED15938D333D2DB9ULL, char).Text();
  }
  case JT_ANGELING: {
    return OBFUSCATE_ARRAY("angeling", 0xC9712D676B5B3943ULL, char).Text();
  }
  case JT_DR_EGGRING: {
    return OBFUSCATE_ARRAY("dr_eggring", 0x9569C9C7E70909AFULL, char).Text();
  }
  case JT_CHOCO: {
    return OBFUSCATE_ARRAY("choco", 0xB19D1FA9116F39D3ULL, char).Text();
  }
  case JT_AM_MUT: {
    return OBFUSCATE_ARRAY("am_mut", 0x4191BB5531FD3999ULL, char).Text();
  }
  case JT_HYEGUN: {
    return OBFUSCATE_ARRAY("hyegun", 0xF715514F5961B75BULL, char).Text();
  }
  case JT_DR_LUNATIC: {
    return OBFUSCATE_ARRAY("dr_lunatic", 0xD9452D81E5CD99C1ULL, char).Text();
  }
  case JT_NINE_TAIL: {
    return OBFUSCATE_ARRAY("nine_tail", 0xADADEB4DF7813B55ULL, char).Text();
  }
  case JT_CAT_O_NINE_TAIL: {
    return OBFUSCATE_ARRAY("cat_o_nine_tail", 0xB195637DAFCB0D59ULL, char).Text();
  }
  case JT_DIABOLIC2: {
    return OBFUSCATE_ARRAY("diabolic2", 0xD7A749EB27D5BF6DULL, char).Text();
  }
  case JT_DELETER_2: {
    return OBFUSCATE_ARRAY("deleter_2", 0x659975C121557D3DULL, char).Text();
  }
  case JT_TEDDY_BEAR: {
    return OBFUSCATE_ARRAY("teddy_bear", 0xBFF5C517A1A77F59ULL, char).Text();
  }
  case JT_GREMLIN: {
    return OBFUSCATE_ARRAY("gremlin", 0xAD6153019F93A527ULL, char).Text();
  }
  case JT_SCATLETON: {
    return OBFUSCATE_ARRAY("scatleton", 0x85E1F5A7A5755B7FULL, char).Text();
  }
  case JT_MUMMY: {
    return OBFUSCATE_ARRAY("mummy", 0x0F61499B4973EB5DULL, char).Text();
  }
  case JT_WILOW: {
    return OBFUSCATE_ARRAY("wilow", 0xB127A19D775BF751ULL, char).Text();
  }
  case JT_ROWEEN: {
    return OBFUSCATE_ARRAY("roween", 0xA31F69E7EFED01C9ULL, char).Text();
  }
  case JT_HODREMLIN: {
    return OBFUSCATE_ARRAY("hodremlin", 0xB7A96F8701BB4B6BULL, char).Text();
  }
  case JT_METALLER: {
    return OBFUSCATE_ARRAY("metaller", 0x3789496BE3E1D141ULL, char).Text();
  }
  case JT_ANCIENT_MUMMY: {
    return OBFUSCATE_ARRAY("ancient_mummy", 0x0F97E779A933D917ULL, char).Text();
  }
  case JT_XM_TEDDY_BEAR: {
    return OBFUSCATE_ARRAY("xm_teddy_bear", 0xD1056FF94D4D2773ULL, char).Text();
  }
  case JT_SWEETS_DROPS: {
    return OBFUSCATE_ARRAY("sweets_drops", 0x4331A17F33095FEBULL, char).Text();
  }
  case JT_MOONLIGHT: {
    return OBFUSCATE_ARRAY("moonlight", 0x454D31872BB3EDCBULL, char).Text();
  }
  case JT_PHREEONI: {
    return OBFUSCATE_ARRAY("phreeoni", 0x81F58DED5D470D01ULL, char).Text();
  }
  case JT_SKELION: {
    return OBFUSCATE_ARRAY("skelion", 0x5DE7712FAB613F75ULL, char).Text();
  }
  case JT_POURING: {
    return OBFUSCATE_ARRAY("pouring", 0x41CFCB831F6B6B91ULL, char).Text();
  }
  case JT_MOONLIGHT2: {
    return OBFUSCATE_ARRAY("moonlight", 0x49D33529F1556333ULL, char).Text();
  }
  case JT_PHREEONI2: {
    return OBFUSCATE_ARRAY("phreeoni", 0x792FFD1325418FB5ULL, char).Text();
  }
  case JT_BACSOJIN2: {
    return OBFUSCATE_ARRAY("bacsojin2", 0xF15F8785CDE369BFULL, char).Text();
  }
  case JT_ORK_HERO2: {
    return OBFUSCATE_ARRAY("ORK_HERO2", 0xE33F2FF779878559ULL, char).Text();
  }
  case JT_ALIZA: {
    return OBFUSCATE_ARRAY("ALIZA", 0x1767DDE18D779D8BULL, char).Text();
  }
  case JT_ALICEL: {
    return OBFUSCATE_ARRAY("ALICEL", 0xC1BB8111EDD183E1ULL, char).Text();
  }
  case JT_ALIOT: {
    return OBFUSCATE_ARRAY("ALIOT", 0xC5B1BBCD9BC9C997ULL, char).Text();
  }
  case JT_NIGHTMARE_TERROR_MJ:
  case JT_NIGHTMARE_TERROR_H: {
    return OBFUSCATE_ARRAY("nightmare_terror_mj", 0x01CB4F1DF9D3F931ULL, char).Text();
  }
  case JT_WANDER_MAN_H: {
    return OBFUSCATE_ARRAY("wander_man_mj", 0x0B8745519B1F95D7ULL, char).Text();
  }
  case JT_GLOOMUNDERNIGHT2: {
    return OBFUSCATE_ARRAY("gloomundernight2", 0xC70319B5EB61598FULL, char).Text();
  }
  case JT_EP17_2_CHILD_ADMIN1: {
    return OBFUSCATE_ARRAY("child_admin_b", 0x271B45771F83DD9FULL, char).Text();
  }
  case JT_EP17_2_CHILD_ADMIN2: {
    return OBFUSCATE_ARRAY("child_admin_a", 0x8783C33941E15117ULL, char).Text();
  }
  case JT_WANDERING_DUCK: {
    return OBFUSCATE_ARRAY("WANDERING_DUCK", 0xD5A78DB38D8DAFABULL, char).Text();
  }
  case JT_KIEL_D_01_2: {
    return OBFUSCATE_ARRAY("pet_kiel", 0x0399459DAF454F0FULL, char).Text();
  }
  case JT_CAPOO_COLLABO_TW: {
    return OBFUSCATE_ARRAY("capoo_tw", 0xFFABE3D5D1BBEF73ULL, char).Text();
  }
  case JT_DESERT_WOLF: {
    return OBFUSCATE_ARRAY("DESERT_WOLF", 0xA597A7E7492B39D5ULL, char).Text();
  }
  case JT_DARK_PRIEST: {
    return OBFUSCATE_ARRAY("DARK_PRIEST", 0x51BB39B763BBBD8DULL, char).Text();
  }
  case JT_FIRE_GOLEM: {
    return OBFUSCATE_ARRAY("FIRE_GOLEM", 0x87E3D1C50D572DEFULL, char).Text();
  }
  case JT_ILL_BAPHOMET_J: {
    return OBFUSCATE_ARRAY("ILL_BAPHOMET_J", 0x3FA3AFA7035DE3FFULL, char).Text();
  }
  case JT_BAPHOMET2: {
    return OBFUSCATE_ARRAY("BAPHOMET2", 0xDB27CB557D038759ULL, char).Text();
  }
  case JT_DARK_ILLUSION2: {
    return OBFUSCATE_ARRAY("DARK_ILLUSION2", 0x7D5D0F110B6B8371ULL, char).Text();
  }
  case JT_WILD_ROSE3: {
    return OBFUSCATE_ARRAY("WILD_ROSE3", 0x114901C7E37F6D49ULL, char).Text();
  }
  case JT_BLUEMOON_LOLI_RURI2: {
    return OBFUSCATE_ARRAY("BLUEMOON_LOLI_RURI2", 0xDF8117FF49CFF551ULL, char).Text();
  }
  case JT_FARMILIAR2: {
    return OBFUSCATE_ARRAY("FARMILIAR2", 0xADC51BF9C98B413DULL, char).Text();
  }
  case JT_FARMILIAR: {
    return OBFUSCATE_ARRAY("FARMILIAR", 0x674D9F3975573D41ULL, char).Text();
  }
  case JT_CWHITEKNIGHT: {
    return OBFUSCATE_ARRAY("CWHITEKNIGHT", 0x6BDF334F2BFDAD51ULL, char).Text();
  }
  case JT_KNIGHT_OF_ABYSS2: {
    return OBFUSCATE_ARRAY("KNIGHT_OF_ABYSS2", 0x136F2F9915D1DBCFULL, char).Text();
  }
  case JT_GH_WHITEKNIGHT: {
    return OBFUSCATE_ARRAY("GH_WHITEKNIGHT", 0x0B23D10F2F49D72BULL, char).Text();
  }
  case JT_EDDGA3: {
    return OBFUSCATE_ARRAY("EDDGA3", 0xB3E307A5F753D5E3ULL, char).Text();
  }
  case JT_PITAYA_R_PET: {
    return OBFUSCATE_ARRAY("PITAYA_R_PET", 0x192D654D29337BE5ULL, char).Text();
  }
  case JT_LARVA_VIOLET: {
    return OBFUSCATE_ARRAY("LARVA_VIOLET", 0xB7AFBD2FD9FD7501ULL, char).Text();
  }
  case JT_EP20_COPO: {
    return OBFUSCATE_ARRAY("ep20_copo", 0x79E915E9AF6F55DDULL, char).Text();
  }
  case JT_EP20_ICEWIND1: {
    return OBFUSCATE_ARRAY("ep20_icewind1", 0x6B3301E1A3079125ULL, char).Text();
  }
  case JT_EP20_ICEWIND2: {
    return OBFUSCATE_ARRAY("ep20_icewind2", 0x2F2701A7E56D3D89ULL, char).Text();
  }
  case JT_DARK_LORD2: {
    return OBFUSCATE_ARRAY("DARK_LORD2", 0xC39FB559A17D3963ULL, char).Text();
  }
  case JT_PITAYA_B_PET: {
    return OBFUSCATE_ARRAY("PITAYA_B_PET", 0x71B7691737C5A1AFULL, char).Text();
  }
  case JT_HOSANGTO_PET: {
    return OBFUSCATE_ARRAY("HOSANGTO_PET", 0x07112F85A39F4FABULL, char).Text();
  }
  case JT_USAGI_PET: {
    return OBFUSCATE_ARRAY("Usagi_PET", 0x45E3F103CBB5F157ULL, char).Text();
  }
  case JT_PISKE_PET: {
    return OBFUSCATE_ARRAY("Piske_PET", 0x936F3D2FFDFD87F5ULL, char).Text();
  }
  case JT_VR_CHAO: {
    return OBFUSCATE_ARRAY("VR_CHAO", 0x2D33791F67AD47DFULL, char).Text();
  }
  case JT_EP21_ICESEAHORSE: {
    return OBFUSCATE_ARRAY("ep21_iceseahorse", 0xA7471985F93F9BDFULL, char).Text();
  }
  case JT_CLB_SS_FC: {
    return OBFUSCATE_ARRAY("CLB_SS_FC", 0x5FFD7FABB5D1EF57ULL, char).Text();
  }
  case JT_CLB_SS_TZ: {
    return OBFUSCATE_ARRAY("CLB_SS_TZ", 0xD3E5516F89F161D1ULL, char).Text();
  }
  case JT_HORNET: {
    return OBFUSCATE_ARRAY("Hornet", 0xF535E561137F138DULL, char).Text();
  }
  case JT_GIANT_HONET2: {
    return OBFUSCATE_ARRAY("GIANT_HONET", 0x899D11BB83695B0DULL, char).Text();
  }
  case JT_MISTRESS3: {
    return OBFUSCATE_ARRAY("MISTRESS2", 0x2B8725D7E95325F5ULL, char).Text();
  }
  case JT_CLOCK: {
    return OBFUSCATE_ARRAY("Clock", 0x7989830DE73B9DBDULL, char).Text();
  }
  case JT_C_TOWER_MANAGER2: {
    return OBFUSCATE_ARRAY("C_Tower_Manager", 0xBDADDD87C5A50B6BULL, char).Text();
  }
  case JT_SKEGGIOLD: {
    return OBFUSCATE_ARRAY("SKEGGIOLD", 0xC7FB6DF18577D34BULL, char).Text();
  }
  case JT_ANGELGOLT3: {
    return OBFUSCATE_ARRAY("ANGELGOLT", 0xBD3F430159B551FDULL, char).Text();
  }
  case JT_DOUGHKUN: {
    return OBFUSCATE_ARRAY("DOUGHKUN", 0x2B477F9B5B39B301ULL, char).Text();
  }
  case JT_FUMI_HAUSU: {
    return OBFUSCATE_ARRAY("FUMI_HAUSU", 0x5B832361BDA77197ULL, char).Text();
  }
  case JT_TIMEHOLDER3: {
    return OBFUSCATE_ARRAY("TIMEHOLDER2", 0x0DF5B33D9F21EB79ULL, char).Text();
  }
  default: {
    return OBFUSCATE_ARRAY("poring", 0x01E7898D9D235DDFULL, char).Text();
  }
  }
}
