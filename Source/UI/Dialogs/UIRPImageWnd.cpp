#include "UI/Dialogs/UIRPImageWnd.h"

// OFFSET: 0x0086E310
// FUNCTION: fn_11068
UIRPImageWnd::UIRPImageWnd(std::string imageName, int imageCount)
    : UIWindow(1), m_imageName(imageName), m_imageCount(imageCount) {
}

// OFFSET: 0x00871770
// FUNCTION: fn_51246
UIRPImageWnd::~UIRPImageWnd() = default;
