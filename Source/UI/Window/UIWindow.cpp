#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Input/Mouse.h"
#include "UI/Window/UIEnums.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CMode.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "File/FileEnumeration.h"
#include "Contents/World/World.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Actors/Pc.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Input/Language.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Replay/Replay.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Client/Session/Session.h"
#include "Client/Mode/ModeEvents.h"
#include "Network/TextEncoding.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/DX9/RendererDX9.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Text/TextContext.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/BitmapImage.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UIItemTagButton.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Navigation/UIListBoxNaviSearch.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Navigation/UIScrollBarNavi.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/PixelTextWrapping.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Layout/WindowCoordinates.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UIPrivateAirplaneWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/InputFocus.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Window/WindowPolicy.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Map/PrivateAirplaneMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <atlconv.h>
#include <bit>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <mbstring.h>
#include <functional>
#include <set>
#include <span>
#include <string>
#include <windows.h>
#include <timeapi.h>

namespace {
#pragma pack(push, 1)
  struct DropRecord {
    /* 0000 */ std::uint32_t marker;
    /* 0004 */ std::uint16_t bytes;
    /* 0006 */ std::int32_t windowId;
    /* 000A */ std::int32_t x;
    /* 000E */ std::int32_t y;
    /* 0012 */ std::int32_t source;
    /* 0016 */ std::uint32_t id;
    /* 001A */ std::uint32_t dragValue;
    /* 001E */ std::uint32_t dragSubValue;
    /* 0022 */ std::int32_t quantity;
    /* 0026 */ std::int32_t slot;
    /* 002A */ std::uint32_t type;
    /* 002E */ std::uint32_t refine;
    /* 0032 */ unsigned char identified;
    /* 0033 */ char resource[100];
    /* 0097 */ char name[100];
    /* 00FB */ char skillName[100];
    /* 015F */ std::int32_t skillLevel;
    /* 0163 */ unsigned char cards[16];
    /* 0173 */ unsigned char skill;
    /* 0174 */ std::int32_t optionCount;
    /* 0178 */ ItemOptionRecord options[5];
  };

  struct ValuesRecord {
    /* 0000 */ std::uint32_t marker;
    /* 0004 */ std::uint16_t bytes;
    /* 0006 */ std::int32_t windowId;
    /* 000A */ std::int32_t arguments[4];
    /* 001A */ std::int32_t value;
  };

  struct TextRecord {
    /* 0000 */ std::uint32_t marker;
    /* 0004 */ std::uint16_t bytes;
    /* 0006 */ std::int32_t windowId;
    /* 000A */ std::int32_t event;
    /* 000E */ char text[100];
  };

  struct MessageTextRecord {
    /* 0000 */ std::uint32_t marker;
    /* 0004 */ std::uint16_t bytes;
    /* 0006 */ std::int32_t windowId;
    /* 000A */ std::int32_t message;
    /* 000E */ std::int32_t argument;
    /* 0012 */ char text[100];
  };
#pragma pack(pop)

  static_assert(sizeof(DropRecord) == 0x191);
  static_assert(sizeof(ValuesRecord) == 0x1E);
  static_assert(sizeof(TextRecord) == 0x72);
  static_assert(sizeof(MessageTextRecord) == 0x76);
}

// INLINED
inline WindowGeometry::WindowGeometry()
    : width(0), height(0), x(0), y(0), surface(nullptr), visible(1), id(600), state(0), animationFrame(0), targetAlpha(255), alphaStart(timeGetTime()),
      currentAlpha(255) {
}

// INLINED
inline std::uint32_t WindowGeometry::Color() {
  if (this->currentAlpha < this->targetAlpha) {
    this->currentAlpha = std::min<std::uint32_t>(this->targetAlpha, this->currentAlpha + ((timeGetTime() - this->alphaStart) >> 4));
  } else if (this->currentAlpha > this->targetAlpha) {
    this->currentAlpha = std::max<std::uint32_t>(this->targetAlpha, this->currentAlpha - ((timeGetTime() - this->alphaStart) >> 4));
  }

  if (this->currentAlpha > 255) {
    this->currentAlpha = this->targetAlpha;
  }

  return (this->currentAlpha << 24) + 0xFFFFFF;
}

// STATIC: 0x0145723C
// GLOBAL: gl_24364
std::uint32_t g_windowUid = 0xFFFFFFFFu;

// OFFSET: 0x00A79A90
// FUNCTION: fn_16914
UIWindow::UIWindow(unsigned char cached)
    : parent(nullptr), hasTextBackground(0), textBackgroundColor(0), renderLayer(4), m_dirty(1) {
  const std::uint32_t uid = g_windowUid + 1;
  this->m_clip = 0;
  g_windowUid = uid;
  this->m_uid = uid;
  this->m_cached = cached;
}

// OFFSET: 0x00A7B6E0
// FUNCTION: fn_45747
__forceinline void UIWindow::Destroy() {
  this->OnDestroy();
  if (this->geometry.surface) {
    delete this->geometry.surface;
    this->geometry.surface = nullptr;
  }
  this->DeleteChildren();
}

// OFFSET: 0x00A79E90
// FUNCTION: fn_16917
UIWindow::~UIWindow() {
  this->Destroy();
  g_windowMgr.UnregisterWindow(this);
  g_windowMgr.ForgetWindowReferences(this);
}

struct WindowActionRunner {
  bool operator()(bool primary, bool secondary, int value, int limit, std::function<void()> primaryAction, std::function<void()> secondaryAction) const;
};

// OFFSET: 0x00A79F80
// FUNCTION: fn_16918
bool WindowActionRunner::operator()(bool primary, bool secondary, int value, int limit, std::function<void()> primaryAction, std::function<void()> secondaryAction) const {
  if (!primary && !secondary) {
    return false;
  }

  if (primary) {
    if (secondary && value > limit) {
      secondaryAction();
    } else {
      primaryAction();
    }
  } else {
    secondaryAction();
  }
  return true;
}

// INLINED
UIWindow* UIWindow::Parent() const {
  return this->parent;
}

// OFFSET: 0x00A82EB0
// FUNCTION: fn_16998
__declspec(noinline) void UIWindow::Resize(int width, int height) {
  delete this->geometry.surface;
  this->geometry.surface = CreateBitmapDC(width, height, true);
  this->geometry.width = width;
  this->geometry.height = height;
  this->Invalidate();
}

// OFFSET: 0x00A82F00
// FUNCTION: fn_16999
void UIWindow::RecordResponse(int response, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

#pragma pack(push, 1)
  struct Response {
    std::uint32_t marker;
    std::uint16_t bytes;
    std::int32_t windowId;
    std::int32_t response;
    std::uint32_t arguments[3];
  };
#pragma pack(pop)
  static_assert(sizeof(Response) == 26);
  char buffer[sizeof(Response)];
  Response& packet = *reinterpret_cast<Response*>(buffer);
  packet.marker = ReplayUiRecordHeader(REPLAY_UI_RESPONSE);
  packet.bytes = sizeof(Response);
  packet.windowId = this->geometry.id;
  packet.response = response;
  packet.arguments[0] = static_cast<std::uint32_t>(b);
  packet.arguments[1] = static_cast<std::uint32_t>(c);
  packet.arguments[2] = static_cast<std::uint32_t>(d);
  Replay::Instance().Record(packet.bytes, &packet, 42, 0);
}

// OFFSET: 0x00A82F80
// FUNCTION: fn_17000
void UIWindow::RecordDrop(int x, int y, const ModeDragState& drag, int target) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  if (g_windowMgr.WindowPolicy(5, this->geometry.id) == 0) {
    return;
  }

  DropRecord packet;
  std::memset(&packet, 0, sizeof(packet));
  packet.marker = ReplayUiRecordHeader(REPLAY_UI_DROP);
  packet.bytes = sizeof(packet);
  packet.windowId = target == -1 ? this->geometry.id : target;
  packet.x = x;
  packet.y = y;
  packet.source = drag.source;
  packet.id = drag.id;
  packet.dragValue = drag.itemValue;
  packet.dragSubValue = drag.price;
  packet.quantity = drag.quantity;
  packet.slot = drag.slot;
  packet.type = drag.type;
  packet.refine = drag.refine;
  packet.identified = drag.identified;
  packet.skillLevel = drag.skillLevel;
  packet.skill = drag.skill;
  std::memcpy(packet.resource, drag.resource.c_str(), static_cast<int>(drag.resource.size()) > 100 ? 100 : drag.resource.size());
  std::memcpy(packet.name, drag.name.c_str(), static_cast<int>(drag.name.size()) > 100 ? 100 : drag.name.size());
  std::memcpy(packet.skillName, drag.skillName.c_str(), static_cast<int>(drag.skillName.size()) > 100 ? 100 : drag.skillName.size());
  std::memcpy(packet.cards, drag.cards, sizeof(packet.cards));
  packet.optionCount = drag.optionCount;
  for (int index = 0; index < 5; ++index) {
    packet.options[index] = drag.options[index];
  }

  Replay::Instance().Record(packet.bytes, &packet, 42, 0);
}

// OFFSET: 0x00A83180
// FUNCTION: fn_17001
int UIWindow::RecordData(std::uint16_t type, std::vector<unsigned char> data) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING || data.empty()) {
    return 0;
  }

  std::uint16_t header[6];
  std::vector<unsigned char> record(data.size() + 6, 0);
  std::memcpy(record.data() + 6, data.data(), data.size());
  header[0] = ID_CC_REPLAYPACKET;
  header[1] = type;
  const std::size_t bytes = record.size();
  unsigned char* buffer = record.data();
  std::memcpy(buffer, header, 4);
  *reinterpret_cast<std::uint16_t*>(buffer + 4) = static_cast<std::uint16_t>(bytes);
  Replay::Instance().RecordPacket(record, 41, 0);
  return static_cast<int>(record.size());
}

// OFFSET: 0x00A83300
// FUNCTION: fn_17002
void UIWindow::RecordValues(int value, int argument1, int argument2, int argument3, int argument4) {
  if (g_replayAnimationScaling != 0 || Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  char buffer[sizeof(ValuesRecord)];
  ValuesRecord& packet = *reinterpret_cast<ValuesRecord*>(buffer);
  packet.marker = ReplayUiRecordHeader(REPLAY_UI_WINDOW_VALUES);
  packet.bytes = sizeof(packet);
  packet.windowId = this->geometry.id;
  packet.value = value;
  packet.arguments[0] = argument1;
  packet.arguments[1] = argument2;
  packet.arguments[2] = argument3;
  packet.arguments[3] = argument4;
  Replay::Instance().Record(packet.bytes, &packet, 42, 0);
}

// OFFSET: 0x00A83390
// FUNCTION: fn_45730
void UIWindow::RecordMessageText(int message, int argument, const char* text) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  MessageTextRecord packet;
  std::memset(packet.text, 0, sizeof(packet.text));
  packet.marker = 0x038C08AEu;
  packet.bytes = sizeof(packet);
  packet.windowId = this->geometry.id;
  packet.message = message;
  packet.argument = argument;
  std::memcpy(packet.text, text, std::min(static_cast<int>(std::strlen(text)), 100));
  Replay::Instance().Record(packet.bytes, &packet, 42, 0);
}

// OFFSET: 0x00A83440
// FUNCTION: fn_17003
void UIWindow::RecordText(int event, const char* text) {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING) {
    return;
  }

  TextRecord packet;
  std::memset(packet.text, 0, sizeof(packet.text));
  packet.marker = ReplayUiRecordHeader(REPLAY_UI_STORE_TITLE);
  packet.bytes = sizeof(packet);
  packet.windowId = this->geometry.id;
  packet.event = event;
  std::memcpy(packet.text, text, std::min(static_cast<int>(std::strlen(text)), 100));
  Replay::Instance().Record(packet.bytes, &packet, 42, 0);
}

// OFFSET: 0x005C4650
// FUNCTION: fn_03571
bool UIWindow::IsFrameWnd() {
  return false;
}

// OFFSET: 0x005C4670
// FUNCTION: fn_03573
bool UIWindow::NeedsFrameRefresh() {
  return false;
}

// OFFSET: 0x00A81D40
// FUNCTION: fn_16987
void UIWindow::Move(int x, int y) {
  this->geometry.Move(x, y);
}

// OFFSET: 0x005C3220
// FUNCTION: fn_03553
bool UIWindow::IsEditable() {
  return false;
}

// OFFSET: 0x005C4510
// FUNCTION: fn_03564
UIWindow* UIWindow::GetEditWindow() {
  return this;
}

// OFFSET: 0x005C45C0
// FUNCTION: fn_03567
bool UIWindow::GetTransBoxInfo(void*) {
  return false;
}

// OFFSET: 0x005C4660
// FUNCTION: fn_03572
bool UIWindow::IsTransmitMouseInput() {
  return false;
}

// OFFSET: 0x005CA050
// FUNCTION: fn_03638
bool UIWindow::CanHitTest() {
  return true;
}

// OFFSET: 0x00A7BB00
// FUNCTION: fn_16933
void UIWindow::DragAndDrop(int, int, std::intptr_t) {
  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x005CA0F0
// FUNCTION: fn_03640
void UIWindow::StoreInfo() {
}

// OFFSET: 0x005C7B40
// FUNCTION: fn_03623
void UIWindow::StoreMoveOrigin() {
}

// OFFSET: 0x005C4680
// FUNCTION: fn_03574
void UIWindow::MoveFromOrigin(int, int) {
}

// OFFSET: 0x005C6070
// FUNCTION: fn_03584
void UIWindow::OnCreate(int, int) {
}

// OFFSET: 0x005C6F10
// FUNCTION: fn_03592
void UIWindow::OnInit() {
}

// OFFSET: 0x005C7340
// FUNCTION: fn_03613
void UIWindow::Grow(int width, int height) {
  this->Resize((this->geometry.width + width), (this->geometry.height + height));
}

// OFFSET: 0x005C6080
// FUNCTION: fn_03585
void UIWindow::OnDestroy() {
}

// OFFSET: 0x005C72D0
// FUNCTION: fn_03606
void UIWindow::OnProcess() {
}

// OFFSET: 0x006006C0
// FUNCTION: fn_04159
void UIWindow::Paint() {
}

// OFFSET: 0x005C7320
// FUNCTION: fn_03611
void UIWindow::OnRun() {
}

// OFFSET: 0x005C7330
// FUNCTION: fn_03612
void UIWindow::OnSize(int, int) {
}

// OFFSET: 0x005C4C70
// FUNCTION: fn_03578
void UIWindow::OnBeginEdit() {
}

// OFFSET: 0x005C6F00
// FUNCTION: fn_03591
void UIWindow::OnFinishEdit(bool) {
}

// OFFSET: 0x005FDA50
// FUNCTION: fn_04116
void UIWindow::OnLBtnDown(int, int) {
}

// OFFSET: 0x005C6F30
// FUNCTION: fn_03594
void UIWindow::OnLBtnDblClk(int, int) {
}

// OFFSET: 0x005C7280
// FUNCTION: fn_03602
void UIWindow::OnMouseMove(int, int) {
}

// OFFSET: 0x005C7260
// FUNCTION: fn_03600
void UIWindow::OnMouseHover(int, int) {
}

// OFFSET: 0x005C7290
// FUNCTION: fn_03603
void UIWindow::OnMouseCheck(int, int) {
}

// OFFSET: 0x00A81D60
// FUNCTION: fn_16988
void UIWindow::ResetCursor(int, int) {
  g_modeMgr.currentMode->SetCursorAction(0);
}

// OFFSET: 0x005C7240
// FUNCTION: fn_03598
void UIWindow::OnLBtnUp(int, int) {
}

// OFFSET: 0x005C7300
// FUNCTION: fn_03609
void UIWindow::OnRBtnDown(int, int) {
}

// OFFSET: 0x005C7310
// FUNCTION: fn_03610
void UIWindow::OnRBtnUp(int, int) {
}

// OFFSET: 0x005C72E0
// FUNCTION: fn_03607
void UIWindow::OnRBtnDblClk(int, int) {
}

// OFFSET: 0x005C73A0
// FUNCTION: fn_03615
void UIWindow::OnWheel(int) {
}

// OFFSET: 0x005C7AB0
// FUNCTION: fn_03620
void UIWindow::RefreshSnap() {
}

// OFFSET: 0x00A83660
// FUNCTION: fn_17005
int UIWindow::SendMsg(UIWindow*, int message, std::intptr_t, std::intptr_t, std::intptr_t, std::intptr_t) {
  switch (message) {
  case UM_DEFPUSH:
    if (this->parent) {
      this->Parent()->SendMsg(this, UM_DEFPUSH, 0, 0, 0, 0);
    }
    break;
  case UM_CANCELPUSH:
    if (this->parent) {
      this->Parent()->SendMsg(this, UM_CANCELPUSH, 0, 0, 0, 0);
    }
    break;
  }

  return 0;
}

// OFFSET: 0x00A81C30
// FUNCTION: fn_16983
void UIWindow::Invalidate() {
  this->m_dirty = 1;
  if (this->parent && this->Parent()->m_cached == 1) {
    this->Parent()->Invalidate();
  }
}

// OFFSET: 0x00A81C50
// FUNCTION: fn_16984
void UIWindow::InvalidateChildren() {
  this->m_dirty = 1;
  this->OnInvalidate();

  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    UIWindow* child = *it;
    if (child->geometry.visible != 0) {
      child->InvalidateChildren();
    }
  }
}

// OFFSET: 0x005C4630
// FUNCTION: fn_03569
void UIWindow::OnInvalidate() {
}

// OFFSET: 0x00A7D6F0
// FUNCTION: fn_16954
std::uint32_t UIWindow::Color() {
  return this->geometry.Color();
}

// OFFSET: 0x00A7B710
// FUNCTION: fn_16931
bool UIWindow::Update(int redraw) {
  if (this->m_dirty == 1) {
    this->Paint();
    this->m_dirty = 0;
    redraw = 1;
  }

  bool changed = false;

  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    UIWindow* child = *it;
    if (child->geometry.visible == 1) {
      changed = child->Update(redraw) || changed;
    }
  }

  if (this->m_cached == 1) {
    if (redraw != 1 && changed != true) {
      return false;
    }

    std::list<RenderCommand*> primitives(this->m_primitives);

    for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
      UIWindow* child = *it;
      if (child->geometry.visible == 1) {
        primitives.push_back(child->DrawPrimitive());
      }
    }

    g_renderer->RenderToTexture(this->geometry.width, this->geometry.height, primitives, this->m_texture);
    if (this->parent != nullptr) {
      return true;
    }
    return false;
  }

  if (!this->parent) {
    return false;
  }

  if (this->parent->m_cached == 0) {
    if (redraw != 1 && changed != true) {
      return false;
    }

    if (this->m_clip != 0) {
      int x = this->geometry.x;
      int width = this->geometry.width;
      int sourceX;
      if (x < 0) {
        width += x;
        sourceX = -x;
        x = 0;
      } else {
        sourceX = 0;
      }

      if (this->parent->geometry.width < (x + width)) {
        width = (this->parent->geometry.width - x);
      }

      int y = this->geometry.y;
      int height = this->geometry.height;
      int sourceY;
      if (y < 0) {
        height += y;
        sourceY = -y;
        y = 0;
      } else {
        sourceY = 0;
      }

      if (this->parent->geometry.height < (y + height)) {
        height = (this->parent->geometry.height - y);
      }

      if (width > 0 && height > 0) {
        this->parent->geometry.surface->CopyFrom(x, y, sourceX, sourceY, width, height, *static_cast<CDCBitmap*>(this->geometry.surface));
      }
    } else {
      this->parent->geometry.surface->BlendFrom(this->geometry.x, this->geometry.y, this->geometry.width, this->geometry.height, *static_cast<CDCBitmap*>(this->geometry.surface));
    }
    return true;
  }

  if (redraw == 1 || changed == true) {
    return true;
  }
  return false;
}

// OFFSET: 0x005C45B0
// FUNCTION: fn_03566
bool UIWindow::GetCustomTransBoxInfo(void*) {
  return false;
}

// OFFSET: 0x005C33D0
// FUNCTION: fn_03556
void UIWindow::DrawTransBox() {
}

// OFFSET: 0x005C4480
// FUNCTION: fn_03560
std::vector<unsigned char> UIWindow::GetReplayData() {
  return std::vector<unsigned char>();
}

// OFFSET: 0x005C4500
// FUNCTION: fn_03563
int UIWindow::GetWindowType() {
  return WINDOW_TYPE_BASIC;
}

// OFFSET: 0x005C7250
// FUNCTION: fn_03599
void UIWindow::OnMouseEnter() {
}

// OFFSET: 0x005C7270
// FUNCTION: fn_03601
void UIWindow::OnMouseLeave() {
}

// OFFSET: 0x00A7FFB0
// FUNCTION: fn_16970
RenderPrimitive* UIWindow::DrawPrimitive() {
  if (this->m_cached == 0) {
    static_cast<CDCBitmap*>(this->geometry.surface)->UploadTexture(this->m_texture);
  }

  RenderPrimitive* primitive = g_renderer->AcquirePrimitive();
  CTexture* const texture = this->m_texture;
  primitive->texture = texture;
  const int textureWidth = static_cast<int>(texture->TextureWidth());
  const int textureHeight = static_cast<int>(texture->TextureHeight());
  primitive->quad[0].x = static_cast<float>(this->geometry.x);
  primitive->quad[0].y = static_cast<float>(this->geometry.y);
  primitive->quad[0].u = g_textureOffsetX / static_cast<float>(textureWidth);
  primitive->quad[0].v = g_textureOffsetY / static_cast<float>(textureHeight);
  RenderVertex& topRight = primitive->quad[1];
  topRight.x = static_cast<float>(this->geometry.x + this->geometry.width);
  topRight.y = static_cast<float>(this->geometry.y);
  topRight.u = (static_cast<float>(this->geometry.width) + g_textureOffsetX) / static_cast<float>(textureWidth);
  topRight.v = g_textureOffsetY / static_cast<float>(textureHeight);
  primitive->quad[2].x = static_cast<float>(this->geometry.x);
  primitive->quad[2].y = static_cast<float>(this->geometry.y + this->geometry.height);
  primitive->quad[2].u = g_textureOffsetX / static_cast<float>(textureWidth);
  primitive->quad[2].v = (static_cast<float>(this->geometry.height) + g_textureOffsetY) / static_cast<float>(textureHeight);
  primitive->quad[3].x = static_cast<float>(this->geometry.x + this->geometry.width);
  primitive->quad[3].y = static_cast<float>(this->geometry.y + this->geometry.height);
  primitive->quad[3].u = (static_cast<float>(this->geometry.width) + g_textureOffsetX) / static_cast<float>(textureWidth);
  primitive->quad[3].v = (static_cast<float>(this->geometry.height) + g_textureOffsetY) / static_cast<float>(textureHeight);

  for (int i = 0; i < 4; ++i) {
    primitive->quad[i].z = 0.000001f;
    primitive->quad[i].rhw = 0.999999f;
    primitive->quad[i].diffuse = this->Color();
  }

  return primitive;
}

// OFFSET: 0x00A81B10
// FUNCTION: fn_16981
UIWindow* UIWindow::HitTest(int x, int y) {
  if (!this->CanHitTest() || this->geometry.visible == 0) {
    return nullptr;
  }

  if (x < this->geometry.x || x >= (this->geometry.x + this->geometry.width) || y < this->geometry.y || y >= (this->geometry.y + this->geometry.height)) {
    return nullptr;
  }

  for (auto child = this->m_children.rbegin(); child != this->m_children.rend(); ++child) {
    UIWindow* hit = (*child)->HitTest((x - this->geometry.x), (y - this->geometry.y));
    if (hit) {
      return hit;
    }
  }

  return this;
}

// OFFSET: 0x00A7C4B0
// FUNCTION: fn_16945
void UIWindow::VisitChildren() {
  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    UIWindow* child = *it;
    if (child) {
      child->VisitChildren();
    }
  }
}

// OFFSET: 0x005C7AC0
// FUNCTION: fn_03621
void UIWindow::ApplySkin(bool) {
}

// OFFSET: 0x00A7A080
// FUNCTION: fn_16920
__declspec(noinline) void UIWindow::AddChild(UIWindow* child) {
  child->parent = this;
  this->m_children.push_back(child);
}

// OFFSET: 0x00A7A0A0
// FUNCTION: fn_16921
void UIWindow::AddChildFront(UIWindow* child) {
  child->parent = this;
  this->m_children.push_front(child);
}

// OFFSET: 0x00A7D870
// FUNCTION: fn_16956
void UIWindow::ToScreen(int& x, int& y) const {
  x += this->geometry.x;
  y += this->geometry.y;

  for (const UIWindow* node = this->parent; node; node = node->parent) {
    x += node->geometry.x;
    y += node->geometry.y;
  }
}

// OFFSET: 0x00A7AA90
// FUNCTION: fn_16925
void UIWindow::PlaceBeside(UIWindow* anchor) {
  if (!anchor) {
    return;
  }

  int x = anchor->geometry.x;
  int y = anchor->geometry.y;
  for (UIWindow* node = anchor->parent; node; node = node->parent) {
    x += node->geometry.x;
    y += node->geometry.y;
  }

  if (this->geometry.width + anchor->geometry.width + x <= g_renderer->viewport.width) {
    x += anchor->geometry.width;
  } else {
    const int rightSpace = g_renderer->viewport.width - anchor->geometry.width - x;
    if (x >= this->geometry.width) {
      x -= this->geometry.width;
    } else if (rightSpace >= x) {
      x = g_renderer->viewport.width - this->geometry.width;
    } else {
      x = 0;
    }
  }

  if (this->geometry.height + y > g_renderer->viewport.height) {
    y = g_renderer->viewport.height - this->geometry.height;
  }

  int parentX = 0;
  int parentY = 0;
  for (UIWindow* node = this->parent; node; node = node->parent) {
    parentX += node->geometry.x;
    parentY += node->geometry.y;
  }
  this->Move(x - parentX, y - parentY);
}

// INLINED
static __forceinline void MoveWindowToScreenPosition(UIWindow* window, int x, int y) {
  int parentX;
  int parentY;
  WindowScreenPosition(window->parent, parentX, parentY);
  window->Move(static_cast<unsigned>(x) - parentX, static_cast<unsigned>(y) - parentY);
}

// INLINED
static __forceinline bool MoveWindowHorizontally(bool canMoveLeft, bool canMoveRight, int left, int right, std::function<void()> moveLeft, std::function<void()> moveRight) {
  if (!canMoveLeft && !canMoveRight) {
    return false;
  }

  if (canMoveLeft) {
    if (canMoveRight) {
      if (left > right) {
        moveRight();
        return true;
      }
      moveLeft();
      return true;
    }
    moveLeft();
    return true;
  }
  moveRight();
  return true;
}

// OFFSET: 0x00A7AB50
// FUNCTION: fn_45626
bool UIWindow::CalculateUIPosNearSide(UIWindow* anchor) {
  if (!anchor) {
    return false;
  }

  const auto screenPosition = [](const UIWindow* window) {
    POINT position{window->geometry.x, window->geometry.y};
    for (const UIWindow* parent = window->parent; parent; parent = parent->parent) {
      position.x += parent->geometry.x;
      position.y += parent->geometry.y;
    }
    return position;
  };
  const POINT windowPos = screenPosition(this);
  const POINT anchorPos = screenPosition(anchor);
  int windowBounds[4] = {windowPos.x, windowPos.y, this->geometry.width + windowPos.x, this->geometry.height + windowPos.y};
  int anchorBounds[4] = {anchorPos.x, anchorPos.y, anchor->geometry.width + anchorPos.x, anchor->geometry.height + anchorPos.y};
  if (!WindowBoundsOverlap(windowBounds, anchorBounds)) {
    return false;
  }

  const int left = anchorBounds[0] - this->geometry.width >= 0 ? windowBounds[2] - anchorBounds[0] : 0;
  const int right = anchorBounds[2] + this->geometry.width <= g_renderer->viewport.width ? anchorBounds[2] - windowBounds[0] : 0;
  const int top = anchorBounds[1] - this->geometry.height >= 0 ? windowBounds[3] - anchorBounds[1] : 0;
  const int bottom = anchorBounds[3] + this->geometry.height <= g_renderer->viewport.height ? anchorBounds[3] - windowBounds[1] : 0;

  const int nearestHorizontal = left > 0 ? (right > 0 ? std::min(left, right) : left) : (right > 0 ? right : 999999);
  const bool canMoveAbove = top > 0;
  const bool canMoveBelow = bottom > 0;
  const int nearestVertical = canMoveAbove ? (canMoveBelow ? std::min(top, bottom) : top) : (canMoveBelow ? bottom : 999999);
  const auto moveLeftAction = [this, &anchorBounds, &windowBounds] {
    MoveWindowToScreenPosition(this, static_cast<unsigned>(anchorBounds[0]) - this->geometry.width, windowBounds[1]);
  };
  const auto moveRightAction = [this, &anchorBounds, &windowBounds] {
    MoveWindowToScreenPosition(this, anchorBounds[2], windowBounds[1]);
  };
  const auto moveAboveAction = [this, &windowBounds, &anchorBounds] {
    MoveWindowToScreenPosition(this, windowBounds[0], static_cast<unsigned>(anchorBounds[1]) - this->geometry.height);
  };
  const auto moveBelowAction = [this, &windowBounds, &anchorBounds] {
    MoveWindowToScreenPosition(this, windowBounds[0], anchorBounds[3]);
  };
  const WindowActionRunner runWindowAction{};
  if (nearestHorizontal < nearestVertical) {
    if (MoveWindowHorizontally(left > 0, right > 0, left, right, moveLeftAction, moveRightAction)) {
      return true;
    }
    return runWindowAction(canMoveAbove, canMoveBelow, top, bottom, moveAboveAction, moveBelowAction);
  }
  if (runWindowAction(canMoveAbove, canMoveBelow, top, bottom, moveAboveAction, moveBelowAction)) {
    return true;
  }
  return MoveWindowHorizontally(left > 0, right > 0, left, right, moveLeftAction, moveRightAction);
}

// OFFSET: 0x00A81A30
// FUNCTION: fn_16979
UIWindow* UIWindow::FindUid(std::uint32_t uid) {
  if (uid == this->m_uid) {
    return this;
  }

  for (UIWindow* child : this->m_children) {
    if (UIWindow* found = child->FindUid(uid)) {
      return found;
    }
  }

  return nullptr;
}

// OFFSET: 0x00A7D6D0
// FUNCTION: fn_16953
UIWindow* UIWindow::Root() {
  UIWindow* root = this;

  while (root->parent) {
    root = root->parent;
  }

  return root;
}

// OFFSET: 0x00A7ED50
// FUNCTION: fn_16960
UIWindow* UIWindow::NextFocusable(UIWindow* child) {
  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    if (*it == child && (*it)->IsEditable()) {
      for (++it; it != this->m_children.end(); ++it) {
        if ((*it)->IsEditable()) {
          return *it;
        }
      }

      return nullptr;
    }
  }

  return nullptr;
}

// OFFSET: 0x00A7FF30
// FUNCTION: fn_16969
UIWindow* UIWindow::PreviousFocusable(UIWindow* child) {
  for (auto it = this->m_children.rbegin(); it != this->m_children.rend(); ++it) {
    if (*it == child && (*it)->IsEditable()) {
      for (++it; it != this->m_children.rend(); ++it) {
        if ((*it)->IsEditable()) {
          return *it;
        }
      }

      return nullptr;
    }
  }

  return nullptr;
}

// OFFSET: 0x00A82DD0
// FUNCTION: fn_16995
void UIWindow::DeleteChildren() {
  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    UIWindow* child = *it;
    delete child;
  }

  this->m_children.clear();
}

// OFFSET: 0x00A82E30
// FUNCTION: fn_16996
void UIWindow::ClearChildren(bool destroy) {
  if (destroy) {
    this->DeleteChildren();
  } else {
    this->m_children.clear();
  }
}

// OFFSET: 0x00A82E50
// FUNCTION: fn_16997
void UIWindow::RemoveChild(UIWindow* child, unsigned char destroy) {
  if (!child) {
    return;
  }

  const auto entry = std::find(this->m_children.begin(), this->m_children.end(), child);
  if (entry == this->m_children.end()) {
    return;
  }

  if (destroy == 1) {
    g_windowMgr.DeferDeletion(child);
  }

  this->m_children.erase(entry);
}

// OFFSET: 0x00A81CC0
// FUNCTION: fn_16986
int UIWindow::Contains(const UIWindow* window) const {
  if (!window) {
    return 0;
  }

  if (window == this) {
    return 1;
  }

  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    UIWindow* child = *it;
    if (child->Contains(window)) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00A7B3F0
// FUNCTION: fn_16926
void UIWindow::ResetStates() {
  this->geometry.state = 0;
  this->Invalidate();

  for (auto it = this->m_children.begin(); it != this->m_children.end(); ++it) {
    (*it)->ResetStates();
  }
}

// OFFSET: 0x00A7B430
// FUNCTION: fn_16927
__declspec(noinline) void UIWindow::ClearSurface(std::uint32_t color) {
  if (this->geometry.surface) {
    this->geometry.surface->Fill(nullptr, color);
  }
}

// OFFSET: 0x00A7B470
// FUNCTION: fn_16929
__declspec(noinline) void UIWindow::SetSize(int width, int height) {
  delete this->geometry.surface;
  this->geometry.surface = CreateBitmapDC(width, height, true);
  this->geometry.width = width;
  this->geometry.height = height;
  this->Invalidate();
  this->OnCreate(width, height);
  this->OnSize(width, height);
  this->OnInit();
}

// INLINED
__declspec(noinline) void UIWindow::DrawBitmap(int x, int y, const BitmapImage* image, bool transparent) {
  if (!this->geometry.surface || !image) {
    return;
  }

  static_cast<CDCBitmap*>(this->geometry.surface)->SetAlpha(image->alpha != 0);
  this->geometry.surface->Copy(x, y, image->width, image->height, image->pixels, transparent);
}

// OFFSET: 0x00A7BB60
// FUNCTION: fn_16935
__declspec(noinline) void UIWindow::DrawBitmap(int x, int y, CBitmapRes* bitmap, int transparent) {
  if (!this->geometry.surface || !bitmap) {
    return;
  }

  static_cast<CDCBitmap*>(this->geometry.surface)->SetAlpha(bitmap->image.alpha != 0);
  this->geometry.surface->Copy(x, y, bitmap->image.width, bitmap->image.height, bitmap->image.pixels, transparent);
}

// OFFSET: 0x00A80580
// FUNCTION: fn_16975
int UIWindow::TextWidth(const char* text, unsigned bytes, int family, int height, unsigned char bold, unsigned char italic
) {
  if (!text) {
    return 0;
  }

  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
    if (!bytes) {
      return 0;
    }
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, italic);
  SIZE size;
  context.Measure(text, bytes, &size);
  return size.cx;
}

// OFFSET: 0x00A7D760
// FUNCTION: fn_16955
int UIWindow::ColoredTextWidth(const char* text, unsigned bytes, int family, int height, unsigned char bold) {
  if (!text) {
    return 0;
  }

  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
    if (!bytes) {
      return 0;
    }
  }

  int width = this->TextWidth(text, bytes, family, height, bold, 0);
  std::uint32_t color = 0;
  if (ParseColorCode(SegmentEnd(text, text + bytes), color) && color) {
    width += (3 - this->TextWidth("^000000", 7, 0, 12, 0, 0)) * 2;
  }

  return width;
}

// OFFSET: 0x00A84360
// FUNCTION: fn_17009
__declspec(noinline) void UIWindow::DrawTextAt(int x, int y, const char* text, int bytes, int family, int height, std::uint32_t color, unsigned char bold,
  unsigned char italic
) {
  if (!bytes) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, italic);
  context.SetColor(color);
  context.Draw(x, y, text, bytes);
}

// OFFSET: 0x00A84590
// FUNCTION: fn_17011
void UIWindow::DrawVerticalText(int x, int y, const char* text, unsigned bytes, int family, int height, std::uint32_t color, unsigned char bold) {
  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
  }

  const char* const end = text + bytes;
  int widest = 0;
  const char* current = text;
  const char* const marker = text + TextContext::Marker(text, static_cast<unsigned>(end - text));
  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  context.SetColor(color);
  SIZE size;
  while (current < end) {
    const char* const next = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    context.Measure(current, static_cast<int>(next - current), &size);
    current = next;
    if (widest < size.cx) {
      widest = size.cx;
    }
  }

  if (marker && *marker) {
    text = marker + 3;
  }

  while (text < end) {
    const char* const next = CharNextExA(static_cast<WORD>(g_textCodePage), text, 0);
    context.Measure(text, static_cast<int>(next - text), &size);
    context.Draw(x + (widest - size.cx) / 2, y, text, static_cast<int>(next - text));
    text = next;
    y += size.cy;
  }
}

// OFFSET: 0x00A847C0
// FUNCTION: fn_17012
void UIWindow::DrawCenteredText(int x, int y, const char* text, int width, int family, int height, std::uint32_t color, unsigned char bold) {
  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  context.SetColor(color);
  if (!width) {
    context.Draw(x, y, text, static_cast<int>(std::strlen(text)));
  } else {
    SIZE size;
    context.Measure(text, static_cast<int>(std::strlen(text)), &size);
    context.Draw(static_cast<int>((width - size.cx) * 0.5 + x), y, text, static_cast<int>(std::strlen(text)));
  }
}

// OFFSET: 0x00A860C0
// FUNCTION: fn_17018
void UIWindow::DrawCenteredOutlinedText(
  int x, int y, const char* text, int width, int bytes, std::uint32_t color, std::uint32_t outline, int family, int height, unsigned char bold
) {
  if (bytes == 0) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  SIZE size;
  context.Measure(text, static_cast<int>(std::strlen(text)), &size);
  const int left = static_cast<int>((width - size.cx) * 0.5f + x);
  context.SetColor(outline);
  context.Draw(left - 1, y, text, bytes);
  context.Draw(left + 1, y, text, bytes);
  context.Draw(left, y - 1, text, bytes);
  context.Draw(left, y + 1, text, bytes);
  context.SetColor(color);
  context.Draw(left, y, text, bytes);
}

// OFFSET: 0x00A86200
// FUNCTION: fn_17019
void UIWindow::DrawRightOutlinedText(
  int right, int y, const char* text, int bytes, std::uint32_t color, std::uint32_t outline, int family, int height,
  unsigned char bold
) {
  if (bytes == 0) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  SIZE size;
  context.Measure(text, static_cast<int>(std::strlen(text)), &size);
  const int left = right - size.cx;
  context.SetColor(outline);
  context.Draw(left - 1, y, text, bytes);
  context.Draw(left + 1, y, text, bytes);
  context.Draw(left, y - 1, text, bytes);
  context.Draw(left, y + 1, text, bytes);
  context.SetColor(color);
  context.Draw(left, y, text, bytes);
}

// OFFSET: 0x00A86320
// FUNCTION: fn_17020
void UIWindow::DrawVerticalOutlinedText(
  int x, int y, const char* text, int bytes, std::uint32_t color, std::uint32_t outline, int family, int height, unsigned char bold
) {
  if (bytes == 0) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  SIZE size;
  context.Measure(text, bytes, &size);
  context.SetColor(outline);
  context.Draw(x + size.cy - 1, y, text, bytes);
  context.Draw(x + size.cy + 1, y, text, bytes);
  context.Draw(x + size.cy, y - 1, text, bytes);
  context.Draw(x + size.cy, y + 1, text, bytes);
  context.SetColor(color);
  context.Draw(x + size.cy, y, text, bytes);
}

// OFFSET: 0x00A86440
// FUNCTION: fn_17021
void UIWindow::DrawRightAlignedText(int right, int y, const char* text, int bytes, int family, int height, std::uint32_t color, unsigned char bold) {
  if (bytes == 0) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  SIZE size;
  context.Measure(text, static_cast<int>(std::strlen(text)), &size);
  context.SetColor(color);
  context.Draw(right - size.cx, y, text, bytes);
}

// OFFSET: 0x00A86510
// FUNCTION: fn_17022
void UIWindow::DrawShadowedText(
  int x, int y, const char* text, int bytes, std::uint32_t color, std::uint32_t shadow, int family, int height, unsigned char bold
) {
  if (bytes == 0) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  context.SetColor(shadow);
  context.Draw(x + 1, y + 1, text, bytes);
  context.SetColor(color);
  context.Draw(x, y, text, bytes);
}

// OFFSET: 0x00A865E0
// FUNCTION: fn_17023
void UIWindow::DrawFormattedText(int x, int y, const std::string& text, int width, int align, int family, int height, std::uint32_t color, unsigned char bold) {
  const int textWidth = this->FormattedTextWidth(text, family, height, bold);
  int drawWidth = width;
  if (!drawWidth) {
    drawWidth = textWidth;
  }

  int drawX = x;
  switch (align) {
  case TA_RIGHT:
    drawX -= textWidth;
    break;
  case TA_CENTER:
    drawX = static_cast<int>((drawWidth - textWidth) * g_depthAverageHalf + drawX);
    break;
  }

  int offset = 0;
  unsigned char currentBold = bold;
  const char* current = text.c_str();
  const std::size_t length = std::strlen(current);
  const char* const end = current + length;

  while (end != current) {
    if (*current == '^') {
      if (current[1] == 'b') {
        currentBold = 1;
        current += 2;
        continue;
      }

      if (current[1] == '/' && current[2] == 'b') {
        currentBold = bold;
        current += 3;
        continue;
      }

      char code[7] = {};
      strncpy_s(code, sizeof(code), current + 1, 6);
      char* parsed = nullptr;
      const DWORD value = std::strtol(code, &parsed, 16);
      if (parsed - code == 6) {
        color = RGB(GetBValue(value), GetGValue(value), GetRValue(value));
        current += 7;
        continue;
      }
    }

    const char* const next = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    const int advance = this->TextWidth(std::string(current, next).c_str(), 0, family, height, currentBold, 0);

    {
      const std::string character(current, next);
      const char* const drawn = character.c_str();
      const int bytes = static_cast<int>(std::strlen(drawn));
      TextContext context(*this->geometry.surface);
      context.SetFont(family, height, currentBold, 0);
      context.SetColor(color);
      context.Draw(drawX + offset, y, drawn, bytes);
    }

    offset += advance;
    if (offset > drawWidth) {
      break;
    }

    current = next;
  }
}

// OFFSET: 0x00A869C0
// FUNCTION: fn_17024
void UIWindow::DrawEmboldenedText(int x, int y, const char* text, std::uint32_t color, std::uint32_t secondColor, int bytes, int family, int height) {
  if (bytes == 0) {
    bytes = static_cast<int>(std::strlen(text));
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, 0, 0);
  context.SetColor(color);
  context.Draw(x, y, text, bytes);
  context.SetColor(secondColor);
  context.Draw(x - 1, y, text, bytes);
}

// OFFSET: 0x00A7C470
// FUNCTION: fn_16944
void UIWindow::FlushPrimitives() {
  for (auto it = this->m_overlayPrimitives.begin(); it != this->m_overlayPrimitives.end(); ++it) {
    static_cast<CRendererDX9*>(g_renderer)->Submit(*it, 513);
  }

  this->m_overlayPrimitives.clear();
}

// OFFSET: 0x00A7B450
// FUNCTION: fn_16928
void UIWindow::FillSurface(std::uint32_t color, const RECT* rectangle) {
  if (this->geometry.surface) {
    this->geometry.surface->Fill(rectangle, color);
  }
}

// OFFSET: 0x00A7BB20
// FUNCTION: fn_16934
void UIWindow::DrawBitmapScaled(int x, int y, int width, int height, const CBitmapRes* bitmap, int option) {
  if (!this->geometry.surface || !bitmap) {
    return;
  }

  this->geometry.surface->ScaleCopy(x, y, bitmap->image.width, bitmap->image.height, width, height, bitmap->image.pixels, option);
}

// OFFSET: 0x00A7BBB0
// FUNCTION: fn_16936
void UIWindow::DrawBitmapRegion(int x, int y, CBitmapRes* bitmap, bool transparent, bool whole, int left, int top, int right, int bottom) {
  if (!this->geometry.surface || !bitmap) {
    return;
  }

  static_cast<CDCBitmap*>(this->geometry.surface)->SetAlpha(bitmap->image.alpha != 0);
  if (whole) {
    this->geometry.surface->CopyRegion(x, y, 0, 0, bitmap->image.width, bitmap->image.height, bitmap->image.pixels, bitmap->image.width, bitmap->image.height, transparent, false);
  } else {
    this->geometry.surface->CopyRegion(x, y, left, top, right, bottom, bitmap->image.pixels, bitmap->image.width, bitmap->image.height, transparent, false);
  }
}

// OFFSET: 0x00A7BDD0
// FUNCTION: fn_16939
void UIWindow::DrawAuxiliaryScaled(int mode, int x, int y, int width, int height, CBitmapRes* bitmap, int option, bool rebuild) {
  if (!this->geometry.surface || !bitmap) {
    return;
  }

  if (rebuild) {
    bitmap->ClearAuxiliary();
  }

  bitmap->CreateAuxiliary(mode);
  if (bitmap->image.auxiliary) {
    this->geometry.surface->ScaleCopy(
      x, y, bitmap->image.width, bitmap->image.height, width, height, static_cast<const std::uint32_t*>(bitmap->image.auxiliary), option
    );
  }
}

// OFFSET: 0x00A7BE30
// FUNCTION: fn_16940
void UIWindow::DrawAuxiliary(int mode, int x, int y, CBitmapRes* bitmap, int transparent, bool rebuild) {
  if (!this->geometry.surface || !bitmap) {
    return;
  }

  if (rebuild) {
    bitmap->ClearAuxiliary();
  }

  bitmap->CreateAuxiliary(mode);
  if (bitmap->image.auxiliary) {
    this->geometry.surface->Copy(x, y, bitmap->image.width, bitmap->image.height, static_cast<const std::uint32_t*>(bitmap->image.auxiliary), transparent);
  }
}

// OFFSET: 0x00A7BE90
// FUNCTION: fn_16941
void UIWindow::DrawAmount(int amount, std::string text, int x, int y) {
  COLORREF color;
  COLORREF shadow;
  bool outlined = true;

  if (amount >= 1000000000) {
    color = 0x7F00FF;
    shadow = 0xFF;
  } else if (amount >= 100000000) {
    color = 0x64C8C8;
    shadow = 0;
  } else if (amount >= 10000000) {
    color = 0xFF;
    outlined = false;
  } else if (amount >= 1000000) {
    color = 0xFF00;
    shadow = 0;
  } else if (amount >= 100000) {
    color = 0xFF0000;
    outlined = false;
  } else if (amount >= 10000) {
    color = 0xFF1EFF;
    outlined = false;
  } else if (amount >= 1000) {
    color = 0xFFFF;
    shadow = 0xFF;
  } else if (amount >= 100) {
    color = 0xFFFF00;
    shadow = 16711680;
  } else if (amount >= 10) {
    color = 0xC800C8;
    shadow = 16711680;
  } else {
    color = 0xFFFF00;
    shadow = 0;
  }

  if (!outlined) {
    const char* str = text.c_str();
    const int length = static_cast<int>(std::strlen(str));
    TextContext context(*this->geometry.surface);
    context.SetFont(0, 12, 0, 0);
    context.SetColor(color);
    context.Draw(x, y, str, length);
  } else {
    this->DrawEmboldenedText(x, y, text.c_str(), color, shadow, 0, 0, 12);
  }
}

// OFFSET: 0x00A80170
// FUNCTION: fn_16971
int UIWindow::TextHeight(const char* text, unsigned bytes, int family, int height, unsigned char bold, unsigned char italic
) {
  if (!text) {
    return 0;
  }

  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
    if (!bytes) {
      return 0;
    }
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, italic);
  SIZE size;
  context.Measure(text, bytes, &size);
  return size.cy;
}

// OFFSET: 0x00A80230
// FUNCTION: fn_16972
int UIWindow::VerticalTextHeight(const char* text, unsigned bytes, int family, int height, unsigned char bold) {
  if (!text) {
    return 0;
  }

  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
    if (!bytes) {
      return 0;
    }
  }

  const char* end = text + bytes;
  int total = 0;
  const char* marker = text + TextContext::Marker(text, static_cast<unsigned>(end - text));
  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, 0);
  if (marker && *marker) {
    text = marker + 3;
  }

  SIZE size;
  while (text < end) {
    const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), text, 0);
    context.Measure(text, static_cast<int>(next - text), &size);
    total += size.cy;
    text = next;
  }

  return total;
}

// OFFSET: 0x00A80340
// FUNCTION: fn_16973
SIZE UIWindow::TextSize(const char* text, unsigned bytes, int family, int height, unsigned char bold, unsigned char italic
) {
  SIZE size;
  size.cx = 0;
  size.cy = 0;
  if (!text) {
    return size;
  }

  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
    if (!bytes) {
      return size;
    }
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, italic);
  context.Measure(text, bytes, &size);
  return size;
}

// OFFSET: 0x00A80430
// FUNCTION: fn_16974
SIZE UIWindow::VerticalTextSize(const char* text, unsigned bytes, int family, int height, unsigned char bold, unsigned char italic
) {
  SIZE size;
  size.cx = 0;
  size.cy = 0;
  if (!text) {
    return size;
  }

  if (!bytes) {
    bytes = static_cast<unsigned>(std::strlen(text));
    if (!bytes) {
      return size;
    }
  }

  TextContext context(*this->geometry.surface);
  context.SetFont(family, height, bold, italic);
  const char* end = text + bytes;
  const char* marker = text + TextContext::Marker(text, static_cast<unsigned>(end - text));
  if (marker && *marker) {
    text = marker + 3;
  }

  while (text < end) {
    SIZE part;
    part.cx = 0;
    part.cy = 0;
    const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), text, 0);
    context.Measure(text, static_cast<int>(next - text), &part);
    if (size.cx < part.cx) {
      size.cx = part.cx;
    }

    size.cy += part.cy;
    text = next;
  }

  return size;
}

// OFFSET: 0x00A80640
// FUNCTION: fn_16976
int UIWindow::FormattedTextWidth(std::string text, int family, int height, unsigned char bold) {
  int total = 0;
  unsigned char currentBold = bold;
  const char* current = text.c_str();
  const char* end = current + std::strlen(current);

  while (current != end) {
    if (*current == '^') {
      if (current[1] == 'b') {
        currentBold = 1;
        current += 2;
        continue;
      }

      if (current[1] == '/' && current[2] == 'b') {
        currentBold = bold;
        current += 3;
        continue;
      }

      char color[7] = {};
      strncpy_s(color, sizeof(color), current + 1, 6);
      char* parsed = nullptr;
      std::strtol(color, &parsed, 16);
      if (parsed - color == 6) {
        current += 7;
        continue;
      }
    } else if (current[1] == '\\' && current[2] == 'n') {
      current += 2;
      continue;
    }

    const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    const int width = this->TextWidth(std::string(current, next).c_str(), 0, family, height, currentBold, 0);
    total += width;
    current = next;
  }

  return total;
}

// OFFSET: 0x00A7F510
// FUNCTION: fn_16963
const std::string UIWindow::DisplayItemTextTag(const std::string& text) {
  return DisplayTextTag(text, g_itemTagBegin, g_itemTagEnd);
}

// OFFSET: 0x00A7F580
// FUNCTION: fn_16964
const std::string UIWindow::DisplayNavigationTextTag(const std::string& text) {
  return DisplayTextTag(text, g_naviTagBegin, g_naviTagEnd);
}

// OFFSET: 0x00A7F5F0
// FUNCTION: fn_16965
const std::string UIWindow::DisplayQuestTextTag(const std::string& text) {
  return DisplayTextTag(text, g_questTagBegin, g_questTagEnd);
}

// OFFSET: 0x00A7F660
// FUNCTION: fn_16966
const std::string UIWindow::DisplayTextTag(const std::string& source, const std::string& begin, const std::string& end) {
  std::string text = source;
  int position = static_cast<int>(text.find(begin));

  if (position == -1) {
    return source;
  }

  std::string result("");

  do {
    if (position > 0) {
      result += text.substr(0, position);
    }

    position += static_cast<int>(begin.size());
    std::string tail = text.substr(position);
    const int close = static_cast<int>(tail.find(end));

    if (close != -1) {
      result += tail.substr(0, close);
      text = tail.substr(close + end.size());
      position = static_cast<int>(text.find(begin));
    }
  } while (position != -1);

  return result + text;
}

// OFFSET: 0x00A7FE50
// FUNCTION: fn_16967
const std::string UIWindow::DisplayTipBoxTextTag(const std::string& text) {
  return DisplayTextTag(text, g_tipBoxTagBegin, g_tipBoxTagEnd);
}

// OFFSET: 0x00A7FEC0
// FUNCTION: fn_16968
const std::string UIWindow::DisplayUrlTextTag(const std::string& text) {
  return DisplayTextTag(text, g_urlTagBegin, g_urlTagEnd);
}

// OFFSET: 0x00A80880
// FUNCTION: fn_16977
std::string UIWindow::FitDisplayText(int width, const char* text, int family, int height, unsigned char bold) {
  std::string display = DisplayUrlTextTag(text);
  {
    const std::string label = DisplayNavigationTextTag(display);
    display = label;
  }
  {
    const std::string label = DisplayTipBoxTextTag(display);
    display = label;
  }
  {
    const std::string label = DisplayItemTextTag(display);
    display = label;
  }
  display = RemoveTextLinkInfo(display);

  if (g_windowMgr.chatWnd) {
    display = g_windowMgr.chatWnd->ConvertChat(display);
  }

  NavigationLinkParser* parser = g_navigationLinkParser;
  display = parser->DisplayNavigationLink(display);
  {
    const std::string label = DisplayQuestTextTag(display);
    display = label;
  }

  int extent = this->TextWidth(display.c_str(), 0, family, height, bold, 0);
  this->TextWidth("...", 3, family, height, bold, 0);

  if (width >= extent) {
    return display;
  } else {
    std::string fitted(display);
    std::wstring remaining(ATL::CA2WEX<128>(display.c_str(), CP_THREAD_ACP));

    while (width < extent) {
      if (remaining.size() <= 1) {
        fitted = std::string(ATL::CW2AEX<128>(remaining.c_str(), CP_THREAD_ACP)) + "...";
        break;
      }

      if (remaining.size() >= 2) {
        if ((remaining[remaining.size() - 2] & 0x80) != 0 && (remaining[remaining.size() - 1] & 0x80) != 0) {
          remaining.resize(remaining.size() - 2);
        } else {
          remaining.resize(remaining.size() - 1);
        }
      }

      fitted = std::string(ATL::CW2AEX<128>(remaining.c_str(), CP_THREAD_ACP)) + "...";
      extent = this->TextWidth(fitted.c_str(), 0, family, height, bold, 0);
    }

    return fitted;
  }
}

// OFFSET: 0x00A81400
// FUNCTION: fn_16978
std::string UIWindow::FitVerticalDisplayText(int height, const char* text, int family, int fontHeight, unsigned char bold) {
  std::string display = DisplayUrlTextTag(text);
  {
    const std::string label = DisplayNavigationTextTag(display);
    display = label;
  }
  {
    const std::string label = DisplayTipBoxTextTag(display);
    display = label;
  }
  {
    const std::string label = DisplayItemTextTag(display);
    display = label;
  }
  display = RemoveTextLinkInfo(display);

  if (g_windowMgr.chatWnd) {
    display = g_windowMgr.chatWnd->ConvertChat(display);
  }

  NavigationLinkParser* parser = g_navigationLinkParser;
  display = parser->DisplayNavigationLink(display);
  {
    const std::string label = DisplayQuestTextTag(display);
    display = label;
  }

  if (height >= this->VerticalTextHeight(display.c_str(), display.size(), family, fontHeight, bold)) {
    return display;
  } else {
    const char* begin = display.c_str();
    std::size_t length = display.size();
    std::string fitted(display);
    int extent;

    do {
      fitted.resize(length);
      fitted += ".";

      if (CountCharacters(static_cast<WORD>(g_textCodePage), begin, begin + length) <= 1) {
        break;
      }

      extent = this->VerticalTextHeight(fitted.c_str(), fitted.size(), family, fontHeight, bold);
      length = CharPrevExA(static_cast<WORD>(g_textCodePage), begin, begin + length, 0) - begin;
    } while (height < extent);

    return fitted;
  }
}

// OFFSET: 0x00A81E10
// FUNCTION: fn_16991
const char* UIWindow::TruncateText(const char* text, int maxBytes) {
  if (!text) {
    return nullptr;
  }

  if (static_cast<int>(std::strlen(text)) > maxBytes) {
    int bytes = 0;
    const char* current = text;
    const char* end = text + std::strlen(text);
    while (current < end) {
      const int previous = bytes;
      const char* last = current;
      current = g_serverLanguage->NextChar(current, static_cast<int>(end - current));
      bytes += static_cast<int>(current - last);
      if (bytes > maxBytes) {
        bytes = previous;
        break;
      }
    }

    if (bytes > 0) {
      char* buffer = new char[bytes + 1];
      std::memcpy(buffer, text, bytes);
      char* terminator = buffer + bytes;
      *terminator = '\0';
      // GLOBAL: gl_25070
      static std::string truncated = "";
      truncated = buffer;
      delete[] buffer;
      return truncated.c_str();
    }
  }
  return text;
}

// OFFSET: 0x00A81FD0
// FUNCTION: fn_16992
void UIWindow::WrapTextWithBreaks(const char* text, std::vector<std::string>* lines, std::vector<bool>* breaks, int width) {
  if (!text) {
    return;
  }

  const int totalWidth = this->TextWidth(text, 0, 0, 12, 0, 0);
  const int length = static_cast<int>(std::strlen(text));
  if (totalWidth > 0) {
    int offset = 0;
    while (offset < length) {
      int bytes = 0;
      int lineWidth = 0;
      bool newline = false;
      const char* start = text + offset;
      const char* current = text + offset;
      const char* end = text + offset + std::strlen(text + offset);
      while (current < end) {
        newline = false;
        const char* last = current;
        current = g_serverLanguage->NextChar(current, static_cast<int>(end - current));
        int characterBytes = static_cast<int>(current - last);
        lineWidth += this->TextWidth(last, characterBytes, 0, 12, 0, 0);
        bytes += characterBytes;
        if (characterBytes == 1) {
          if (last[0] == '\r') {
            newline = true;
            ++bytes;
            break;
          }
        }
        if (lineWidth > width) {
          bytes -= characterBytes;
          break;
        }
      }

      if (bytes > 0) {
        char* buffer = new char[bytes + 1];
        std::memcpy(buffer, start, bytes);
        buffer[bytes] = '\0';
        lines->push_back(buffer);
        delete[] buffer;
        if (newline) {
          breaks->push_back(true);
        } else {
          breaks->push_back(false);
        }
        offset += bytes;
      }
    }
  }
}

// OFFSET: 0x00A82310
// FUNCTION: fn_16993
void UIWindow::WrapPixelText(const char* text, std::vector<std::string>& lines, int width) {
  if (!text) {
    return;
  }

  const int totalWidth = this->TextWidth(text, 0, 0, 12, 0, 0);
  const int bytes = static_cast<int>(std::strlen(text));
  int row = 0;
  if (totalWidth <= 0) {
    return;
  }

  int offset = 0;
  if (bytes <= 0) {
    return;
  }

  while (offset < bytes) {
    if (row > 1000) {
      return;
    }
    ++row;

    int step = 0;
    int extent = 0;
    int count = 0;
    const char* begin = text + offset;
    const char* current = text + offset;
    const char* end = text + std::strlen(begin) + offset;
    bool newline = false;

    for (; current < end;) {
      const int previous = count;
      if (step > 1000) {
        break;
      }
      ++step;
      newline = false;
      const char* glyphStart = current;
      current = g_serverLanguage->NextChar(glyphStart, static_cast<int>(end - glyphStart));
      const int length = static_cast<int>(current - glyphStart);

      extent = (extent + this->TextWidth(glyphStart, length, 0, 12, 0, 0));
      count = (count + length);

      if (length == 1 && (*glyphStart == '\r' || *glyphStart == '\n')) {
        this->TextWidth("\n", 1, 0, 12, 0, 0);
        newline = true;

        if (glyphStart + 1 < end && glyphStart[1] == '\n') {
          ++count;
        }

        break;
      }

      if (*glyphStart == '^') {
        struct Rgb {
          unsigned char red;
          unsigned char green;
          unsigned char blue;
        };
        Rgb rgb;
        rgb.blue = static_cast<unsigned char>(g_hexDigits[glyphStart[5]] * 16 + g_hexDigits[glyphStart[6]]);
        rgb.green = static_cast<unsigned char>(g_hexDigits[glyphStart[3]] * 16 + g_hexDigits[glyphStart[4]]);
        rgb.red = static_cast<unsigned char>(g_hexDigits[glyphStart[1]] * 16 + g_hexDigits[glyphStart[2]]);
        const unsigned int color = (((rgb.blue << 8) | rgb.green) << 8) | rgb.red;

        if (color != 0) {
          extent = (extent - this->TextWidth("^000000", 7, 0, 12, 0, 0));
        } else {
          char* code = new char[8];
          std::memcpy(code, glyphStart, 7);
          code[7] = '\0';

          if (std::strcmp(code, "^000000") == 0) {
            extent = (extent - this->TextWidth("^000000", 7, 0, 12, 0, 0));
          }

          delete[] code;
        }
      }

      if (*glyphStart == '[') {
        const auto* close = _mbsstr(reinterpret_cast<const unsigned char*>(glyphStart), reinterpret_cast<const unsigned char*>("]"));

        if (close) {
          const auto closeOffset = reinterpret_cast<const char*>(close) - glyphStart;
          const int bracketBytes = static_cast<int>(closeOffset) + 1;
          const int bracketWidth = this->TextWidth(glyphStart, bracketBytes, 0, 12, 0, 0);
          const int characterWidth = this->TextWidth(glyphStart, length, 0, 12, 0, 0);

          if (((extent + bracketWidth) - characterWidth) > width && bracketWidth <= width) {
            count = previous;
            break;
          }
        }
      }

      if (extent > width) {
        count = previous;
        break;
      }
    }

    if (count <= 0) {
      continue;
    }

    char* buffer = new char[count + 1];
    std::memcpy(buffer, begin, count);

    if (newline) {
      buffer[count - 1] = '\0';
    } else {
      buffer[count] = '\0';
    }
    if (newline && std::strlen(buffer) == 0) {
      lines.push_back(" ");
    } else {
      AppendLine(lines, buffer);
    }

    delete[] buffer;
    offset = (offset + count);
  }
}

// OFFSET: 0x00A7E120
// FUNCTION: fn_16959
std::list<int> UIWindow::WrapFormattedText(std::string text, std::list<std::string>* lines, int maxWidth, int family, int height, unsigned char bold) {
  lines->clear();
  if (maxWidth <= 0) {
    maxWidth = this->FormattedTextWidth(text.c_str(), family, height, bold);
  }

  std::list<int> widths;
  int width = 0;
  std::string line;
  unsigned char currentBold = bold;
  std::string colorCode;
  const char* current = text.c_str();
  const char* end = current + std::strlen(current);

  while (end != current) {
    if (*current == '\n') {
      lines->push_back(line);
      if (!colorCode.empty()) {
        line = '^' + colorCode;
      } else {
        line.clear();
      }
      widths.push_back(width);
      width = 0;
      ++current;
      continue;
    }

    if (current[1] == '\\' && current[2] == 'n') {
      lines->push_back(line);
      line.clear();
      widths.push_back(width);
      width = 0;
      current += 2;
      continue;
    }

    if (*current == '^') {
      if (current[1] == 'b') {
        currentBold = 1;
        line.append(current, 2);
        current += 2;
        if (end == current) {
          lines->push_back(line);
        }
        continue;
      }

      if (current[1] == '/' && current[2] == 'b') {
        currentBold = bold;
        line.append(current, 3);
        current += 3;
        if (end == current) {
          lines->push_back(line);
        }
        continue;
      }

      char color[7] = {};
      strncpy_s(color, current + 1, 6);
      char* parsed = nullptr;
      std::strtol(color, &parsed, 16);
      if (parsed - color == 6) {
        colorCode = color;
        line.append(current, 7);
        current += 7;
        if (end == current) {
          lines->push_back(line);
        }
        continue;
      }
    }

    const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    const int characterWidth = this->TextWidth(std::string(current, next).c_str(), 0, family, height, currentBold, 0);

    if (characterWidth + width > maxWidth) {
      lines->push_back(line);
      if (!colorCode.empty()) {
        line = '^' + colorCode;
      } else {
        line.clear();
      }
      widths.push_back(width);
      width = 0;
    }

    width += characterWidth;
    line.append(current, next - current);
    current = next;
    if (end == current) {
      lines->push_back(line);
    }
  }

  return widths;
}

// OFFSET: 0x00A836C0
// FUNCTION: fn_17006
int UIWindow::RestoreEditTexts(const unsigned char* data) {
  int offset = 4;
  int count;
  std::memcpy(&count, data, sizeof(count));
  if (!count) {
    return 0;
  }

  const std::list<UIWindow*>::iterator end = this->m_children.end();
  char text[260];
  std::memset(text, 0, sizeof(text));

  for (std::list<UIWindow*>::iterator it = this->m_children.begin(); it != end; ++it) {
    if ((*it)->GetWindowType() != WINDOW_TYPE_EDIT) {
      continue;
    }

    int length;
    std::memcpy(&length, data + offset, sizeof(length));
    offset += 4;
    if (!length) {
      continue;
    }

    std::memset(text, 0, sizeof(text));
    std::memcpy(text, data + offset, length);
    offset += length;
    UIEditCtrl* edit = static_cast<UIEditCtrl*>(*it);
    edit->SetText(text);
    edit->Invalidate();
  }

  return offset;
}

// OFFSET: 0x00A837D0
// FUNCTION: fn_17007
std::string UIWindow::FitTextToWidth(const std::string& source, int width) {
  if (!this->geometry.surface) {
    this->Resize(width, 15);
  }

  std::string text(source);
  int extent = this->TextWidth(text.c_str(), 0, 0, 12, 0, 0);
  this->TextWidth("...", 3, 0, 12, 0, 0);
  std::wstring remaining(ATL::CA2WEX<128>(text.c_str(), CP_THREAD_ACP));

  while (width < extent) {
    if (remaining.size() <= 1) {
      text = std::string(ATL::CW2AEX<128>(remaining.c_str(), CP_THREAD_ACP)) + "...";
      return text;
    }

    if (remaining.size() >= 2) {
      if ((remaining[remaining.size() - 2] & 0x80) != 0 && (remaining[remaining.size() - 1] & 0x80) != 0) {
        remaining.resize(remaining.size() - 2);
      } else {
        remaining.resize(remaining.size() - 1);
      }
    }
    text = std::string(ATL::CW2AEX<128>(remaining.c_str(), CP_THREAD_ACP)) + "...";
    extent = this->TextWidth(text.c_str(), 0, 0, 12, 0, 0);
  }

  return text;
}

// INLINED
static __forceinline bool FitSpriteFrame(const ActionFrame* frame, const CSprRes* sprite, int width, int height, int* x, int* y, float* scale) {
  if (!width || !height || !frame || !sprite || !x || !y || !scale) {
    return false;
  }

  const SpriteFrameCell* first = &frame->Cell(0);
  if (!first || first->image == -1) {
    return false;
  }

  const SpriteRleImage* image = sprite->images[first->imageType][first->image];
  if (!image) {
    return false;
  }

  int bounds[4];
  const int firstX = static_cast<int>(static_cast<float>(first->x) * first->scaleX);
  const int firstWidth = static_cast<int>(static_cast<float>(image->width) * first->scaleX);
  const int firstY = static_cast<int>(static_cast<float>(first->y) * first->scaleY);
  const int firstHeight = static_cast<int>(static_cast<float>(image->height) * first->scaleY);
  bounds[0] = firstX;
  bounds[1] = firstX + firstWidth;
  bounds[2] = firstY;
  bounds[3] = firstY + firstHeight;
  int originX = -firstX;
  int originY = -firstY;

  for (int index = 1; index < frame->cellCount; ++index) {
    const SpriteFrameCell* cell = &frame->Cell(index);
    if (!cell || cell->image == -1) {
      continue;
    }

    const SpriteRleImage* part = sprite->images[cell->imageType][cell->image];
    if (!part) {
      continue;
    }

    const int cellX = static_cast<int>(static_cast<float>(cell->x) * cell->scaleX);
    const int cellWidth = static_cast<int>(static_cast<float>(part->width) * cell->scaleX);
    const int cellY = static_cast<int>(static_cast<float>(cell->y) * cell->scaleY);
    const int cellHeight = static_cast<int>(static_cast<float>(part->height) * cell->scaleY);
    if (bounds[0] > cellX) {
      bounds[0] = cellX;
      originX = -bounds[0];
    }
    if (bounds[1] < cellX + cellWidth) {
      bounds[1] = cellX + cellWidth;
    }
    if (bounds[2] > cellY) {
      bounds[2] = cellY;
      originY = -bounds[2];
    }
    if (bounds[3] < cellY + cellHeight) {
      bounds[3] = cellY + cellHeight;
    }
  }

  const int spanX = std::abs(bounds[0] - bounds[1]);
  const int spanY = std::abs(bounds[2] - bounds[3]);
  bool horizontal = true;
  if (spanX < spanY) {
    horizontal = false;
    if (height < spanY) {
      *scale = static_cast<float>(height) / static_cast<float>(spanY);
    } else {
      *scale = 1.0f;
    }
  } else {
    if (width < spanX) {
      *scale = static_cast<float>(width) / static_cast<float>(spanX);
    } else {
      *scale = 1.0f;
    }
  }

  if (1.0 == *scale) {
    *x = originX + static_cast<int>(static_cast<float>(width - spanX) * 0.5f);
    *y = originY + static_cast<int>(static_cast<float>(height - spanY) * 0.5f);
    return true;
  }

  *x = static_cast<int>(static_cast<float>(originX) * *scale);
  *y = static_cast<int>(static_cast<float>(originY) * *scale);
  if (horizontal) {
    *y += static_cast<int>((static_cast<float>(height) - static_cast<float>(spanY) * *scale) * 0.5f);
  } else {
    *x += static_cast<int>((static_cast<float>(width) - static_cast<float>(spanX) * *scale) * 0.5f);
  }

  return true;
}

// OFFSET: 0x00A83FD0
// FUNCTION: fn_17008
bool UIWindow::FitSprite(const ActionFrame* frame, const CSprRes* sprite, int width, int height, int* x, int* y, float* scale) {
  if (!FitSpriteFrame(frame, sprite, width, height, x, y, scale)) {
    return false;
  }

  return true;
}

// OFFSET: 0x005C7AD0
// FUNCTION: fn_03622
void UIListBox_NaviSearch::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->verticalBar->Resize(12, height);
  this->verticalBar->Move((width - 13), 0);
  this->horizontalBar->Resize((width - 13), 12);
  this->horizontalBar->Move(0, (height - 13));
  this->Refresh();
}

#pragma pack(push, 1)
struct EditTextsRecord {
  /* 0000 */ std::uint32_t marker;
  /* 0004 */ std::uint16_t bytes;
  /* 0006 */ int windowId;
  /* 000A */ int count;
  /* 000E */ unsigned char data[0xFF2];
};
#pragma pack(pop)

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(EditTextsRecord) == 0x1000);
#endif

// OFFSET: 0x00A834E0
// FUNCTION: fn_17004
int UIWindow::RecordEditTexts() {
  if (Replay::Instance().state != REPLAY_STATE_RECORDING || !g_windowMgr.WindowPolicy(6, this->geometry.id)) {
    return 0;
  }

  EditTextsRecord record;
  std::memset(&record, 0, sizeof(record));

  int count = 0;
  const std::list<UIWindow*>::iterator end = this->m_children.end();
  for (std::list<UIWindow*>::iterator it = this->m_children.begin(); it != end; ++it) {
    if ((*it)->GetWindowType() == WINDOW_TYPE_EDIT) {
      ++count;
    }
  }

  record.count = count;
  int offset = 14;
  if (count == 0) {
    return offset;
  }

  for (std::list<UIWindow*>::iterator it = this->m_children.begin(); it != end; ++it) {
    if ((*it)->GetWindowType() != WINDOW_TYPE_EDIT) {
      continue;
    }

    UIEditCtrl* edit = static_cast<UIEditCtrl*>(*it);
    const int length = edit->Length();
    std::memcpy(reinterpret_cast<unsigned char*>(&record) + offset, &length, sizeof(length));
    offset += 4;
    if (length) {
      std::memcpy(reinterpret_cast<unsigned char*>(&record) + offset, edit->Text(), length);
      offset += length;
    }
  }

  const std::uint16_t bytes = static_cast<std::uint16_t>(offset);
  record.bytes = bytes;
  record.marker = ReplayUiRecordHeader(REPLAY_UI_EDIT_TEXTS);
  record.windowId = this->geometry.id;
  Replay::Instance().Record(bytes, &record, 41, 0);
  return offset;
}

// OFFSET: 0x00A7C580
// FUNCTION: fn_16947
void UIWindow::DrawActionSprite(
  const CSprRes* sprite, const CActRes* action, int x, int y, int width, int height, int interval, bool scaled, const CBitmapRes* background
) {
  if (!sprite || !action) {
    return;
  }

  const std::vector<ActionFrame>* frames = &action->Animation(0);
  if (!frames || frames->empty()) {
    return;
  }

  int offsetX;
  int offsetY;
  float scale;
  if (!FitSpriteFrame(&(*frames)[0], sprite, width, height, &offsetX, &offsetY, &scale)) {
    return;
  }

  if (!scaled) {
    scale = 1.0f;
  }

  if (background) {
    const BitmapImage& image = background->image;
    this->geometry.surface->Copy(offsetX - image.width / 2 + x, offsetY - image.height / 2 + y, image.width, image.height, image.pixels, true);
  }

  const int count = static_cast<int>(frames->size());
  int index;
  if (interval <= 0) {
    index = 0;
  } else {
    const float elapsed = static_cast<float>(timeGetTime() % static_cast<unsigned>(interval));
    int frame = static_cast<int>(elapsed * (static_cast<float>(count) / static_cast<float>(interval)));
    if (frame < 0) {
      frame = 0;
    }
    if (count <= frame) {
      frame = count - 1;
    }
    index = frame;
  }

  if (frames->size() > static_cast<unsigned>(index)) {
    this->geometry.surface->DrawScaledSprite(x, y, width, height, sprite, &(*frames)[index], offsetX, offsetY, scale, nullptr);
  }
}

// OFFSET: 0x00A85850
// FUNCTION: fn_17017
void UIWindow::DrawAlignedText(
  int x, int y, std::string text, int width, int align, std::uint32_t color, int outlineColor, int family, int height, unsigned char bold, unsigned char outlined
) {
  const int textWidth = this->TextWidth(text.c_str(), static_cast<unsigned>(text.size()), family, height, bold, 0);
  int drawX = x;
  switch (align) {
  case TA_RIGHT:
    drawX -= textWidth;
    break;
  case TA_CENTER:
    drawX = static_cast<int>((width - textWidth) * g_depthAverageHalf + drawX);
    break;
  }

  int offset = 0;
  const char* current = text.c_str();
  const char* const end = current + std::strlen(current);
  while (current != end) {
    const char* const next = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    const int glyphWidth = this->TextWidth(std::string(current, next).c_str(), 0, family, height, bold, 0);
    const int glyphX = drawX + offset;

    if (outlined == 1) {
      {
        const std::string glyph(current, next);
        const char* const string = glyph.c_str();
        const int bytes = static_cast<int>(std::strlen(string));
        TextContext context(*this->geometry.surface);
        context.SetFont(family, height, bold, 0);
        context.SetColor(outlineColor);
        context.Draw(glyphX + 1, y, string, bytes);
      }
      {
        const std::string glyph(current, next);
        const char* const string = glyph.c_str();
        const int bytes = static_cast<int>(std::strlen(string));
        TextContext context(*this->geometry.surface);
        context.SetFont(family, height, bold, 0);
        context.SetColor(outlineColor);
        context.Draw(glyphX - 1, y, string, bytes);
      }
      {
        const std::string glyph(current, next);
        const char* const string = glyph.c_str();
        const int bytes = static_cast<int>(std::strlen(string));
        TextContext context(*this->geometry.surface);
        context.SetFont(family, height, bold, 0);
        context.SetColor(outlineColor);
        context.Draw(glyphX, y + 1, string, bytes);
      }
      {
        const std::string glyph(current, next);
        const char* const string = glyph.c_str();
        const int bytes = static_cast<int>(std::strlen(string));
        TextContext context(*this->geometry.surface);
        context.SetFont(family, height, bold, 0);
        context.SetColor(outlineColor);
        context.Draw(glyphX, y - 1, string, bytes);
      }
    }

    {
      const std::string glyph(current, next);
      const char* const string = glyph.c_str();
      const int bytes = static_cast<int>(std::strlen(string));
      TextContext context(*this->geometry.surface);
      context.SetFont(family, height, bold, 0);
      context.SetColor(color);
      context.Draw(glyphX, y, string, bytes);
    }

    offset += glyphWidth;
    if (offset > width) {
      break;
    }

    current = next;
  }
}

// OFFSET: 0x00A7B4D0
// FUNCTION: fn_16930
UIItemTagButton* UIWindow::CreateItemTagButton(const std::string& title, const std::string& label, int tagId, UIWindow* parent, std::uint32_t color) {
  const std::string text = "<" + label + ">";
  UIItemTagButton* button = new (std::nothrow) UIItemTagButton();
  if (button) {
    button->Configure(text.c_str(), color, 0, 12, 0, 0);
    if (title != label) {
      button->SetTooltip(title.c_str());
    }

    button->m_hoverColor = color;
    button->SetId(LINK_BUTTON_ITEM);
    button->m_value = 0x205;
    button->Move(0, 0);
    button->tipId = tagId;
    if (parent) {
      UIWindow* const child = button;
      child->parent = parent;
      parent->m_children.push_back(child);
    }
  }

  return button;
}

// OFFSET: 0x005C34B0
// FUNCTION: fn_03558
void UINavigationV4Wnd::DrawTargetSprite(int x, int y, int width, int height, const CBitmapRes* background) {
  UINavigationV4Wnd* const owner = this;

  if (!g_navigationManager.GetCurrentTarget().object) {
    return;
  }

  CNavi_Object* target = static_cast<CNavi_Object*>(g_navigationManager.GetCurrentTarget().object);
  NavigationTargetLook look;
  static_assert(sizeof(look) == sizeof(target->look));
  std::memcpy(&look, &target->look, sizeof(look));
  if (!look.job) {
    owner->DrawActionSprite(g_navigationManager.previewSprite, g_navigationManager.previewAction, x, y, width, height, 1500, true, background);
    return;
  }

  std::vector<CActRes*> actions(9, nullptr);
  std::vector<CSprRes*> sprites(9, nullptr);
  int offsetX = 0;
  int offsetY = 0;
  float scale = 1.0f;
  actions[0] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetBodyActionResourceName(look.job, look.sex, look.job, 0)));
  sprites[0] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetBodySprName(look.job, look.sex, look.job, 0)));
  if (!sprites[0] || !actions[0]) {
    return;
  }

  const std::vector<ActionFrame>* fitFrames = &actions[0]->Animation(0);
  if (!fitFrames || fitFrames->empty()) {
    return;
  }

  if (!owner->FitSprite(&(*fitFrames)[0], sprites[0], width, height, &offsetX, &offsetY, &scale)) {
    return;
  }

  offsetY += 10;
  scale = 1.0f;
  if (background) {
    const BitmapImage& image = background->image;
    CDC* surface = owner->geometry.surface;
    surface->Copy(offsetX - image.width / 2 + x, offsetY - image.height / 2 + y, image.width, image.height, image.pixels, true);
  }

  const std::vector<ActionFrame>* bodyFrames = &actions[0]->Animation(0);
  if (!bodyFrames) {
    return;
  }

  const DWORD now = timeGetTime();
  // GLOBAL: gl_25176
  static DWORD bodyTime = now;
  // GLOBAL: gl_25177
  static DWORD accessoryTime0 = now;
  // GLOBAL: gl_25178
  static DWORD accessoryTime1 = now;
  // GLOBAL: gl_25179
  static DWORD accessoryTime2 = now;
  // GLOBAL: gl_25180
  static int bodyFrame = 0;
  // GLOBAL: gl_25181
  static int accessoryFrame0 = 0;
  // GLOBAL: gl_25182
  static int accessoryFrame1 = 0;
  // GLOBAL: gl_25183
  static int accessoryFrame2 = 0;

  bodyFrame = 0;
  const int bodyCount = static_cast<int>(bodyFrames->size());
  if (static_cast<int>(now - bodyTime) / (owner->animationDuration / bodyCount) >= bodyCount) {
    bodyTime = now;
  }

  if (target->look.robe) {
    actions[8] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetRobeActName(look.job, look.job, look.sex, look.robe, 0, look.job)));
    sprites[8] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetRobeSprName(look.job, look.job, look.sex, look.robe, 0, look.job)));
    if (sprites[8] && actions[8]) {
      const std::vector<ActionFrame>* robeFrames = &actions[8]->Animation(0);
      if (robeFrames && !robeFrames->empty()) {
        const ActionFrame* robeFrame = &(*robeFrames)[bodyFrame];
        if (robeFrame) {
          owner->geometry.surface->DrawScaledSprite(x, y, width, height, sprites[8], robeFrame, offsetX, offsetY, scale, nullptr);
        }
      }
    }
  }

  if (bodyFrames->empty()) {
    return;
  }

  const std::uint32_t* bodyPalette = nullptr;
  if (look.bodyPalette > 0) {
    std::string paletteName = g_session.GetBodyPalName(look.job, look.sex, look.bodyPalette, look.job, 0, 0);
    bodyPalette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(paletteName.c_str()))->palette;
  }

  const ActionFrame* body = &(*bodyFrames)[bodyFrame];
  owner->geometry.surface->DrawScaledSprite(x, y, width, height, sprites[0], body, offsetX, offsetY, scale, bodyPalette);

  actions[1] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetHeadActName(look.job, look.sex, &look.head)));
  sprites[1] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetHeadSprName(look.job, look.sex, &look.head)));
  if (sprites[1] && actions[1]) {
    const std::vector<ActionFrame>* headFrames = &actions[1]->Animation(0);
    if (headFrames) {
      const std::uint32_t* headPalette = nullptr;
      const ActionFrame* headFrame = &(*headFrames)[bodyFrame];
      const int headX = body->anchors[0].x - headFrame->anchors[0].x;
      const int headY = body->anchors[0].y - headFrame->anchors[0].y;
      if (look.headPalette > 0) {
        std::string paletteName = g_session.GetHeadPalName(look.head, look.job, look.sex, look.headPalette);
        headPalette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(paletteName.c_str()))->palette;
      }

      owner->geometry.surface->DrawScaledSprite(x + headX, y + headY, width, height, sprites[1], headFrame, offsetX, offsetY, scale, headPalette);
    }
  }

  if (target->look.accessory0) {
    actions[2] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetAccessoryActName(look.job, look.sex, look.head, look.accessory0)));
    sprites[2] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetAccessorySprName(look.job, look.sex, look.head, look.accessory0)));
    if (sprites[2] && actions[2]) {
      const std::vector<ActionFrame>* accessoryFrames = &actions[2]->Animation(0);
      if (accessoryFrames) {
        const int count = static_cast<int>(accessoryFrames->size());
        const ActionFrame* frame = &(*accessoryFrames)[accessoryFrame0];
        if (static_cast<int>(now - accessoryTime0) / (owner->animationDuration / count) >= count) {
          accessoryTime0 = now;
          frame = &(*accessoryFrames)[accessoryFrame0];
        }
        accessoryFrame0 = 0;
        const int accessoryY = body->anchors[0].y - frame->anchors[0].y;
        const int accessoryX = body->anchors[0].x - frame->anchors[0].x;
        owner->geometry.surface->DrawScaledSprite(x + accessoryX, y + accessoryY, width, height, sprites[2], frame, offsetX, offsetY, scale, nullptr);
      }
    }
  }

  if (target->look.accessory1) {
    actions[3] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetAccessoryActName(look.job, look.sex, look.head, look.accessory1)));
    sprites[3] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetAccessorySprName(look.job, look.sex, look.head, look.accessory1)));
    if (sprites[3] && actions[3]) {
      const std::vector<ActionFrame>* accessoryFrames = &actions[3]->Animation(0);
      if (accessoryFrames) {
        const int count = static_cast<int>(accessoryFrames->size());
        if (static_cast<int>(now - accessoryTime1) / (owner->animationDuration / count) >= count) {
          accessoryTime1 = now;
        }

        accessoryFrame1 = 0;
        const ActionFrame* frame = &(*accessoryFrames)[accessoryFrame1];
        const int accessoryX = body->anchors[0].x - frame->anchors[0].x;
        const int accessoryY = body->anchors[0].y - frame->anchors[0].y;
        owner->geometry.surface->DrawScaledSprite(x + accessoryX, y + accessoryY, width, height, sprites[3], frame, offsetX, offsetY, scale, nullptr);
      }
    }
  }

  if (target->look.accessory2) {
    actions[4] = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_session.GetAccessoryActName(look.job, look.sex, look.head, look.accessory2)));
    sprites[4] = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_session.GetAccessorySprName(look.job, look.sex, look.head, look.accessory2)));
    if (sprites[4] && actions[4]) {
      const std::vector<ActionFrame>* accessoryFrames = &actions[4]->Animation(0);
      if (accessoryFrames) {
        const int count = static_cast<int>(accessoryFrames->size());
        if (static_cast<int>(now - accessoryTime2) / (owner->animationDuration / count) >= count) {
          accessoryTime2 = now;
        }

        accessoryFrame2 = 0;
        const ActionFrame* frame = &(*accessoryFrames)[accessoryFrame2];
        const int accessoryY = body->anchors[0].y - frame->anchors[0].y;
        const int accessoryX = body->anchors[0].x - frame->anchors[0].x;
        owner->geometry.surface->DrawScaledSprite(x + accessoryX, y + accessoryY, width, height, sprites[4], frame, offsetX, offsetY, scale, nullptr);
      }
    }
  }
}

// OFFSET: 0x00A84400
// FUNCTION: fn_17010
int UIWindow::DrawWrappedFormattedText(
  int x, int y, const std::string& text, int width, int lineSpacing, int align, int family, int height, std::uint32_t color, unsigned char bold
) {
  std::list<std::string> lines;
  this->WrapFormattedText(text, &lines, width, family, height, bold);

  int textWidth = width;
  if (textWidth == 0) {
    textWidth = this->FormattedTextWidth(text, 0, 12, 0);
  }

  int totalHeight = 0;
  auto line = lines.begin();
  while (line != lines.end()) {
    this->DrawFormattedText(x, y + totalHeight, *line, textWidth, align, family, height, color, bold);
    ++line;
    totalHeight += height;
    if (line == lines.end()) {
      break;
    }
    totalHeight += lineSpacing;
  }
  return totalHeight;
}

// OFFSET: 0x00A7DA40
// FUNCTION: fn_16958
std::list<int> UIWindow::WrapText(std::string text, std::list<std::string>* lines, int maxWidth, int family, int height, unsigned char bold) {
  lines->clear();
  std::list<int> widths;
  int width = 0;
  std::string line;
  const char* current = text.c_str();
  const char* end = current + std::strlen(current);

  while (current != end) {
    if (*current == '\n') {
      lines->push_back(line);
      line.clear();
      widths.push_back(width);
      width = 0;
      ++current;
      continue;
    }

    if (current[1] == '\\' && current[2] == 'n') {
      lines->push_back(line);
      line.clear();
      widths.push_back(width);
      width = 0;
      current += 2;
      continue;
    }

    const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    const int characterWidth = this->TextWidth(std::string(current, next).c_str(), 0, family, height, bold, 0);

    if (width + characterWidth > maxWidth) {
      lines->push_back(line);
      line.clear();
      widths.push_back(width);
      width = 0;
    }

    width += characterWidth;
    line.append(current, next - current);
    current = next;
    if (end == current) {
      lines->push_back(line);
    }
  }

  return widths;
}
