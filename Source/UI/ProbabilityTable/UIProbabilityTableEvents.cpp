#include "UI/ProbabilityTable/UIProbabilityTable.h"

#include "Client/Input/InputCharset.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/TextEncoding.h"
#include "UI/Edit/UIEditBoxEx.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIEnums.h"

#include <algorithm>
#include <atlconv.h>
#include <cmath>
#include <iterator>
#include <list>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <windows.h>

// OFFSET: 0x00A4DF90
// FUNCTION: fn_52428
template <>
void CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::ClearData() {
  this->data.clear();
  this->selected = -1;
  this->UpdateScrollBar();
}

// OFFSET: 0x00A4E3B0
// FUNCTION: fn_16206
template <>
bool CUIListBoxEx<ProbabilityTable::CUIItem, ProbabilityTable::CItemData>::RebindIndex(int index) {
  if (index == -1) {
    return false;
  }

  auto found = std::find_if(this->items.begin(), this->items.end(), [index](ProbabilityTable::CUIItem* item) { return index == item->index; });
  if (found == this->items.end() || !this->binder) {
    return false;
  }

  this->binder(*found, *std::next(this->data.begin(), index));
  return true;
}

// OFFSET: 0x00A4E490
// FUNCTION: fn_16207
int CUIProbabilityTable::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message == UM_FINDPUSH) {
    this->m_searchEdit->SetFocus();
  }
  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x00A4E4D0
// FUNCTION: fn_16208
void CUIProbabilityTable::SetItem(int itemId) {
  this->m_itemId = itemId;

  {
    ITEM_INFO item;
    item.SetItemId(itemId);
    this->m_itemName->SetText(item.DisplayName(0));
  }

  this->m_list->ClearData();

  std::optional<std::map<int, NEO_PACKAGEITEM::PackageGroup>*> package = NEO_PACKAGEITEM::CNeoPackageItemMgr::GetInstance()->FindPackage(itemId);
  if (!package) {
    return;
  }

  std::uint32_t color = 0xFFFFEFE7;
  for (const auto& group : **package) {
    color = color == 0xFFFFEFE7 ? 0xFFFFFFFF : 0xFFFFEFE7;

    std::list<NEO_PACKAGEITEM::PackageEntry> entries = group.second.items;
    entries.sort([](const NEO_PACKAGEITEM::PackageEntry& left, const NEO_PACKAGEITEM::PackageEntry& right) { return left.probability < right.probability; });

    for (const NEO_PACKAGEITEM::PackageEntry& entry : entries) {
      long long value = static_cast<long long>(std::pow(10.0, 6.0));
      if (group.first != 0) {
        const double scale = std::pow(10.0, 7.0);
        const double probability = entry.probability;
        const double total = group.second.totalProbability;
        value = (static_cast<long long>(scale * probability / total) + 5) / 10;
      }

      ProbabilityTable::CItemData data;
      data.color = color;
      data.name = entry.name;
      data.probability = static_cast<double>(value) / 10000.0;
      this->m_list->data.push_back(std::move(data));
    }
  }

  this->m_list->UpdateScrollBar();
}

// OFFSET: 0x00A4EBD0
// FUNCTION: fn_16210
int HighlightKeyword(std::string& text, std::string_view keyword, std::string_view prefix, std::string_view suffix) {
  int count = 0;
  if (FindSubstring(text, keyword) == -1) {
    return 0;
  }

  std::wstring wideText(ATL::CA2WEX<128>(text.c_str(), CP_THREAD_ACP));
  std::wstring lowerText = LowercaseWide(text);
  std::wstring lowerKeyword = LowercaseWide(keyword.data());
  std::wstring widePrefix(ATL::CA2WEX<128>(prefix.data(), CP_THREAD_ACP));
  std::wstring wideSuffix(ATL::CA2WEX<128>(suffix.data(), CP_THREAD_ACP));

  std::size_t position = 0;
  while ((position = lowerText.find(lowerKeyword.data(), position, lowerKeyword.size())) != std::wstring::npos) {
    lowerText.insert(position, widePrefix);
    wideText.insert(position, widePrefix);
    position += lowerKeyword.size() + widePrefix.size();
    lowerText.insert(position, wideSuffix);
    wideText.insert(position, wideSuffix);
    position += suffix.size();
    ++count;
  }

  text = std::string(ATL::CW2AEX<128>(wideText.c_str(), CP_THREAD_ACP));
  return count;
}

namespace ProbabilityTable {

// OFFSET: 0x00A4D620
// FUNCTION: fn_16190
CUIItem::CUIItem() : CUIListItem(), nameText(nullptr), probabilityText(nullptr), backgroundColor(0xFFFFFFFF) {
}

}

// OFFSET: 0x00A4D6A0
// FUNCTION: fn_16191
CUIProbabilityTable::CUIProbabilityTable()
    : m_titleBar(nullptr), m_nameHeader(nullptr), m_searchEdit(nullptr), m_searchButton(nullptr), m_itemName(nullptr), m_probabilityHeader(nullptr),
      m_list(nullptr), m_itemId(0) {
}

