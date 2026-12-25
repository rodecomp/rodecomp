#ifndef RAGNAROK_SOURCE_UI_QUEST_UIRECOMMENDEDQUESTINFO_H
#define RAGNAROK_SOURCE_UI_QUEST_UIRECOMMENDEDQUESTINFO_H

#include "UI/Window/FrameSkin.h"
#include "UI/Text/UITextViewerControl.h"
#include "UI/Window/UIControl.h"

#include <vector>

class UINpcSprWnd;
class CUIStaticText;

namespace RecommendedQuestInfo {
class CUIScrollWindow;
}

class CUIRecommendedQuestInfo : public CUIFrameWnd {
public:
  ~CUIRecommendedQuestInfo() override;
  __declspec(noinline) CUIRecommendedQuestInfo();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void OnFirstAction();
  void OnClose();
  virtual void Initialize();
  void SetQuest(unsigned long questId);

  /* 00D8 */ CUITitleBar* titleBar;
  /* 00DC */ CUIStaticImage* background;
  /* 00E0 */ CUIStaticText* titleText;
  /* 00E4 */ RecommendedQuestInfo::CUIScrollWindow* scrollWindow;
  /* 00E8 */ CUIImageButton* closeButton;
};

namespace RecommendedQuestInfo {

class CUIQuestInfo : public CUIControl {
public:
  ~CUIQuestInfo() override;
  __declspec(noinline) CUIQuestInfo();

  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;

  /* 0084 */ CUITextViewer* textViewer;
};

class CUIScrollWindow : public CUIControl {
public:
  ~CUIScrollWindow() override;
  __declspec(noinline) CUIScrollWindow();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  CUIQuestInfo* CreateQuestInfo();
  void SetQuestNpc(const std::string& sprite, const std::string& map, int x, int y);
  void SetQuest(unsigned long questId);

  /* 0084 */ CUIStaticImage* background;
  /* 0088 */ CUIStaticImage* topImage;
  /* 008C */ CUIStaticImage* bottomImage;
  /* 0090 */ std::vector<CUIQuestInfo*> questInfos;
  /* 009C */ UINpcSprWnd* npcSprite;
};

}

#endif
