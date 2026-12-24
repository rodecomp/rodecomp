#include "Render/Renderer.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Dialogs/UIVideoWnd.h"

#include "Contents/Tables/MessageTable.h"
#include "Contents/Movies/BinkMovie.h"
#include "Contents/Sound/SoundMgr.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Window/WindowManagerWindows.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <string>

// OFFSET: 0x00AB40C0
// FUNCTION: fn_17437
UIVideoWnd::UIVideoWnd()
    : UIWindow(1), m_movie(nullptr), m_texture(nullptr), m_savedVolume(-1) {
  this->m_movie = new BinkMovie();
}

// OFFSET: 0x00AB41B0
// FUNCTION: fn_48392
// OFFSET: 0x00AB42C0
// FUNCTION: fn_17439
UIVideoWnd::~UIVideoWnd() {
  if (this->m_texture) {
    delete this->m_texture;
    this->m_texture = nullptr;
  }

  delete this->m_movie;

  if (this->m_savedVolume != -1) {
    g_soundMgr->SetVolume(this->m_savedVolume);
  }
}

// OFFSET: 0x00AB4060
// FUNCTION: fn_17436
UISkipButton::UISkipButton() : UIButton() {
}

// OFFSET: 0x00AB4380
// FUNCTION: fn_17440
bool UIVideoWnd::IsFrameWnd() {
  return true;
}

// OFFSET: 0x00AB4390
// FUNCTION: fn_17441
void UIVideoWnd::OnCreate(int width, int height) {
  UISkipButton* button = new UISkipButton();
  button->SetSize(127, 43);
  button->Move(width - button->geometry.width - 33, height - button->geometry.height - 110);
  button->SetId(ID_CLOSE_VIDEO);
  this->AddChild(button);
}

// OFFSET: 0x00AB4460
// FUNCTION: fn_17442
void UISkipButton::Paint() {
  this->ClearSurface(0xFF000000);
  std::string text = "SKIP>";
  const int textWidth = this->TextWidth(text.c_str(), 0, 0, 30, 1, 0);
  const int textHeight = this->TextHeight(text.c_str(), 0, 0, 30, 1, 0);
  const std::uint32_t color = this->geometry.state == BUTTON_STATE_HOVER ? 0x4EC7FF : 0xFFFFFF;
  this->DrawTextAt(static_cast<int>(static_cast<float>(this->geometry.width - textWidth) * 0.5f + 5.0f),
    static_cast<int>(static_cast<float>(this->geometry.height - textHeight) * 0.5f), text.c_str(), 0, 0, 30, color, 1, 0
  );
}

// OFFSET: 0x00AB4600
// FUNCTION: fn_17443
void UIVideoWnd::Paint() {
  this->SetSolid(this->geometry.width, this->geometry.height, 0xFF000000);
  if (this->m_movie->State() != BINK_MOVIE_PLAYING) {
    return;
  }

  const BinkHandle* handle = this->m_movie->Handle();
  const int movieWidth = handle->width;
  const int movieHeight = handle->height;
  const int width = this->geometry.width;
  const int height = this->geometry.height;
  const float scaled = (std::min)(static_cast<float>(height), static_cast<float>(movieHeight) / static_cast<float>(movieWidth) * static_cast<float>(width));
  const int videoHeight = static_cast<int>(scaled);
  this->DrawStretched(0, static_cast<int>((height - videoHeight) * 0.5), this->m_texture, 0xFFFFFFFF, width, videoHeight);
}

// OFFSET: 0x00AB4680
// FUNCTION: fn_17444
void UIVideoWnd::OnProcess() {
  if (this->m_movie->Update() == true && this->m_movie->CopyTo(this->m_texture) == true) {
    this->Invalidate();
  }

  if (this->m_movie->State() == BINK_MOVIE_FINISHED) {
    g_windowMgr.CloseWindow(WID_VIDEOWND);
  }
}

// OFFSET: 0x00AB46D0
// FUNCTION: fn_17445
int UIVideoWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    if (argument1 == ID_CLOSE_VIDEO) {
      g_windowMgr.CloseWindow(WID_VIDEOWND);
    }
    break;
  case UM_DEFPUSH:
    if (argument1 == 27) {
      this->SendMsg(nullptr, UM_CLOSE, 0, 0, 0, 0);
    }
    break;
  case UM_CLOSE:
    if (g_windowMgr.Confirm(LookupMessage(MSI_STOP_VIDEO), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
      g_windowMgr.CloseWindow(WID_VIDEOWND);
    }
    break;
  case UM_OPEN_VIDEO:
    if (this->m_movie->Open(reinterpret_cast<const char*>(argument1), 0, false) && this->m_movie) {
      if (this->m_texture) {
        g_texMgr.Remove(this->m_texture);
        this->m_texture = nullptr;
      }

      const BinkHandle* handle = this->m_movie->Handle();
      this->m_texture = g_texMgr.CreateTexture(handle->width, handle->height, TextureFormat::A8R8G8B8, false, false);
    }
    break;
  case UM_SET_VIDEO_VOLUME:
    BinkSetVolume(this->m_movie->Handle(), 0, argument1 << 8);
    if (argument2 == 0) {
      this->m_savedVolume = g_soundMgr->Volume();
      g_soundMgr->SetVolume(0);
    }
    break;
  case UM_TOGGLE_VIDEO_PAUSE: {
    BinkHandle* handle = this->m_movie->Handle();
    if (handle->paused == 1) {
      BinkPause(handle, 0);
    } else {
      BinkPause(handle, 1);
    }
    break;
  }
  }

  return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}
