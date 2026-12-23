#ifndef RAGNAROK_SOURCE_UI_ITEMS_UISECONDCOSTUMEWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UISECONDCOSTUMEWND_H

#include "UI/Window/UIFrameWnd.h"

#include <string>
#include <windows.h>
#include <timeapi.h>
#include <vector>

class UIComboBoxDefWnd;
class UIListBox;

struct SecondCostumeEntry {
  SecondCostumeEntry();
  // OFFSET: 0x00947290
  // FUNCTION: fn_47508
  SecondCostumeEntry(const char* entryName, int entryValue) {
    this->name = entryName;
    this->value = entryValue;
  }
  // OFFSET: 0x00947CF0
  // FUNCTION: fn_51779
  ~SecondCostumeEntry() {
    this->name.clear();
    this->value = 0;
  }

  /* 0000 */ std::string name;
  /* 0018 */ int value;
};

class UISecondCostumeWnd : public UIFrameWnd {
public:
  UISecondCostumeWnd();
  ~UISecondCostumeWnd() override;
  bool NeedsFrameRefresh() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  __declspec(noinline) void RefreshList(int tab);
  void DrawCharacterPreview(int x, int y);
  void LoadLists();
  void SelectSavedEntries();
  int SelectedEntryValue(int tab) const;
  int FindEntryIndex(int tab, int value) const;

protected:
  /* 00B4 */ UIComboBoxDefWnd* m_typeCombo;
  /* 00B8 */ UIListBox* m_list;
  /* 00BC */ int m_tab;
  /* 00C0 */ int m_selected[4];
  /* 00D0 */ std::vector<SecondCostumeEntry> m_entries[4];
  /* 0100 */ std::uint32_t m_previewStartTime;
  /* 0104 */ int m_direction;
  /* 0108 */ std::string unknown_0108[7];
  /* 01B0 */ std::string unknown_01B0[7];
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SecondCostumeEntry) == 0x1C);
#endif

#endif
