#include "UI/Gauges/UIBarGraph.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Utility/Text/FormatString.h"
#include <cstdio>
#include <algorithm>
#include "UI/Text/UIStaticText.h"
#include "Security/SecondPwdRandom.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Text/UITextViewer.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Skill/UIGraffiStrboxWnd.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"

#include <string>

// OFFSET: 0x008C7C50
// FUNCTION: fn_11942
UIGraffiStrboxWnd::UIGraffiStrboxWnd()
    : UIFrameWnd(0) {
}

