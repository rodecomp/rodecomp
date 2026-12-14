#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemLink.h"
#include "UI/Navigation/NavigationLink.h"
#include "Contents/Items/ItemNaming.h"
#include "UI/Lists/UIChatHisBox.h"

// OFFSET: 0x00884460
// FUNCTION: fn_11307
const std::string UIChatHisBox::BracketName(const std::string& name) {
  std::string result("");
  result += '<';
  result += this->FitTextToWidth(name, this->geometry.width / 2);
  result += '>';
  return result;
}
