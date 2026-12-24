#ifndef RAGNAROK_SOURCE_UI_LOGIN_FUNCDRAWWNDCHAR_H
#define RAGNAROK_SOURCE_UI_LOGIN_FUNCDRAWWNDCHAR_H

#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <utility>

class CActRes;
class CSprRes;
class UIWindow;
struct ActionFrame;

enum WndCharacterLayer : int {
  WNDCHAR_LAYER_ROBE_BEHIND = 0,
  WNDCHAR_LAYER_BODY = 1,
  WNDCHAR_LAYER_HEAD = 2,
  WNDCHAR_LAYER_HEAD_MID = 3,
  WNDCHAR_LAYER_HEAD_TOP = 4,
  WNDCHAR_LAYER_HEAD_LOW = 5,
  WNDCHAR_LAYER_HELM_ROBE = 6,
  WNDCHAR_LAYER_ROBE_FRONT = 7,
};

struct FuncDrawOffset {
  // INLINED
  FuncDrawOffset() : x(0), y(0) {
  }

  // INLINED
  FuncDrawOffset operator+(const FuncDrawOffset& other) const {
    FuncDrawOffset result;
    result.x = this->x + other.x;
    result.y = this->y + other.y;
    return result;
  }

  /* 0000 */ int x;
  /* 0004 */ int y;
};

struct CharacterResource {
  // INLINED
  CharacterResource() : sprite(nullptr), act(nullptr) {
  }

  // INLINED
  ~CharacterResource() {
  }

  /* 0000 */ CSprRes* sprite;
  /* 0004 */ CActRes* act;
};

// VTABLE: vt_00803
class FuncDrawWNDChar {
public:
  FuncDrawWNDChar(
    UIWindow* window, int x, int y, unsigned char sex, short job, int headJob, short body, short head, short bottomAccessory, short topAccessory,
    short midAccessory, int robe, unsigned char flags, int madogearType, int bodyStyle, int headPalette, int action, int motion, int time
  );
  virtual ~FuncDrawWNDChar();
  void Draw(bool option);
  void DrawLayer(int layer, const CharacterResource& resource, const ActionFrame* frame, const std::uint32_t* palette, int x, int y);
  void DrawLayerOverlay(int layer, const CharacterResource& resource, const ActionFrame* frame, const std::uint32_t* palette, int x, int y);
  bool DrawOnTop();
  std::list<int> DrawOrder();
  int IsSpecialLayer(int layer);
  FuncDrawOffset BodyAnchorOffset(const ActionFrame* frame, bool keepScale);
  FuncDrawOffset LayerAnchorOffset(int layer, const ActionFrame** frame, CActRes* act);
  FuncDrawOffset DoramItemOffset(int layer);
  const std::uint32_t* LayerPalette(int layer, const CSprRes* sprite);
  CharacterResource Resource(int layer);
  const ActionFrame* SyncedFrame(int layer);
  void Initialize();
  bool IsHeadgearLayer(int layer);
  void LoadResources(const std::list<int>& layers);

  /* 0004 */ UIWindow* m_window;
  /* 0008 */ int m_x;
  /* 000C */ int m_y;
  /* 0010 */ unsigned char m_sex;
  /* 0012 */ short m_job;
  /* 0014 */ int m_headJob;
  /* 0018 */ short m_body;
  /* 001A */ short m_head;
  /* 001C */ short m_bottomAccessory;
  /* 001E */ short m_topAccessory;
  /* 0020 */ short m_midAccessory;
  /* 0024 */ int m_robe;
  /* 0028 */ unsigned char m_flags;
  /* 002C */ int m_madogearType;
  /* 0030 */ int m_bodyStyle;
  /* 0034 */ int m_headPalette;
  /* 0038 */ int m_action;
  /* 003C */ int m_motion;
  /* 0040 */ int m_time;
  /* 0044 */ bool m_helmRobe;
  /* 0045 */ bool m_drawOnTop;
  /* 0048 */ std::map<int, CharacterResource> m_resources;
  /* 0050 */ std::string bodyPaletteName;
  /* 0068 */ std::string headPaletteName;
  /* 0080 */ std::map<int, int> m_layers;
  /* 0088 */ unsigned char hideHeadLayer;
  /* 008C */ int offsetX;
  /* 0090 */ int offsetY;
  /* 0094 */ unsigned char customRendering;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(FuncDrawWNDChar) == 152);
#endif

#endif
