#ifndef RAGNAROK_SOURCE_UI_PARTY_UISEEKPARTYMBWND_H
#define RAGNAROK_SOURCE_UI_PARTY_UISEEKPARTYMBWND_H

#include "Contents/Party/PartyBookingInfo.h"
#include "UI/Party/UISeekPartyListWnd.h"
#include "UI/Window/UIFrameWnd.h"

#include <map>
#include <string>
#include <utility>
#include <vector>

struct SeekPartyMBWndInfo;
class UIBitmapButton;
class UICheckBox;
class UIComboBoxDefWnd;
class UIEditCtrl;
class UIStaticText;

#pragma pack(push, 1)
struct SeekPartyRegistration {
  /* 0000 */ PARTY_BOOKING_DETAIL detail;
};
#pragma pack(pop)

class UISeekPartyMBWnd : public UIFrameWnd {
  friend class CGameMode;

public:
  UISeekPartyMBWnd();
  ~UISeekPartyMBWnd() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void CreateJobChecks();
  void InitJobCategoryCombo();
  void LoadRegionMaps();
  void LoadSubTypeOptions(int region);
  void ShowJobCategory(int category);

protected:
  /* 00B4 */ UIStaticText* m_titleText;
  /* 00B8 */ UIStaticText* m_levelText;
  /* 00BC */ UIStaticText* mapLabel;
  /* 00C0 */ UIStaticText* jobLabel;
  /* 00C4 */ UIEditCtrl* m_levelEdit;
  /* 00C8 */ UIComboBoxDefWnd* m_regionCombo;
  /* 00CC */ UIComboBoxDefWnd* m_mapCombo;
  /* 00D0 */ UIComboBoxDefWnd* m_jobCategoryCombo;
  /* 00D4 */ unsigned char padding_00D4[0x30];
  /* 0104 */ std::map<unsigned short, UICheckBox*> m_jobChecks[9];
  /* 014C */ std::map<int, std::vector<SeekPartyMapEntry>> m_regionMaps;
  /* 0154 */ UIBitmapButton* cancelButton;
  /* 0158 */ UIBitmapButton* confirmButton;
  /* 015C */ int m_jobCategory;
  /* 0160 */ short m_region;
  /* 0162 */ short m_mapIndex;
  /* 0164 */ int m_restoreHeight;
  /* 0168 */ unsigned char m_minimized;
  /* 0169 */ SeekPartyRegistration m_registration;
  /* 0179 */ unsigned char padding_0179[3];
  /* 017C */ SeekPartyMBWndInfo* m_saved;
};

#endif
