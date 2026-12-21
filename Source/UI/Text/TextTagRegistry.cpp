#include "UI/Text/TextTags.h"

// OFFSET: 0x004877E0
// FUNCTION: fn_49124
// GLOBAL: gl_24559
std::string navigationTagOpening = "<NAVI>";

// OFFSET: 0x004877B0
// FUNCTION: fn_49125
// GLOBAL: gl_24560
std::string navigationTagClosing = "</NAVI>";

// OFFSET: 0x00487630
// FUNCTION: fn_49127
// GLOBAL: gl_24561
std::string itemTagOpening = "<ITEM>";

// OFFSET: 0x00487600
// FUNCTION: fn_49129
// GLOBAL: gl_24562
std::string itemTagClosing = "</ITEM>";

// OFFSET: 0x004875A0
// FUNCTION: fn_49130
// GLOBAL: gl_24563
std::string itemLinkTagOpening = "<ITEML>";

// OFFSET: 0x00487540
// FUNCTION: fn_49131
// GLOBAL: gl_24564
std::string itemLinkTagClosing = "</ITEML>";

// OFFSET: 0x00487AF0
// FUNCTION: fn_48942
// GLOBAL: gl_24558
std::vector<CTagPrototype> g_textTagRegistry = BuildTextTagRegistry();

// OFFSET: 0x009B9170
// FUNCTION: fn_13875
std::vector<CTagPrototype> BuildTextTagRegistry() {
  std::vector<CTagPrototype> registry;
  registry.push_back(CTagPrototype(438, navigationTagOpening, navigationTagClosing));
  registry.push_back(CTagPrototype(464, itemTagOpening, itemTagClosing));
  registry.push_back(CTagPrototype(501, itemLinkTagOpening, itemLinkTagClosing));
  return registry;
}
