#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/ResourceMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowId.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

template <>
template <>
// OFFSET: 0x00738100
// FUNCTION: fn_07663
constexpr void std::vector<MiniPartyIconPosition, std::allocator<MiniPartyIconPosition>>::_Resize_reallocate<std::_Value_init_tag>(
  const size_type _Newsize, std::_Value_init_tag const& _Val
) {
  if (_Newsize > max_size()) {
    _Xlength();
  }

  auto& _My_data = _Mypair._Myval2;
  pointer& _Myfirst = _My_data._Myfirst;
  pointer& _Mylast = _My_data._Mylast;

  const auto _Oldsize = static_cast<size_type>(_Mylast - _Myfirst);
  const size_type _Newcapacity = _Calculate_growth(_Newsize);

  const pointer _Newvec = _Getal().allocate(_Newcapacity);
  const pointer _Appended_first = _Newvec + _Oldsize;
  pointer _Appended_last = _Appended_first;

  _TRY_BEGIN
  _Appended_last = _Ufill(_Appended_first, _Newsize - _Oldsize, _Val);
  _Umove_if_noexcept(_Myfirst, _Mylast, _Newvec);
  _CATCH_ALL
  _Destroy(_Appended_first, _Appended_last);
  _Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END

  _Change_array(_Newvec, _Newsize, _Newcapacity);
}

template <>
// OFFSET: 0x00738400
// FUNCTION: fn_07665
constexpr std::vector<MiniPartyIconPosition,std::allocator<MiniPartyIconPosition> >::~vector() noexcept {
  _Tidy();
}

// OFFSET: 0x007382E0
// FUNCTION: fn_07664
UIDragMiniPartyWnd::UIDragMiniPartyWnd(MessengerMember member)
    : UIFrameWnd(0), member(member), gauge(nullptr), sizeMode(0) {
  this->geometry.state = 0;
}

// OFFSET: 0x00738500
// FUNCTION: fn_49269
// OFFSET: 0x00738590
// FUNCTION: fn_07667
UIDragMiniPartyWnd::~UIDragMiniPartyWnd() = default;

// OFFSET: 0x00738640
// FUNCTION: fn_07669
void UIDragMiniPartyWnd::OnCreate(int, int) {
  this->iconPositions.resize(2);
  this->iconPositions[0] = {5, 5, 34};
  this->iconPositions[1] = {4, 1, 27};

  if (!this->gauge) {
    this->gauge = new UIPcGage();
    this->gauge->SetSize(60, 5);
    this->gauge->Move(54, 25);
    this->AddChild(this->gauge);
  }
}

// OFFSET: 0x007387A0
// FUNCTION: fn_07670
void UIDragMiniPartyWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  std::string prefix = "유저인터페이스\\renewalparty\\";
  if (!this->member.valid) {
    return;
  }
  const int job = this->member.job;
  int yOffset = 0;
  int dead = 0;
  if (this->member.dead == 1) {
    dead = 1;
  } else if (g_session.m_aid == this->member.accountId) {
    if (g_modeMgr.GetGameMode()->isPlayerDead == 1) {
      dead = 1;
    }
  }
  if (this->member.leader == 0) {
    yOffset = 2;
  }
  char path[256];
  if (!dead) {
    sprintf(path, "%sicon_jobs_%d.bmp", prefix.c_str(), job);
  } else {
    sprintf(path, "%sicon_jobs_%d_die.bmp", prefix.c_str(), job);
  }
  this->DrawBitmap(
    this->iconPositions[this->sizeMode].x,
    this->iconPositions[this->sizeMode].y + yOffset,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path))),
    true
  );

  if (this->member.leader == 0) {
    sprintf(path, "%sico_partyCrown.bmp", prefix.c_str());
    CBitmapRes* crownBmp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
    this->DrawBitmap(this->iconPositions[this->sizeMode].x + 2, 0, crownBmp, true);
  }

  const std::string mapName = g_session.GetMapDisplayName(this->member.map.c_str());
  char text[256];
  sprintf(text, "%d %s(%s)", this->member.level, this->member.name.c_str(), mapName.c_str());
  std::string clipped = this->FitDisplayText(this->geometry.width - 67, text, 0, 12, 1);
  this->DrawTextAt(
    this->iconPositions[this->sizeMode].x + 28,
    this->iconPositions[this->sizeMode].y + 3,
    clipped.c_str(),
    0,
    0,
    12,
    0x00B07F72,
    1,
    0
  );

  if (this->gauge) {
    char hpText[128];
    sprintf(hpText, "%d/%d", this->gauge->current, this->gauge->maximum);
    const int len = static_cast<int>(strlen(hpText));
    const int hpY = this->gauge->geometry.y - 4;
    const int hpX = this->gauge->geometry.x + 66;
    this->DrawTextAt(
      hpX,
      hpY,
      hpText,
      len,
      0,
      10,
      0,
      0,
      0
    );
  }

  memset(text, 0, 0x100);
  if (this->member.offline == 0) {
    if (this->member.accountId == g_session.m_aid) {
      sprintf(text, "%sicon_party_me.bmp", prefix.c_str());
    } else {
      sprintf(text, "%sicon_party_on.bmp", prefix.c_str());
    }
  } else {
    sprintf(text, "%sicon_party_off.bmp", prefix.c_str());
  }

  CBitmapRes* statusBmp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(text)));
  if (this->gauge) {
    const int statusY = this->gauge->geometry.y - 5;
    const int statusX = static_cast<int>(this->geometry.width * 0.8f);
    this->DrawBitmap(statusX, statusY, statusBmp, true);
  }
}

// OFFSET: 0x00738630
// FUNCTION: fn_07668
void UIDragMiniPartyWnd::MoveGauge(int x, int y) {
  this->gauge->Move(x, y);
}

// OFFSET: 0x00738CE0
// FUNCTION: fn_07671
void UIDragMiniPartyWnd::OnLBtnUp(int x, int y) {
  auto* window = static_cast<UIMessengerGroupWnd*>(g_windowMgr.LookupWindow(WID_MESSENGERGROUPWND));
  if (window) {
    window->DropMember(x + this->geometry.x, y + this->geometry.y, this->memberIndex);
  }
}

// OFFSET: 0x00738D20
// FUNCTION: fn_07672
void UIDragMiniPartyWnd::RemoveGauge() {
  this->RemoveChild(this->gauge, 1);
  this->gauge = nullptr;
}

// OFFSET: 0x00738D50
// FUNCTION: fn_07674
void UIDragMiniPartyWnd::SetDragStartPosition(int first, int second) {
  this->dragStartX = first;
  this->dragStartY = second;
}

// OFFSET: 0x00738D40
// FUNCTION: fn_07673
void UIDragMiniPartyWnd::SetGaugeValues(int current, int maximum) {
  this->gauge->SetValues(current, maximum);
}

// OFFSET: 0x00739330
// FUNCTION: fn_07685
UIJobIconButton::UIJobIconButton() : UIBitmapButton() {
  this->offline = 0;
}

