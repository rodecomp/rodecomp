#ifndef RAGNAROK_SOURCE_CONTENTS_SIGNBOARD_SIGNBOARD_H
#define RAGNAROK_SOURCE_CONTENTS_SIGNBOARD_SIGNBOARD_H

#include "Contents/Actors/RenderObject.h"
#include "UI/Window/UIWindow.h"

#include <cstddef>
#include <string>
#include <vector>

enum SignBoardType : int {
  SIGNBOARD_BITMAP = 1,
  SIGNBOARD_ICON = 2,
  SIGNBOARD_TEXT = 3,
};

class UIStaticText;

class CBmpObjWnd : public UIWindow {
public:
  CBmpObjWnd();
  void ResizeToBitmap();
  ~CBmpObjWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;

  /* 007C */ std::string path;
};

class CSignBoardWnd : public UIWindow {
public:
  CSignBoardWnd();
  ~CSignBoardWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void ApplyColor();
  void UpdateText();

  /* 007C */ UIStaticText* text;
  /* 0080 */ std::string boardText;
  /* 0098 */ std::string iconPath;
  /* 00B0 */ std::string colorText;
};

class CIcon : public CRenderObject {
public:
  CIcon();
  ~CIcon() override;
  bool OnProcess() override;
  void SendMsg(CGameObject* sender, std::int64_t message, std::int64_t b, std::int64_t c, std::int64_t d, std::int64_t e, std::int64_t f, std::int64_t g) override;
  void Render(int argument) override;
  void SetRenderInfo(const float* bounds, float x, float y) override;
  virtual void SetOverrideColor();
  void Load(const std::string& name);
};

class C3DCooRendering : public CRenderObject {
public:
  C3DCooRendering();
  ~C3DCooRendering() override;
  bool OnProcess() override;
  void Render(int argument) override;
  void Create();
  void SetBoard(const std::string& text, const std::string& color);
  void SetWindowImage(const std::string& name);

  /* 0138 */ int type;
  /* 013C */ int padding_013C;
  /* 0140 */ UIWindow* window;
  /* 0144 */ int padding_0144;
};

struct SignBoardInfo {
  /* 0000 */ int column;
  /* 0004 */ int row;
  /* 0008 */ int offset;
  /* 000C */ const char* map;
  /* 0010 */ int type;
  /* 0014 */ const char* text;
  /* 0018 */ const char* image;
  /* 001C */ const char* color;
};

class CSignBoardMgr {
public:
  CSignBoardMgr();
  // OFFSET: 0x0081F920
  // FUNCTION: fn_52473
  ~CSignBoardMgr() { this->ShrinkEntries(); }

  void Initialize();
  void LoadList();
  void ApplyDefaults(const SignBoardInfo& defaults, SignBoardInfo& info);
  void ShrinkEntries();

  /* 0000 */ bool initialized;
  /* 0004 */ std::vector<SignBoardInfo> m_entries;
};

extern CSignBoardMgr* s_signBoardMgr;
bool CreateSignBoardMgr();
void DestroySignBoardMgr();
void __fastcall InitializeSignBoardManager(CSignBoardMgr* manager);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CIcon) == 0x138);
static_assert(sizeof(SignBoardInfo) == 0x20);
static_assert(sizeof(CSignBoardMgr) == 0x10);
static_assert(offsetof(C3DCooRendering, window) == 0x140);
static_assert(sizeof(C3DCooRendering) == 0x148);
#endif

#endif
