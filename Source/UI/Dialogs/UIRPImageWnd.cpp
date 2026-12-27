#include "UI/Dialogs/UIRPImageWnd.h"
#include "UI/SkillDelayInfo/SkillDelayInfo.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Text/UIStaticTextControl.h"
#include "Utility/Text/StringUtil.h"

// OFFSET: 0x0086E310
// FUNCTION: fn_11068
UIRPImageWnd::UIRPImageWnd(std::string imageName, int imageCount)
    : UIWindow(1), m_imageName(imageName), m_imageCount(imageCount) {
}

// OFFSET: 0x00871770
// FUNCTION: fn_51246
UIRPImageWnd::~UIRPImageWnd() = default;

// OFFSET: 0x00A77200
// FUNCTION: fn_16872
CUISkillDelayInfo::CUISkillDelayInfo()
    : titleBar(nullptr), skillNameText(nullptr), labels{nullptr, nullptr, nullptr}, columns{nullptr, nullptr, nullptr, nullptr},
      delayList(nullptr), description(nullptr), backgroundColor(0), borderColor(0), skillId(SKILLID_NORMAL_END) {
}

namespace SkillDelayInfo {
// OFFSET: 0x00A77160
// FUNCTION: fn_16871
CUIDelayItem::CUIDelayItem() : CUIListItem(), level(nullptr), times(), backgroundColor(0), borderColor(0) {
}
}

namespace SkillDelayInfo {
// OFFSET: 0x00A77350
// FUNCTION: fn_16873
CUITime::CUITime() : CUIControl(), text(nullptr) {
}
}


// OFFSET: 0x00A776C0
// FUNCTION: fn_51302
SkillDelayInfo::CUIDelayItem::~CUIDelayItem() = default;

namespace SkillDelayInfo {
// OFFSET: 0x00A77770
// FUNCTION: fn_49273
// OFFSET: 0x00A778C0
// FUNCTION: fn_16877
CUITime::~CUITime() = default;
}
