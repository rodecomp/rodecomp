#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIEnums.h"
#include "Network/TextEncoding.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Lists/UIScrollBar.h"

#include <algorithm>
#include <cstdlib>
#include <windows.h>

// OFFSET: 0x00489E50
// FUNCTION: fn_48967
// GLOBAL: gl_29987
static const std::string s_editExLowerItemLinkClose = "</iteml>";

// OFFSET: 0x009E3A60
// FUNCTION: fn_52717
CUIEditBoxEx::CUIEditBoxEx(const CUIEditBoxEx& other)
    : CUIControl(), backgroundColor(0xF7F7F7), borderColor(0xC6C6C6), borderWidth(1), editLeft(0), editTop(0), editRight(0), editBottom(0),
      edit(nullptr), onSubmit() {
  const unsigned char multiline = other.edit ? other.edit->multiline : 0;
  this->Create(other.geometry.width, other.geometry.height, multiline);
  this->SetBackgroundColor(other.backgroundColor);
  this->SetBorderColor(other.borderColor);
  this->SetBorderWidth(other.borderWidth);
  this->SetEditBounds(other.editLeft, other.editTop, other.editRight, other.editBottom);
}

// OFFSET: 0x009E4110
// FUNCTION: fn_51249
CUIEditCtrlEx::~CUIEditCtrlEx() = default;

// OFFSET: 0x009E4080
// FUNCTION: fn_51250
CUIEditBoxEx::~CUIEditBoxEx() = default;

// OFFSET: 0x009E4310
// FUNCTION: fn_14429
bool CUIEditBoxEx::IsEditable() {
  return this->edit->disabled == 0;
}

// OFFSET: 0x009E4330
// FUNCTION: fn_14430
void CUIEditCtrlEx::RefreshPlaceholder() {
  if (this->placeholder.size() == 0) {
    return;
  }

  if (this->text == this->placeholder) {
    return;
  }

  if (this->text.size() == 0) {
    this->SetText(this->placeholder.c_str());
    this->TextColor(GetRValue(this->placeholderColor), GetGValue(this->placeholderColor), GetBValue(this->placeholderColor), 0xFFFFFFFF);
  } else {
    this->TextColor(GetRValue(this->normalColor), GetGValue(this->normalColor), GetBValue(this->normalColor), 0xFFFFFFFF);
  }
}

// OFFSET: 0x009E43F0
// FUNCTION: fn_51763
void CUIEditCtrlEx::ResetSelection() {
  this->drawOutline = 0;
  this->outlineColor = 0;
  this->Invalidate();
}

// OFFSET: 0x009E43D0
// FUNCTION: fn_14431
void CUIEditBoxEx::ResetSelection() {
  this->edit->ResetSelection();
}

// OFFSET: 0x009E45E0
// FUNCTION: fn_14433
void CUIEditBoxEx::SetCursor(std::size_t position) {
  this->edit->SetCursor(position);
}

// OFFSET: 0x009E4960
// FUNCTION: fn_14436
UIWindow* CUIEditBoxEx::GetEditWindow() {
  return this->edit;
}

// OFFSET: 0x009E4970
// FUNCTION: fn_14437
int CUIEditCtrlEx::LeadingBytesFitting(const std::string& text, int width) {
  if (width == 0) {
    return 0;
  }

  int bytes = 0;
  int total = 0;
  const char* current = text.c_str();
  const char* end = current + text.size();

  while (current < end) {
    const char* start = current;
    current = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0);
    const int count = static_cast<int>(current - start);
    const int extent = this->TextWidth(start, count, 0, 12, 0, 0);

    if (width > total + extent) {
      bytes += count;
      total += extent;
      continue;
    }

    if (std::abs(total + extent - width) < std::abs(total - width)) {
      bytes += count;
    }
    break;
  }

  return bytes;
}

// OFFSET: 0x009E4A30
// FUNCTION: fn_14438
int CUIEditCtrlEx::TrailingOffsetFitting(const std::string& text, int width) {
  if (width == 0) {
    return static_cast<int>(text.size());
  }

  this->TextWidth(text.c_str(), 0, 0, 12, 0, 0);

  int bytes = 0;
  int total = 0;
  const char* begin = text.c_str();
  const char* current = begin + text.size();

  while (current > begin) {
    const char* previous = current;
    current = CharPrevExA(static_cast<WORD>(g_textCodePage), begin, current, 0);
    const int count = static_cast<int>(previous - current);
    const int extent = this->TextWidth(current, count, 0, 12, 0, 0);

    if (width > total + extent) {
      bytes += count;
      total += extent;
      continue;
    }

    if (std::abs(total + extent - width) < std::abs(total - width)) {
      bytes += count;
    }
    break;
  }

  return static_cast<int>(text.size()) - bytes;
}

// OFFSET: 0x009E4B20
// FUNCTION: fn_14439
int CUIEditBoxEx::Length() {
  return this->edit->Length();
}

// OFFSET: 0x009E4B30
// FUNCTION: fn_51768
int CUIEditCtrlEx::TextAreaWidth() const {
  return this->multiline != 0 ? this->geometry.width - this->scrollBar->geometry.width : this->geometry.width;
}

// OFFSET: 0x009E4B50
// FUNCTION: fn_14440
void CUIEditCtrlEx::Invalidate() {
  this->Root()->InvalidateChildren();
}

// OFFSET: 0x009E4B60
// FUNCTION: fn_14441
void CUIEditCtrlEx::SelectAll() {
  UIEditCtrl::SelectAll();
  this->selectedAll = 1;
}

// OFFSET: 0x009E4B80
// FUNCTION: fn_14442
void CUIEditBoxEx::Paint() {
  if (this->borderWidth > 0) {
    this->ClearSurface(this->borderColor);
    const int border = this->borderWidth;
    const int borderExtent = border * 2;
    this->FillRegion(border, border, this->geometry.width - borderExtent, this->geometry.height - borderExtent, this->backgroundColor);
  } else {
    this->ClearSurface(this->backgroundColor);
  }
}

// OFFSET: 0x009E4BD0
// FUNCTION: fn_14443
void CUIEditCtrlEx::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->PaintText();
}

// INLINED
static int EnsureVisible(int position, int line, const int& visible) {
  int first = std::min(position, line);
  if (line >= visible + first) {
    first = line - visible + 1;
  }

  return first;
}

// OFFSET: 0x009E4F90
// FUNCTION: fn_14445
void CUIEditCtrlEx::UpdateScrollBar() {
  const int total = static_cast<int>(this->lines.size());
  int position = this->scrollPosition;
  this->visibleLines = std::max(1, (this->geometry.height - this->verticalPadding) / this->lineHeight);
  this->scrollMaximum = std::max(0, total - this->visibleLines);

  position = EnsureVisible(position, this->line, this->visibleLines);
  this->scrollPosition = std::clamp(position, 0, this->scrollMaximum);

  this->scrollBar->SetRange(this->scrollMaximum, this->visibleLines, total);
  this->scrollBar->SetPosition(this->scrollPosition);
  this->scrollEnabled = this->scrollMaximum > 0;
}

#include "Client/Input/InputCharset.h"
#include "Client/Input/Language.h"
#include "UI/Window/UIWindowMgr.h"
#include <algorithm>

// OFFSET: 0x009E5050
// FUNCTION: fn_14446
void CUIEditCtrlEx::Synchronize() {
  if (this == g_windowMgr.GetHoverWindow()) {
    g_serverLanguage->CopyDisplayText(this->text);
    this->RefreshPlaceholder();
  }
  this->Trim();

  const std::string prefix = g_serverLanguage->Prefix(false);
  const std::string fullText = prefix + this->text;
  std::vector<bool> breaks;
  std::vector<std::string> lines;
  const int width = this->geometry.width;
  if (this->multiline != 0) {
    int wrapWidth = width - this->scrollBar->geometry.width - this->horizontalPadding;
    this->WrapTextWithBreaks(fullText.c_str(), &lines, &breaks, wrapWidth);
    this->WrapLines(lines);
  } else {
    lines.push_back(fullText);
    breaks.push_back(false);
  }

  this->lines.clear();
  if (!lines.empty()) {
    int anchor = 0;
    int cursor = 0;
    g_serverLanguage->Selection(anchor, cursor);
    if (anchor > cursor) {
      std::swap(anchor, cursor);
    }

    int currentOffset = 0;
    for (const std::string& rawLine : lines) {
      std::size_t crPos = rawLine.find("\r\n");
      EditLine line;
      line.hasCarriageReturn = crPos != std::string::npos;
      line.text = crPos != std::string::npos ? rawLine.substr(0, crPos) : rawLine;

      int lineLen = static_cast<int>(line.text.size());
      std::size_t lineEnd = currentOffset + rawLine.size();
      if (static_cast<std::size_t>(anchor) <= lineEnd) {
        int offset = anchor - currentOffset;
        line.selectionBegin = std::clamp(offset, 0, lineLen);
        line.selectionEnd = lineLen;
      }
      if (static_cast<std::size_t>(cursor) <= lineEnd) {
        int offset = cursor - currentOffset;
        line.selectionEnd = std::clamp(offset, 0, lineLen);
      }
      currentOffset = static_cast<int>(lineEnd);

      this->lines.push_back(line);
    }

    if (this->lines.back().hasCarriageReturn != 0) {
      this->lines.emplace_back();
    }

    int remaining = cursor + static_cast<int>(prefix.size());
    this->line = 0;
    this->column = 0;
    for (std::size_t i = 0; i < this->lines.size(); ++i) {
      int fullLen = static_cast<int>(this->lines[i].text.size()) + (this->lines[i].hasCarriageReturn ? 2 : 0);
      if (remaining - fullLen <= 0) {
        this->column = remaining;
        this->line = static_cast<int>(i);
        break;
      }
      remaining -= fullLen;
    }

    const EditLine& current = this->lines[this->line];
    const auto fullLength = [&current] { return static_cast<int>(current.text.size()) + (current.hasCarriageReturn ? 2 : 0); };
    if (current.hasCarriageReturn != 0 || this->wrapPending == 0) {
      if (remaining == fullLength() &&static_cast<std::size_t>(this->line) < this->lines.size() - 1) {
        this->column = 0;
        this->line++;
      }
    }

    int end = std::max(anchor, cursor) + static_cast<int>(g_serverLanguage->candidate.size()) + static_cast<int>(prefix.size());
    if (!g_serverLanguage->candidate.empty()) {
      this->column += static_cast<int>(g_serverLanguage->candidate.size());
      const int cursorX = this->column > 0 ? this->TextWidth(this->lines[this->line].text.c_str(), this->column, 0, 12, 0, 0) : 0;
      const int readingOffset = end - currentOffset;
      const int readingX = readingOffset > 0 ? this->TextWidth(this->lines[this->line].text.c_str(), readingOffset, 0, 12, 0, 0) : 0;
      int delta = std::max(cursorX - readingX, 2);
      this->MoveCandidateWindow(cursorX + 2 + delta);
      this->MoveReadingWindow(readingX);
    }
  }

  this->UpdateScrollBar();
  this->Invalidate();
}

// OFFSET: 0x009E5A60
// FUNCTION: fn_14447
void CUIEditCtrlEx::ResetDragState() {
  this->previousCursorLine = -1;
  this->cursorAdvance = 0;
  this->wrapPending = 0;
}

// OFFSET: 0x009E5A80
// FUNCTION: fn_14448
void CUIEditBoxEx::Resize(int width, int height) {
  UIWindow::Resize(width, height);
  this->edit->Resize(width - this->editRight - this->editLeft, height - this->editBottom - this->editTop);
  this->edit->Move(this->editLeft, this->editTop);
}

// OFFSET: 0x009E5AE0
// FUNCTION: fn_14449
int CUIEditBoxEx::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message == UM_DEFPUSH && this->onSubmit) {
    this->onSubmit();
  }
  return UIWindow::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x009E60B0
// FUNCTION: fn_46556
inline void CUIEditCtrlEx::SetAlignment(int value) {
  this->alignment = value;
  this->Invalidate();
}

// OFFSET: 0x009E6090
// FUNCTION: fn_14451
void CUIEditBoxEx::SetAlignment(int value) {
  this->edit->SetAlignment(value);
}

// OFFSET: 0x009E60F0
// FUNCTION: fn_50971
void CUIEditBoxEx::SetPlaceholder(const std::string& value, std::uint32_t color) {
  this->edit->SetPlaceholder(value, color);
}

// OFFSET: 0x009E61E0
// FUNCTION: fn_50975
void CUIEditCtrlEx::SetPlaceholder(const std::string& value, std::uint32_t color) {
  if (this->text == this->placeholder) {
    if (value != this->placeholder) {
      this->SetText(value.c_str());
    }
    if (color != this->placeholderColor) {
      this->TextColor(GetRValue(color), GetGValue(color), GetBValue(color), 0xFFFFFFFF);
    }
  }

  this->placeholder = value;
  this->placeholderColor = color;
  this->RefreshPlaceholder();
  this->selectedAll = 1;
}

// OFFSET: 0x009E60D0
// FUNCTION: fn_14452
void CUIEditBoxEx::SetBackgroundColor(std::uint32_t color) {
  this->backgroundColor = color;
  this->Invalidate();
}

#include "Client/Input/Language.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"

// INLINED
static int SelectionLength(const CLanguageBase& language) {
  return std::abs(language.cursor - language.anchor);
}

// OFFSET: 0x009E4BF0
// FUNCTION: fn_14444
void CUIEditCtrlEx::HandleKeyDown(int key, std::intptr_t lparam) {
  UIWindow* const chatWindow = ChatWindow() ? ChatWindow()->m_suggestions : nullptr;

  switch (key) {
  case VK_LEFT:
    if (g_serverLanguage->cursor >= 2 && g_serverLanguage->cursor - 1 < this->text.size()) {
      const bool lineBreak = this->text.substr(g_serverLanguage->cursor - 2, 2) == "\r\n";
      if (lineBreak) {
        g_serverLanguage->KeyDown(key, lparam);
      }
    }
    g_serverLanguage->KeyDown(key, lparam);
    this->caretStart = std::chrono::system_clock::now();
    break;
  case VK_RIGHT:
    if (g_serverLanguage->cursor >= 0 && g_serverLanguage->cursor + 1 < this->text.size()) {
      const bool lineBreak = this->text.substr(g_serverLanguage->cursor, 2) == "\r\n";
      if (lineBreak) {
        g_serverLanguage->KeyDown(key, lparam);
      }
    }
    g_serverLanguage->KeyDown(key, lparam);
    this->caretStart = std::chrono::system_clock::now();
    break;
  case VK_BACK:
    if (SelectionLength(*g_serverLanguage) == 0 && g_serverLanguage->cursor >= 2 && g_serverLanguage->cursor - 1 < this->text.size()) {
      const bool lineBreak = this->text.substr(g_serverLanguage->cursor - 2, 2) == "\r\n";
      if (lineBreak) {
        g_serverLanguage->Character(VK_BACK, lparam);
      }
    }
    this->caretStart = std::chrono::system_clock::now();
    break;
  case VK_DELETE:
    if (SelectionLength(*g_serverLanguage) == 0 && g_serverLanguage->cursor >= 0 && g_serverLanguage->cursor + 1 < this->text.size()) {
      const bool lineBreak = this->text.substr(g_serverLanguage->cursor, 2) == "\r\n";
      if (lineBreak) {
        g_serverLanguage->KeyDown(key, lparam);
      }
    }
    g_serverLanguage->KeyDown(key, lparam);
    this->caretStart = std::chrono::system_clock::now();
    break;
  case VK_INSERT:
  case 'C':
  case 'V':
  case 'X':
    g_serverLanguage->KeyDown(key, lparam);
    break;
  case 'A':
    if (HIBYTE(GetKeyState(VK_CONTROL))) {
      g_serverLanguage->Select(0, static_cast<int>(this->text.size()));
    }
    break;
  case VK_HOME:
    if (HIBYTE(GetKeyState(VK_CONTROL))) {
      g_serverLanguage->RetreatCursor(g_serverLanguage->cursor);
    } else {
      g_serverLanguage->RetreatCursor(this->column);
    }
    break;
  case VK_UP:
  case VK_DOWN:
    return;
  case VK_END:
    if (HIBYTE(GetKeyState(VK_CONTROL))) {
      g_serverLanguage->AdvanceCursor(static_cast<int>(this->text.size()) - g_serverLanguage->cursor);
    } else {
      g_serverLanguage->AdvanceCursor(static_cast<int>(this->lines[this->line].text.size()) - this->column);
      this->wrapPending = 1;
    }
    return;
  }

  this->ResetDragState();
}

// OFFSET: 0x009E5B20
// FUNCTION: fn_14450
int CUIEditCtrlEx::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SCROLLVERT:
    this->scrollPosition = std::clamp(this->scrollPosition + a, 0, this->scrollMaximum);
    this->scrollBar->SetPosition(this->scrollPosition);
    this->scrollEnabled = this->scrollMaximum > 0;
    return 0;
  case UM_SCROLLVERTPAGEUP:
    this->scrollPosition = std::clamp(this->scrollStep + this->scrollPosition, 0, this->scrollMaximum);
    this->scrollBar->SetPosition(this->scrollPosition);
    this->scrollEnabled = this->scrollMaximum > 0;
    return 0;
  case UM_SCROLLVERTPAGEDOWN:
    this->scrollPosition = std::clamp(this->scrollPosition - this->scrollStep, 0, this->scrollMaximum);
    this->scrollBar->SetPosition(this->scrollPosition);
    this->scrollEnabled = this->scrollMaximum > 0;
    return 0;
  case UM_DEFPUSH:
    if (this->multiline != 0 && HIBYTE(GetKeyState(VK_SHIFT))) {
      g_serverLanguage->Insert("\r\n");
      return 0;
    }
    UIWindow::SendMsg(sender, UM_DEFPUSH, a, b, c, d);
    return 0;
  case UM_UPPUSH:
    if (this->line > 0) {
      if (this->previousCursorLine == this->line - 1) {
        g_serverLanguage->RetreatCursor(this->cursorAdvance);
      } else {
        const EditLine& previous = this->lines[this->line - 1];
        int offset;
        if (this->alignment == 2) {
          const int width = this->TextWidth(this->lines[this->line].text.c_str(), 0, 0, 12, 0, 0);
          const int columnWidth =
            this->column > 0 ? this->TextWidth(this->lines[this->line].text.c_str(), this->column, 0, 12, 0, 0) : 0;
          offset = this->TrailingOffsetFitting(previous.text, width - columnWidth);
        } else {
          const int columnWidth =
            this->column > 0 ? this->TextWidth(this->lines[this->line].text.c_str(), this->column, 0, 12, 0, 0) : 0;
          offset = this->LeadingBytesFitting(previous.text, columnWidth);
        }

        const EditLine& line = this->lines[this->line - 1];
        const int delta = (line.hasCarriageReturn != 0 ? 2 : 0) + static_cast<int>(line.text.size()) - offset + this->column;
        g_serverLanguage->RetreatCursor(delta);
        this->cursorAdvance = delta;
      }
      this->previousCursorLine = this->line;
      this->wrapPending = 1;
    }
    this->selectedAll = 1;
    return 0;
  case WM_KEYDOWN:
    this->HandleKeyDown(a, b);
    this->selectedAll = 1;
    return 3;
  case WM_CHAR:
    if (this->textAlignment == 0) {
      g_serverLanguage->Character(a, b);
      this->selectedAll = 1;
    } else if (this->textAlignment == 1) {
      if ((a >= '0' && a <= '9') || a == VK_BACK) {
        g_serverLanguage->Character(a, b);
        this->selectedAll = 1;
      }
    } else if (this->textAlignment == 2) {
      if ((a >= '0' && a <= '9') || a == '.' || a == VK_BACK) {
        g_serverLanguage->Character(a, b);
        this->selectedAll = 1;
      }
    }
    return 3;
  case UM_DOWNPUSH:
    if (this->lines.size() - 1 > static_cast<unsigned>(this->line)) {
      if (this->previousCursorLine == this->line + 1) {
        g_serverLanguage->AdvanceCursor(this->cursorAdvance);
      } else {
        const EditLine& next = this->lines[this->line + 1];
        int offset;
        if (this->alignment == 2) {
          const int width = this->TextWidth(this->lines[this->line].text.c_str(), 0, 0, 12, 0, 0);
          const int columnWidth =
            this->column > 0 ? this->TextWidth(this->lines[this->line].text.c_str(), this->column, 0, 12, 0, 0) : 0;
          offset = this->TrailingOffsetFitting(next.text, width - columnWidth);
        } else {
          const int columnWidth =
            this->column > 0 ? this->TextWidth(this->lines[this->line].text.c_str(), this->column, 0, 12, 0, 0) : 0;
          offset = this->LeadingBytesFitting(next.text, columnWidth);
        }

        const EditLine& line = this->lines[this->line];
        const int delta = (line.hasCarriageReturn != 0 ? 2 : 0) + static_cast<int>(line.text.size()) - this->column + offset;
        g_serverLanguage->AdvanceCursor(delta);
        this->cursorAdvance = delta;
      }
      this->previousCursorLine = this->line;
      this->wrapPending = 1;
    }
    this->selectedAll = 1;
    return 0;
  case WM_IME_COMPOSITION:
    this->selectedAll = 1;
    return 0;
  default:
    UIEditCtrl::SendMsg(sender, message, a, b, c, d);
    return 0;
  }
}

// OFFSET: 0x009E62C0
// FUNCTION: fn_51770
void CUIEditBoxEx::SetDisabled(bool value) {
  if (CUIEditCtrlEx* edit = dynamic_cast<CUIEditCtrlEx*>(this->GetEditWindow())) {
    edit->disabled = value;
    edit->Invalidate();
  }
}

// OFFSET: 0x009E6300
// FUNCTION: fn_14453
void CUIEditBoxEx::SetFocus() {
  g_windowMgr.SetFocus(this->edit);
}

// OFFSET: 0x009E6320
// FUNCTION: fn_14454
void CUIEditBoxEx::SetTextColor(std::uint32_t color) {
  this->edit->SetTextColor(color);
}

// OFFSET: 0x009E6350
// FUNCTION: fn_52443
void CUIEditCtrlEx::SetTextColor(std::uint32_t color) {
  this->normalColor = color;
  this->textColor = color;
  this->selectedAll = 1;
}

// OFFSET: 0x009E6370
// FUNCTION: fn_14455
void CUIEditBoxEx::SetHighlight(int value) {
  this->edit->SetHighlight(value);
}

// OFFSET: 0x009E63A0
// FUNCTION: fn_52444
void CUIEditCtrlEx::SetHighlight(int value) {
  this->outlineColor = value;
  this->drawOutline = 1;
  this->Invalidate();
}

// OFFSET: 0x009E63C0
// FUNCTION: fn_14456
void CUIEditBoxEx::SetBorderColor(std::uint32_t color) {
  this->borderColor = color;
  this->Invalidate();
}

// OFFSET: 0x009E63E0
// FUNCTION: fn_14457
void CUIEditBoxEx::SetBorderWidth(int width) {
  this->borderWidth = width;
  this->Invalidate();
}

// OFFSET: 0x009E6400
// FUNCTION: fn_52445
void CUIEditBoxEx::SetTextAlignment(int value) {
  if (CUIEditCtrlEx* edit = dynamic_cast<CUIEditCtrlEx*>(this->GetEditWindow())) {
    edit->textAlignment = value;
  }
}

// OFFSET: 0x009E6430
// FUNCTION: fn_14458
void CUIEditBoxEx::SetMaximum(int value) {
  this->edit->maximum = value;
  this->edit->SetText(this->edit->Text());
}

// OFFSET: 0x009E6470
// FUNCTION: fn_14459
void CUIEditBoxEx::SetEditBounds(int left, int top, int right, int bottom) {
  this->editLeft = left;
  this->editTop = top;
  this->editRight = right;
  this->editBottom = bottom;
  this->Resize(this->geometry.width, this->geometry.height);
}

// OFFSET: 0x009E64B0
// FUNCTION: fn_14460
void CUIEditBoxEx::SetMask(char value) {
  this->edit->mask = value;
}

// OFFSET: 0x009E64D0
// FUNCTION: fn_14461
void CUIEditBoxEx::SetText(const std::string& text) {
  this->edit->SetText(text.c_str());
}

// OFFSET: 0x00489E80
// FUNCTION: fn_49258
// STRING: st_16839
static const std::string s_editExItemLinkOpen = "<ITEML>";

// OFFSET: 0x00489E20
// FUNCTION: fn_49259
// STRING: st_16840
static const std::string s_editExItemLinkClose = "</ITEML>";

// OFFSET: 0x009E6500
// FUNCTION: fn_14462
void CUIEditCtrlEx::SetText(const char* value) {
  this->text.assign(value);

  if (this == g_windowMgr.GetHoverWindow()) {
    g_serverLanguage->ReplaceInput(this->text.c_str());
    g_serverLanguage->Select(0, static_cast<int>(g_serverLanguage->text.size()));
  }

  if (this->text.find(s_editExItemLinkOpen) != std::string::npos || this->text.find(s_editExItemLinkClose) != std::string::npos) {
    this->SetLinkedText(this->text.c_str());
  }

  this->selectedAll = 1;
}

#include <chrono>

// OFFSET: 0x009E4410
// FUNCTION: fn_14432
void CUIEditBoxEx::Create(int width, int height, bool withScrollBar) {
  this->RemoveChild(this->edit, 1);
  this->edit = new CUIEditCtrlEx();
  this->edit->SetSize(width, height);
  if (withScrollBar) {
    this->edit->multiline = 1;
  }
  this->AddChild(this->edit);
  this->SetSize(width, height);
}

#include "UI/Window/UIWindowMgr.h"

// OFFSET: 0x009E4660
// FUNCTION: fn_14435
void CUIEditCtrlEx::PaintText() {
  if (this->selectedAll) {
    this->Synchronize();
    this->selectedAll = 0;
  }

  const int width = this->TextAreaWidth();

  if (this->lines.empty()) {
    int x = this->horizontalPadding;
    if (this->alignment == 2) {
      const int caretWidth = this->TextWidth("|", 0, 0, 12, 0, 0);
      x = width - this->horizontalPadding - caretWidth;
    } else if (this->alignment == 6) {
      x = width / 2;
    }
    this->DrawCaret(x, this->verticalPadding);
    return;
  }

  const int lineCount = static_cast<int>(this->lines.size());
  const int visibleLines = std::max(1, (this->geometry.height - this->verticalPadding) / this->lineHeight);
  int firstLine = this->scrollPosition;
  int endLine = std::min(firstLine + visibleLines, lineCount);

  for (int lineIndex = firstLine; lineIndex < endLine; ++lineIndex) {
    EditLine& line = this->lines[lineIndex];
    const int textWidth = this->TextWidth(line.text.c_str(), 0, 0, 12, 0, 0);

    int x = this->horizontalPadding;
    if (this->alignment == 2) {
      x = width - x - textWidth;
    } else if (this->alignment == 6) {
      x = (width - textWidth) / 2;
    }
    int y = (lineIndex - firstLine) * this->lineHeight + this->verticalPadding;

    if (!line.text.empty()) {
      if (this == g_windowMgr.GetHoverWindow() && line.selectionEnd - line.selectionBegin > 0) {
        const int selectionBeginWidth =
          line.selectionBegin > 0 ? this->TextWidth(line.text.c_str(), line.selectionBegin, 0, 12, 0, 0) : 0;
        const int selectionEndWidth =
          line.selectionEnd > 0 ? this->TextWidth(line.text.c_str(), line.selectionEnd, 0, 12, 0, 0) : 0;
        this->DrawSelectionAt(x + selectionBeginWidth, y, selectionEndWidth - selectionBeginWidth);
      }

      this->PlaceLinks(line.text, y, lineIndex, firstLine, endLine);

      if (this->drawOutline) {
        this->DrawEmboldenedText(x, this->verticalPadding + y, line.text.c_str(), this->textColor, this->outlineColor, 0, 0, 12);
      } else {
        this->DrawTextAt(x, this->verticalPadding + y, line.text.c_str(), 0, 0, 12, this->textColor, 0, 0);
      }

      this->PlaceTags(x, y, firstLine, endLine, lineIndex, this->lineCount);
    }

    if (this == g_windowMgr.GetHoverWindow() && lineIndex == this->line) {
      const int caretOffset = this->column > 0 ? this->TextWidth(line.text.c_str(), this->column, 0, 12, 0, 0) : 0;
      this->DrawCaret(x - 2 + caretOffset, y);
    }
  }
}

CUIEditCtrlEx::CUIEditCtrlEx()
    : UIEditCtrl3(),
      normalColor(0),
      outlineColor(0),
      drawOutline(0),
      placeholderColor(0x808080),
      alignment(0),
      horizontalPadding(3),
      verticalPadding(1),
      selectedAll(0),
      column(0),
      line(0),
      previousCursorLine(-1),
      cursorAdvance(0),
      wrapPending(0),
      caretStart(std::chrono::system_clock::now()),
      scrollMaximum(0),
      visibleLines(0),
      scrollStep(1),
      scrollPosition(0),
      textAlignment(0) {
}

// OFFSET: 0x009E3D80
// FUNCTION: fn_46555
CUIEditCtrlEx::CUIEditCtrlEx(const CUIEditCtrlEx& other)
    : UIEditCtrl3(other), normalColor(0), outlineColor(0), drawOutline(0),
      placeholderColor(0x808080), alignment(0), horizontalPadding(3), verticalPadding(1),
      selectedAll(0), column(0), line(0), previousCursorLine(-1), cursorAdvance(0), wrapPending(0),
      caretStart(std::chrono::system_clock::now()), scrollMaximum(0), visibleLines(0),
      scrollStep(1), scrollPosition(0), textAlignment(0) {
  this->multiline = other.multiline;
  this->normalColor = other.normalColor;
  this->textColor = this->normalColor;
  this->selectedAll = 1;
  this->maximum = other.maximum;
  this->mask = other.mask;
  this->SetAlignment(other.alignment);
}

// OFFSET: 0x009E45F0
// FUNCTION: fn_14434
void CUIEditCtrlEx::DrawCaret(int x, int y) {
  const int elapsed = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - this->caretStart).count());
  if (((elapsed / 500) & 1) == 0 && IsInputSuggestionAllowed()) {
    this->DrawTextAt(x, y, "|", 0, 0, 12, this->textColor, 0, 0);
  }
}
