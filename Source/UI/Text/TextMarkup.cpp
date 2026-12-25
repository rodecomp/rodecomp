#include "UI/Buttons/UITextButton.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Window/UIWindow.h"

#include <string>

// OFFSET: 0x00877650
// FUNCTION: fn_11210
void UITextViewer::SplitTextLinkArguments(std::string text, UITextButton* button) {
  if (text.empty()) {
    return;
  }

  std::string remaining = text;
  auto comma = remaining.find(",");

  while (comma != std::string::npos) {
    const std::string argument = remaining.substr(0, comma);
    button->AddLine(argument);
    remaining = remaining.substr(comma + 1);
    comma = remaining.find(",");
  }

  button->AddLine(remaining);
}

