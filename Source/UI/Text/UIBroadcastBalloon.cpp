#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Text/ColoredText.h"
#include "Render/Primitives/AlphaRectangle.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Window/WindowBorder.h"

#include <windows.h>

// OFFSET: 0x007C27B0
// FUNCTION: fn_09330
UIBroadcastBalloon::UIBroadcastBalloon() : UIWindow(0) {
}

// OFFSET: 0x007C2C50
// FUNCTION: fn_51310
UIBroadcastBalloon::~UIBroadcastBalloon() = default;

// OFFSET: 0x007C2D70
// FUNCTION: fn_09333
void UIBroadcastBalloon::AddMessage(int category, const BroadcastBalloonMessage& message) {
  std::list<BroadcastBalloonMessage>& messages = this->m_messages[static_cast<int>(category)];
  messages.push_back(message);

  if (GetMessageLimit(category) < messages.size()) {
    messages.pop_front();
  }

  this->UpdateLayout(messages.back());
}

// OFFSET: 0x007C3090
// FUNCTION: fn_51035
void UIBroadcastBalloon::UpdateLayout(BroadcastBalloonMessage& message) {
  constexpr int horizontalPadding = 12;
  constexpr int lineSpacing = 4;
  constexpr int messageSpacing = 10;
  constexpr int categorySpacing = 17;
  int width = 0;
  int height = 0;
  for (const BroadcastBalloonLine& line : message.lines) {
    const SIZE size = this->TextSize(line.text.c_str(), 0, 0, message.fontHeight, 0, 0);
    if (width < size.cx) {
      width = size.cx;
    }
    height += size.cy;
  }
  message.width = width + horizontalPadding;
  message.height = height + (static_cast<int>(message.lines.size()) + 1) * lineSpacing;

  const std::size_t count = this->m_messages.size();
  if (count != 0) {
    int total = 0;
    for (const auto& entry : this->m_messages) {
      int sum = 0;
      for (const BroadcastBalloonMessage& item : entry.second) {
        sum += item.height;
      }
      total += sum;
      if (entry.second.size() > 1) {
        total += static_cast<int>(entry.second.size()) * messageSpacing - messageSpacing;
      }
    }
    if (count > 1) {
      total = static_cast<int>(count) * categorySpacing - categorySpacing + total;
    }
    this->Resize(this->geometry.width, total);
  }
}

// OFFSET: 0x007C31C0
// FUNCTION: fn_09334
void UIBroadcastBalloon::DrawTransBox() {
  constexpr int backgroundInset = 1;
  constexpr int backgroundExtentReduction = 2;
  constexpr int messageSpacing = 10;
  constexpr int categoryGap = 7;
  int y = 0;
  for (const auto& entry : this->m_messages) {
    for (const BroadcastBalloonMessage& message : entry.second) {
      if (message.lines.size() != 0) {
        DrawAlphaRectangle(
          this->geometry.x + backgroundInset + (this->geometry.width - message.width) / 2, this->geometry.y + backgroundInset + y,
          message.width - backgroundExtentReduction, message.height - backgroundExtentReduction, message.backgroundColor
        );
        y += message.height + messageSpacing;
      }
    }
    y += categoryGap;
  }
}

// OFFSET: 0x007C32A0
// FUNCTION: fn_52274
unsigned int UIBroadcastBalloon::GetMessageLimit(int category) {
  switch (category) {
  case BROADCAST_BALLOON_NOTICE:
    return 1;
  }

  return 3;
}

// OFFSET: 0x007C32C0
// FUNCTION: fn_09335
bool UIBroadcastBalloon::GetCustomTransBoxInfo(void*) {
  return true;
}

// OFFSET: 0x007C32D0
// FUNCTION: fn_09336
void UIBroadcastBalloon::Paint() {
  constexpr int horizontalTextPadding = 6;
  constexpr int lineSpacing = 4;
  constexpr int messageSpacing = 10;
  constexpr int categoryGap = 7;
  this->ClearSurface(0xFFFF00FF);
  int y = 0;
  for (const auto& entry : this->m_messages) {
    for (const BroadcastBalloonMessage& message : entry.second) {
      if (message.lines.size() != 0) {
        int x = (this->geometry.width - message.width) / 2;
        this->DrawRoundedOutline(x, y, message.width, message.height, 0xFF5C5C5C);
        y += lineSpacing;
        for (const BroadcastBalloonLine& line : message.lines) {
          this->DrawShadowedText(
            x + horizontalTextPadding, y, line.text.c_str(), 0, line.color, line.outlineColor, TEXT_FONT_FAMILY_DEFAULT, message.fontHeight, 0
          );
          int lineHeight = this->TextHeight(line.text.c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, message.fontHeight, 0, 0);
          y += lineSpacing + lineHeight;
        }
        y += messageSpacing;
      }
    }
    y += categoryGap;
  }
}

// OFFSET: 0x007C3430
// FUNCTION: fn_09337
void UIBroadcastBalloon::OnProcess() {
  if (this->m_messages.size() == 0) {
    this->Show(WINDOW_HIDDEN);
    return;
  }

  this->Show(WINDOW_VISIBLE);
  for (auto& entry : this->m_messages) {
    std::list<BroadcastBalloonMessage>& messages = entry.second;
    for (auto it = messages.begin(); it != messages.end();) {
      if (std::chrono::system_clock::now() > it->start + it->duration) {
        it = messages.erase(it);
        this->Invalidate();
      } else {
        ++it;
      }
    }
  }
}

// OFFSET: 0x007C3580
// FUNCTION: fn_09338
bool UIBroadcastBalloon::CanHitTest() {
  return false;
}
