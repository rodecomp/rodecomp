#include <cstddef>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

#include "UI/Window/UIControl.h"

#include "UI/Lists/UIListBoxTemplate.h"
#include "UI/Text/UIStaticTextControl.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

// OFFSET: 0x009F0E50
// FUNCTION: fn_14680
void CUIStaticText::SetText(std::string_view value) {
  this->text.assign(value.data(), value.size());
  this->UpdateText();
}

