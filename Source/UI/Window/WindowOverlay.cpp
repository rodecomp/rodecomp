#include "Client/Session/Session.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Render/Primitives/AlphaRectangle.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Chat/UIWhisperWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Login/FuncDrawWNDChar.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "Utility/Text/FormatString.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// OFFSET: 0x008D0D80
// FUNCTION: fn_12090
void UISkillDescribeWnd::DrawTransBox() {
  int x = 0;
  int y = 0;
  this->ToScreen(x, y);
}

// OFFSET: 0x008D0DB0
// FUNCTION: fn_12091
void UIWhisperWnd::DrawTransBox() {
  constexpr int borderInset = 1;
  int x = 0;
  int y = 0;
  this->ToScreen(x, y);
  DrawAlphaRectangle(x + borderInset, y + borderInset, this->geometry.width - 2 * borderInset, this->geometry.height, 0x66000000);
  DrawAlphaRectangle(x + borderInset, y + borderInset, this->geometry.width - 2 * borderInset, 17, 0x449EB6E4);
}

// INLINED
template <typename... Args>
void DrawFormattedBitmap(UIWindow* window, int x, int y, bool flag, const char* format, Args... args) {
  window->DrawBitmap(
    x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString(format, args...).c_str()))), flag
  );
}

// INLINED
static void DrawIcon(UIWindow* window, int x, int y, const std::vector<std::string>& names, int index) {
  window->DrawBitmap(
    x, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("%s.bmp", names[index].c_str()).c_str()))), true
  );
}

// OFFSET: 0x008D0E20
// FUNCTION: fn_51613
void UIEquipWnd::DrawCharacter() {
  FuncDrawWNDChar(
    this,
    this->geometry.width / 2 + 1,
    149,
    static_cast<unsigned char>(this->GetSex()),
    static_cast<short>(this->GetJob()),
    this->GetJob(),
    static_cast<short>(this->GetCostumeJob()),
    static_cast<short>(this->GetHead()),
    static_cast<short>(this->GetLowerHeadgear()),
    static_cast<short>(this->GetUpperHeadgear()),
    static_cast<short>(this->GetMiddleHeadgear()),
    this->robeId,
    0,
    g_session.madogearType,
    this->bodyStyle,
    this->headPalette,
    0,
    0,
    this->m_updateTick
  ).Draw(false);
}

// OFFSET: 0x008D0F30
// FUNCTION: fn_12092
void UIEquipWnd::DrawDamageSkinPage() {
  CBitmapRes* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\ShowDamage\\bg_damage.bmp")));
  this->DrawBitmap(0, this->m_contentTop + 14, background, false);
  for (int slot = 0; slot < 4; ++slot) {
    int index = this->m_firstSlot + slot;
    if (index >= g_session.damageSkinCount) {
      break;
    }
    if (g_session.m_damageSkinIndex == index) {
      DrawFormattedBitmap(this, slot * 68 + 6, 58, true, "유저인터페이스\\showdamage\\btn_damage_pick.bmp");
    } else if (this->m_hoverSlot == index) {
      DrawFormattedBitmap(this, slot * 68 + 6, 58, true, "유저인터페이스\\showdamage\\btn_damage_press.bmp");
    } else {
      DrawFormattedBitmap(this, slot * 68 + 6, 58, true, "유저인터페이스\\showdamage\\btn_damage.bmp");
    }
    if (g_session.m_damageSkinIndex == index) {
      this->DrawCenteredText(slot * 68 + 7, 69, this->m_damageSkinNames[index].c_str(), 64, 0, 14, 0xBABABA, 1);
      this->DrawCenteredText(slot * 68 + 6, 68, this->m_damageSkinNames[index].c_str(), 64, 0, 14, 0x323232, 1);
    } else {
      this->DrawCenteredText(slot * 68 + 7, 69, this->m_damageSkinNames[index].c_str(), 64, 0, 12, 0xBABABA, 0);
      this->DrawCenteredText(slot * 68 + 6, 68, this->m_damageSkinNames[index].c_str(), 64, 0, 12, 0x323232, 0);
    }
    DrawIcon(this, slot * 68 + 20, 90, this->m_damageSkinIcons, index);
  }
}

// OFFSET: 0x008D13E0
// FUNCTION: fn_12093
int UIFrameWnd::DrawFittedItemName(int x, int y, const ITEM_INFO* item, std::uint32_t color, int, int, char option) {
  std::vector<const char*> breaks;
  char buffer[256];
  std::memset(buffer, 0, sizeof(buffer));
  char* highlight = nullptr;
  int remaining = sizeof(buffer);
  int highlightColor;
  {
    char* cursor = buffer;
    this->BuildItemName(item, &highlightColor, &breaks, &cursor, &remaining, &highlight, 0, option);
  }

  const char* text = buffer;
  int offset = 0;
  auto it = breaks.begin();
  while (it != breaks.end()) {
    std::string fitted = this->FitTextToWidth(std::string(text), this->geometry.width - x - 10);
    bool truncated;
    const char* end;
    if (std::strcmp(fitted.c_str(), text) != 0) {
      truncated = true;
      strcpy_s(buffer, sizeof(buffer), fitted.c_str());
      end = text + std::strlen(text) + 1;
    } else {
      end = *it;
      truncated = false;
    }

    const bool highlighted = text == highlight;
    int bytes = static_cast<int>(end - text);
    if (bytes != 0) {
      if (highlighted) {
        this->DrawShadowedText(offset + x, y, text, bytes, static_cast<std::uint32_t>(highlightColor), 0xE0E0E0, 0, 12, 0);
      } else if (item->damaged) {
        this->DrawShadowedText(offset + x, y, text, bytes, color, 0x5050FA, 0, 12, 0);
      } else {
        std::uint32_t card = ItemCardColor(item);
        if (card == 0x00ADFF2F) {
          card = 0x00669900;
        }
        color = (card >> 16 & 0xFF) | ((card & 0xFF) << 16) | (card & 0x0000FF00);
        this->DrawShadowedText(offset + x, y, text, bytes, color, 0xFFFFFF, 0, 12, 0);
      }
      offset += this->TextWidth(text, bytes, 0, 12, 0, 0);
      text = end;
      if (truncated) {
        break;
      }
    }
    ++it;
  }
  return offset;
}

// OFFSET: 0x008D17C0
// FUNCTION: fn_12094
int UIFrameWnd::DrawItemName(int x, int y, int width, const ITEM_INFO* item, int, int family, int height) {
  struct ItemNameTextInfo {
    // INLINED
    ItemNameTextInfo(int x, int y, int height, int family) : x(x), y(y), height(height), family(family) {}

    int x;
    int y;
    int height;
    int family;
  };

  char buffer[256] = {};
  char* highlight = nullptr;
  char* cursor = buffer;
  std::vector<const char*> breaks;
  int remaining = sizeof(buffer);
  int highlightColor;
  this->BuildItemName(item, &highlightColor, &breaks, &cursor, &remaining, &highlight, 1, 0);

  std::uint32_t color = ItemCardColor(item);
  if (color == 0x00ADFF2F) {
    color = 0x00669900;
  }
  color = (color >> 16 & 0xFF) | ((color & 0xFF) << 16) | (color & 0x0000FF00);

  const ItemNameTextInfo info(x, y, height, family);
  this->DrawItemNameText(&info, buffer, highlight, color, static_cast<std::uint32_t>(highlightColor), width, &breaks);
  return x;
}

// OFFSET: 0x008D1980
// FUNCTION: fn_12095
int UIFrameWnd::DrawWrappedItemName(int x, int y, int width, const ITEM_INFO* item, int, int family, int lineHeight) {
  char buffer[256] = {};
  char* highlight = nullptr;
  char* cursor = buffer;
  std::vector<const char*> breaks;
  int remaining = sizeof(buffer);
  int highlightColor;
  this->BuildItemName(item, &highlightColor, &breaks, &cursor, &remaining, &highlight, 1, 0);

  std::uint32_t color = ItemCardColor(item);
  if (color == 0x00ADFF2F) {
    color = 0x00669900;
  }
  color = (color >> 16 & 0xFF) | ((color & 0xFF) << 16) | (color & 0x0000FF00);
  return this->DrawItemNameSegments(
    x, y, width, breaks, buffer, highlight, static_cast<std::uint32_t>(highlightColor), color, family, lineHeight
  );
}

// OFFSET: 0x008D1B20
// FUNCTION: fn_51901
int UIFrameWnd::DrawClippedItemName(int x, int y, const ITEM_INFO* item, int width, std::uint32_t color, int family, int height, char option) {
  std::vector<const char*> breaks;
  char buffer[256];
  std::memset(buffer, 0, sizeof(buffer));
  char* highlight = nullptr;
  int remaining = sizeof(buffer);
  int highlightColor;
  {
    char* cursor = buffer;
    this->BuildItemName(item, &highlightColor, &breaks, &cursor, &remaining, &highlight, 0, option);
  }

  const char* text = buffer;
  int offset = 0;
  auto it = breaks.begin();
  while (it != breaks.end()) {
    const char* end = *it;
    const bool highlighted = text == highlight;
    int bytes = static_cast<int>(end - text);
    if (bytes != 0) {
      if (highlighted) {
        this->DrawShadowedText(offset + x, y, text, bytes, static_cast<std::uint32_t>(highlightColor), 0xE0E0E0, 0, 12, 0);
      } else if (item->damaged) {
        this->DrawShadowedText(offset + x, y, text, bytes, color, 0x5050FA, 0, 12, 0);
      } else {
        std::uint32_t card = ItemCardColor(item);
        if (card == 0x00ADFF2F) {
          card = 0x00669900;
        }
        color = (card >> 16 & 0xFF) | ((card & 0xFF) << 16) | (card & 0x0000FF00);
        std::string fitted = this->FitDisplayText(width - offset, text, family, height, 0);
        if (width > offset + this->TextWidth(fitted.c_str(), 0, family, height, 0, 0)) {
          this->DrawShadowedText(offset + x, y, text, bytes, color, 0xFFFFFF, 0, 12, 0);
        } else {
          this->DrawShadowedText(offset + x, y, fitted.c_str(), 0, color, 0xFFFFFF, 0, 12, 0);
          break;
        }
      }
      offset += this->TextWidth(text, bytes, 0, 12, 0, 0);
      text = end;
    }
    ++it;
  }
  return offset;
}
