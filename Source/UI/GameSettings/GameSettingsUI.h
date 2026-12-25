#ifndef RAGNAROK_SOURCE_UI_GAMESETTINGS_GAMESETTINGSUI_H
#define RAGNAROK_SOURCE_UI_GAMESETTINGS_GAMESETTINGSUI_H

#include "Render/Device/DisplayMode.h"
#include "Render/Device/RenderAdapter.h"
#include "Render/Device/RenderBackends.h"
#include "UI/Window/FrameSkin.h"
#include "UI/Lists/UIListBoxTemplate.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/UIFrameWnd.h"

#include <functional>
#include <map>
#include <new>
#include <optional>
#include <string>

enum TALKTYPE : int;

class CUICheckBox;
class CUIRadioButton;
class CUIStaticText;
class CUIImageButton;
class CUITextButton;

extern unsigned int g_textureDetailLevel;
extern int g_textureFiltering;
extern int g_configuredRenderBackend;
extern bool g_restartClient;
extern std::map<TALKTYPE, int> g_optionHotkeys;

template <class T, class D> class CUIComboBox : public CUIControl {
public:
  explicit CUIComboBox()
      : CUIControl(), display(), button(), dropDownButton(), listBox(nullptr), width(), itemHeight(0), visibleItems(1), onSelect(), onChange() {
  }
  // OFFSET: 0x00A19DC0
  // FUNCTION: fn_52940
  // OFFSET: 0x00A19EC0
  // FUNCTION: fn_52941
  // OFFSET: 0x00A19FC0
  // FUNCTION: fn_52942
  // OFFSET: 0x00A1A0C0
  // FUNCTION: fn_52943
  ~CUIComboBox() override {
    if (this->listBox != nullptr) {
      if (g_windowMgr.IsDropDownChild(this->listBox)) {
        g_windowMgr.CloseDropDown();
      }
      delete this->listBox;
      this->listBox = nullptr;
    }
  }

  void Paint() override;
  int AddItem(const D& value, bool refresh);
  unsigned int Selected() const;
  __declspec(noinline) void UpdateListHeight();
  void Create(int width, int itemHeight, int visibleItems);
  __forceinline bool SelectIndex(int index);
  __forceinline void ToggleDropDown();
  __forceinline void OnListSelect(T* item, const D& value);
  void SetItemBinder(std::function<void(T*, const D&)> binder);
  // INLINED
  void SetOnSelect(std::function<void(T*, const D&)> handler) {
    this->onSelect = handler;
  }
  void SetButton(int width, int height, const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& disabled);

  /* 0080 */ T* display;
  /* 0084 */ CUIButton* button;
  /* 0088 */ CUIImageButton* dropDownButton;
  /* 008C */ CUIListBoxEx<T, D>* listBox;
  /* 0090 */ int width;
  /* 0094 */ int itemHeight;
  /* 0098 */ int visibleItems;
  /* 009C */ int padding_009C;
  /* 00A0 */ std::function<void(T*, const D&)> onSelect;
  /* 00C8 */ std::function<void(T*, const D&)> onChange;
};

namespace GameSettingsUI {
class CUIComboItem;
class CUIOptionItem;

class CUIGroup : public CUIControl {
public:
  // INLINED
  CUIGroup() {
  }

  // OFFSET: 0x00A3D780
  // FUNCTION: fn_49425
  ~CUIGroup() override = default;

  virtual void Apply();
  virtual void Refresh() = 0;

  /* 0080 */ CUIStaticText* m_title;
};

class CUIGroupEmblem : public CUIGroup {
public:
  ~CUIGroupEmblem() override;
  __declspec(noinline) CUIGroupEmblem();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Apply() override;
  void Refresh() override;
  __declspec(noinline) void SetEnabled(bool enabled);
  void OnSelect(CUIRadioButton* button);

  /* 0084 */ CUIRadioButton* m_onButton;
  /* 0088 */ CUIStaticText* m_onText;
  /* 008C */ CUIRadioButton* m_offButton;
  /* 0090 */ CUIStaticText* m_offText;
};

class CUIGroupFullscreen : public CUIGroup {
public:
  ~CUIGroupFullscreen() override;
  __declspec(noinline) CUIGroupFullscreen();
  bool IsModified();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Refresh() override;
  void OnSelect(CUIRadioButton* button);

  /* 0084 */ CUIRadioButton* m_onButton;
  /* 0088 */ CUIStaticText* m_onText;
  /* 008C */ CUIRadioButton* m_offButton;
  /* 0090 */ CUIStaticText* m_offText;
};

class CUIGroupGraphics : public CUIGroup {
public:
  ~CUIGroupGraphics() override;
  __declspec(noinline) CUIGroupGraphics();
  bool IsModified();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Refresh() override;
  void ApplyMode();
  int GetPendingBackend();
  void LoadAdapters();
  void LoadModes();
  void OnAdapterSelect(CUIComboItem* item, const RenderAdapterInfo& adapter);
  void OnModeSelect(CUIComboItem* item, const RenderResolutionInfo& mode);
  void BindAdapterItem(CUIComboItem* item, const RenderAdapterInfo& adapter);
  void BindModeItem(CUIComboItem* item, const RenderResolutionInfo& mode);

  /* 0084 */ CUIComboBox<CUIComboItem, RenderAdapterInfo>* m_adapterCombo;
  /* 0088 */ CUIStaticText* m_modeText;
  /* 008C */ CUIComboBox<CUIComboItem, RenderResolutionInfo>* m_modeCombo;
  /* 0090 */ RenderAdapterInfo m_adapter;
  /* 00F8 */ RenderAdapterInfo m_pendingAdapter;
  /* 0160 */ RenderResolutionInfo m_mode;
  /* 0184 */ RenderResolutionInfo m_pendingMode;
};

class CUIGroupGraphicsAPI : public CUIGroup {
public:
  ~CUIGroupGraphicsAPI() override;
  __declspec(noinline) CUIGroupGraphicsAPI();
  bool IsModified();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void ApplyBackend();
  void Refresh() override;
  void LoadBackends();
  void OnSelect(CUIComboItem* item, const RenderSystemInfo& backend);
  void BindItem(CUIComboItem* item, const RenderSystemInfo& backend);

  /* 0084 */ CUIComboBox<CUIComboItem, RenderSystemInfo>* m_combo;
  /* 0088 */ int m_backend;
  /* 008C */ int m_pendingBackend;
};

class CUIGroupLogInOut : public CUIGroup {
public:
  ~CUIGroupLogInOut() override;
  __declspec(noinline) CUIGroupLogInOut();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Apply() override;
  void Refresh() override;
  __declspec(noinline) void SetEnabled(bool enabled);
  void OnSelect(CUIRadioButton* button);

  /* 0084 */ CUIRadioButton* m_onButton;
  /* 0088 */ CUIStaticText* m_onText;
  /* 008C */ CUIRadioButton* m_offButton;
  /* 0090 */ CUIStaticText* m_offText;
};

class CUIGroupProcessPriority : public CUIGroup {
public:
  ~CUIGroupProcessPriority() override;
  __declspec(noinline) CUIGroupProcessPriority();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Apply() override;
  void Refresh() override;
  void OnSelect(CUIRadioButton* button);
  void SetPriority(int priorityClass);

  /* 0084 */ CUIRadioButton* m_highButton;
  /* 0088 */ CUIStaticText* m_highText;
  /* 008C */ CUIRadioButton* m_normalButton;
  /* 0090 */ CUIStaticText* m_normalText;
  /* 0094 */ CUIRadioButton* m_idleButton;
  /* 0098 */ CUIStaticText* m_idleText;
};

class CUIGroupRodexSpam : public CUIGroup {
public:
  ~CUIGroupRodexSpam() override;
  __declspec(noinline) CUIGroupRodexSpam();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Apply() override;
  void Refresh() override;
  void OnSelect(CUIRadioButton* button);
  void SetSpamAllowed(bool allowed);

  /* 0084 */ CUIRadioButton* m_onButton;
  /* 0088 */ CUIStaticText* m_onText;
  /* 008C */ CUIRadioButton* m_offButton;
  /* 0090 */ CUIStaticText* m_offText;
};

class CUIGroupSkin : public CUIGroup {
public:
  ~CUIGroupSkin() override;
  __declspec(noinline) CUIGroupSkin();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Apply() override;
  void Refresh() override;
  void OnSelect(CUIComboItem* item, const std::string& name);
  void BindItem(CUIComboItem* item, const std::string& name);

  /* 0084 */ CUIComboBox<CUIComboItem, std::string>* m_combo;
};

class CUIGroupSound : public CUIGroup {
public:
  ~CUIGroupSound() override;
  __declspec(noinline) CUIGroupSound();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Apply() override;
  void Paint() override;
  void Refresh() override;
  __declspec(noinline) void SetBgmEnabled(bool enabled);
  __declspec(noinline) void SetBgmVolume(int volume);
  __forceinline void SetEffectEnabled(bool enabled);
  __declspec(noinline) void SetEffectVolume(int volume);
  void OnBgmMute(bool muted);
  void OnEffectMute(bool muted);
  void OnBgmScroll(int position);
  void OnEffectScroll(int position);

  /* 0084 */ CUIStaticText* m_bgmText;
  /* 0088 */ CUIHScrollBar* m_bgmSlider;
  /* 008C */ CUICheckBox* m_bgmMute;
  /* 0090 */ CUIStaticText* m_bgmMuteText;
  /* 0094 */ CUIStaticText* m_effectText;
  /* 0098 */ CUIHScrollBar* m_effectSlider;
  /* 009C */ CUICheckBox* m_effectMute;
  /* 00A0 */ CUIStaticText* m_effectMuteText;
};

class CUIGroupSpriteDetailLevel : public CUIGroup {
public:
  // INLINED
  ~CUIGroupSpriteDetailLevel() override {
  }
  __declspec(noinline) CUIGroupSpriteDetailLevel();
  bool IsModified();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;
  void Refresh() override;
  void OnScroll(int position);

  /* 0084 */ CUIHScrollBar* m_slider;
};

class CUIGroupTextureDetailLevel : public CUIGroup {
public:
  ~CUIGroupTextureDetailLevel() override;
  __declspec(noinline) CUIGroupTextureDetailLevel();
  bool IsModified();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;
  void Refresh() override;
  void OnScroll(int position);

  /* 0084 */ CUIHScrollBar* m_slider;
};

class CUIGroupTrilinear : public CUIGroup {
public:
  ~CUIGroupTrilinear() override;
  __declspec(noinline) CUIGroupTrilinear();
  bool IsModified();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Refresh() override;
  void OnSelect(CUIRadioButton* button);

  /* 0084 */ CUIRadioButton* m_onButton;
  /* 0088 */ CUIStaticText* m_onText;
  /* 008C */ CUIRadioButton* m_offButton;
  /* 0090 */ CUIStaticText* m_offText;
};

class CUIPage : public CUIControl {
public:
  // INLINED
  explicit CUIPage() : CUIControl() {
  }

  // OFFSET: 0x00A3DD80
  // FUNCTION: fn_49426
  ~CUIPage() override = default;

  void OnInit() override;
  void Paint() override;
  virtual void Apply();
  virtual void Refresh();
};

class CUIBasicPage : public CUIPage {
public:
  ~CUIBasicPage() override;
  __declspec(noinline) CUIBasicPage();
  void OnCreate(int width, int height) override;

  /* 0080 */ CUIGroupSkin* m_skin;
  /* 0084 */ CUIGroupSound* m_sound;
  /* 0088 */ CUIGroupEmblem* m_emblem;
  /* 008C */ CUIGroupRodexSpam* m_rodexSpam;
  /* 0090 */ CUIGroupProcessPriority* m_processPriority;
  /* 0094 */ CUIGroupLogInOut* m_logInOut;
};

class CUIGraphicsPage : public CUIPage {
public:
  ~CUIGraphicsPage() override;
  __declspec(noinline) CUIGraphicsPage();
  bool HasPendingChanges();
  void OnCreate(int width, int height) override;
  __declspec(noinline) bool IsModified();
  void ApplySettings();
  int GetPendingBackend();
  void LoadAdapters();

  /* 0080 */ CUIGroupGraphicsAPI* m_graphicsApi;
  /* 0084 */ CUIGroupGraphics* m_graphics;
  /* 0088 */ CUIGroupSpriteDetailLevel* m_spriteDetailLevel;
  /* 008C */ CUIGroupTextureDetailLevel* m_textureDetailLevel;
  /* 0090 */ CUIGroupFullscreen* m_fullscreen;
  /* 0094 */ CUIGroupTrilinear* m_trilinear;
};

class CUIListPage : public CUIControl {
public:
  ~CUIListPage() override;
  __declspec(noinline) CUIListPage();
  void OnCreate(int width, int height) final;
  void OnInit() final;
  void Paint() final;
  virtual void OnSelectOption(CUIOptionItem* item, const TALKTYPE& type) final;
  virtual void BindOption(CUIOptionItem* item, const TALKTYPE& id) final;
  virtual void LoadOptions(int tab) final;
  virtual void RefreshOptions() final;
  virtual bool SetOptionChecked(int id) final;
  __declspec(noinline) void RefreshHotkeyLabels();
  std::string GetHotkeyText(int tab, int index);

  /* 0080 */ CUIListBoxEx<CUIOptionItem, TALKTYPE>* m_optionList;
};

class CUIComboItem : public CUIListItem {
public:
  ~CUIComboItem() override;
  CUIComboItem();
  void OnCreate(int width, int height) override;
  void OnInit() override;

  /* 00E8 */ CUIStaticText* m_text;
};

class CUIOptionItem : public CUIListItem {
public:
  ~CUIOptionItem() override;
  CUIOptionItem();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;
  void RunFunction();
  void OnCheck(bool checked);
  void OnClickLabel();

  /* 00E8 */ CUICheckBox* m_check;
  /* 00EC */ CUIImageButton* m_runButton;
  /* 00F0 */ CUITextButton* m_label;
  /* 00F4 */ CUIStaticText* m_description;
  /* 00F8 */ TALKTYPE m_optionId;
};

}

class CUIGameSettingsUI : public CUIFrameWnd {
public:
  // INLINED
  ~CUIGameSettingsUI() override {
  }
  __declspec(noinline) CUIGameSettingsUI();

  void OnCreate(int width, int height) override;
  void OnInit() override;
  void OnLBtnDown(int x, int y) override;
  void Initialize() override;

  void OnApply();
  void OnCloseButton();
  void OnTitleClose();
  void OnTitleIconClick();
  void UpdateApplyButton();
  GameSettingsUI::CUIListPage* AddListPage();
  void OnTabChanged(UIWindow* window);
  bool IsTab4Selected();
  void SelectTab4();
  void OnBasicTabClick();
  void OnControlTabClick();
  void OnEffectTabClick();
  void OnEtcTabClick();
  void OnGraphicsTabClick();
  void RefreshOption(int id);
  void RefreshOptions();
  void RefreshHotkeyLabels();
  void ResetToDefaults();

  /* 00D8 */ CUITitleBar* m_titleBar;
  /* 00DC */ GameSettingsUI::CUIPage* m_currentPage;
  /* 00E0 */ GameSettingsUI::CUIGraphicsPage* m_graphicsPage;
  /* 00E4 */ std::vector<GameSettingsUI::CUIListPage*> m_pages;
  /* 00F0 */ CUITab* m_tab;
  /* 00F4 */ CUIImageButton* m_resetButton;
  /* 00F8 */ CUIImageButton* m_applyButton;
  /* 00FC */ CUIImageButton* m_closeButton;
};


#endif
