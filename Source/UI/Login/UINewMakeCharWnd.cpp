#include "Render/DeviceContext/DCSurface.h"
#include "Contents/Sprites/SpriteLayerOrder.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Jobs/JobId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Login/UINewMakeCharWnd.h"

#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Sprites/SpriteRidingOffset.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Sprites/ImfResource.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Utility/Timestamp.h"
#include "Client/Mode/CLoginMode.h"
#include "UI/Buttons/UIButton.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include <cstdio>
#include <cstring>
#include <new>
#include <string>
#include <timeapi.h>
#include "Contents/Tables/ForbiddenWords.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Login/UIDescriptRace.h"
#include "UI/Text/UIStaticText.h"
#include <mbstring.h>

// OFFSET: 0x0046E140
// FUNCTION: fn_49064
// GLOBAL: gl_25613
static const std::string s_makeCharItemLinkOpen = "<ITEML>";

// OFFSET: 0x0046E0E0
// FUNCTION: fn_49065
// GLOBAL: gl_25614
static const std::string s_makeCharItemLinkClose = "</ITEML>";

// OFFSET: 0x007D9960
// FUNCTION: fn_09607
UIHairBitmap::UIHairBitmap() : UIBitmapButton() {
}

// OFFSET: 0x007D99C0
// FUNCTION: fn_09608
UIHairStyleButton::UIHairStyleButton(int style, int sex)
    : UIBitmapButton(), m_style(style), m_sex(sex), m_race(CREATION_RACE_HUMAN), m_preview(nullptr), m_selected(false) {
}

// OFFSET: 0x007D9A50
// FUNCTION: fn_09609
UINewMakeCharWnd::UINewMakeCharWnd()
    : UIFrameWnd(0) {
  this->m_race = CREATION_RACE_HUMAN;
  this->m_nameEdit = nullptr;
  this->m_raceViews[CREATION_RACE_HUMAN] = nullptr;
  this->m_raceViews[CREATION_RACE_DORAM] = nullptr;
  this->geometry.animationFrame = 0;

  {
    const int* preset = reinterpret_cast<const int*>(g_modeMgr.currentMode->SendMsg(LMM_GET_CHAR_PARAM, 0, 0, 0, 0));
    for (int i = 0; i < 6; ++i) {
      this->m_character.stats[i] = static_cast<unsigned char>(preset[i]);
    }
    this->m_character.headPalette = static_cast<short>(preset[6]);
    this->m_character.head = static_cast<short>(preset[7]);

    this->m_character.name[0] = 0;
    this->m_character.job = 0;
    this->m_character.level = 1;
    this->m_character.skillPoint = 1;
    this->m_character.jobPoint = 0;
    this->m_character.maxHp = 100;
    this->m_character.hp = 100;
    this->m_character.maxSp = 100;
    this->m_character.sp = 100;
    this->m_character.exp = 0;
    this->m_character.slot = g_charInfo.slot;
    this->m_character.headPalette = 0;
    this->m_character.bodyStyle = 0;
    this->m_character.shield = 0;
    this->m_character.accessory2 = 0;
    this->m_character.accessory3 = 0;
    this->m_character.bodyCostume = 0;
    this->m_character.sex = static_cast<unsigned char>(g_session.m_sex);
    this->m_view.x = 500;
    this->m_view.y = 228;
    this->m_view.actionBase = 0;
    this->m_view.action = 0;
    this->m_view.frame = 0;

    this->m_view.actionNames[0] = static_cast<const std::string&>(g_session.GetBodyActionResourceName(this->m_character.job, this->m_character.sex, 0, 0));
    this->m_view.spriteNames[0] = static_cast<const std::string&>(g_session.GetBodySprName(this->m_character.job, this->m_character.sex, 0, 0));

    if (!g_session.IsDoramJob(this->m_character.job) && this->m_character.sex == SEX_MALE && 13 == this->m_character.head) {
      this->m_character.head = 14;
    }

    int head = this->m_character.head;
    this->m_view.actionNames[1] = static_cast<const std::string&>(g_session.GetHeadActName(this->m_character.job, this->m_character.sex, &head));
    this->m_view.spriteNames[1] = static_cast<const std::string&>(g_session.GetHeadSprName(this->m_character.job, this->m_character.sex, &head));

    const int bodyPalette = this->m_character.bodyStyle;
    this->m_character.head = static_cast<short>(head);
    this->m_view.bodyPalette = bodyPalette;
    if (bodyPalette > 0) {
      this->m_view.bodyPaletteName =
        static_cast<const std::string&>(g_session.GetBodyPalName(this->m_character.job, this->m_character.sex, bodyPalette, 0, 0, 0));
    }

    const int headPalette = this->m_character.headPalette;
    this->m_view.headPalette = headPalette;
    if (headPalette > 0) {
      this->m_view.headPaletteName = static_cast<const std::string&>(g_session.GetHeadPalName(head, this->m_character.job, this->m_character.sex, headPalette));
    }

    this->m_view.imfName = g_session.GetBodyImfName(this->m_character.job, this->m_character.sex, this->m_character.head, this->m_character.bodyCostume);
  }

  this->previewState = 0;
  this->m_startTime = timeGetTime();
  this->previewCounter = 0;
  this->previewPhase = 0;
  std::memset(this->hairStyleButtonStorage, 0, sizeof this->hairStyleButtonStorage);
  std::memset(this->hairColorButtonStorage, 0, sizeof this->hairColorButtonStorage);
  this->hairColorButtonByte = 0;
  this->genderButtonStorage = 0;
}

// OFFSET: 0x007DA030
// FUNCTION: fn_51282
UIHairBitmap::~UIHairBitmap() = default;

// OFFSET: 0x007DA0D0
// FUNCTION: fn_51283
UINewMakeCharWnd::~UINewMakeCharWnd() = default;

// OFFSET: 0x007DA080
// FUNCTION: fn_48545
UIHairStyleButton::~UIHairStyleButton() = default;

// OFFSET: 0x007DB320
// FUNCTION: fn_09617
void UIHairBitmap::OnLBtnDown(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnDown(x, y);
  }
}

// OFFSET: 0x007DB300
// FUNCTION: fn_09616
void UIHairBitmap::OnLBtnDblClk(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnDblClk(x, y);
  }
}

// OFFSET: 0x007DB380
// FUNCTION: fn_09620
void UIHairBitmap::OnMouseMove(int x, int y) {
  if (this->parent) {
    this->parent->OnMouseMove(x, y);
  }
}

// OFFSET: 0x007DB360
// FUNCTION: fn_09619
void UIHairBitmap::OnMouseHover(int x, int y) {
  if (this->parent) {
    this->parent->OnMouseHover(x, y);
  }
}

// OFFSET: 0x007DB3A0
// FUNCTION: fn_09621
void UIHairBitmap::OnMouseCheck(int x, int y) {
  if (this->parent) {
    this->parent->OnMouseCheck(x, y);
  }
}

// OFFSET: 0x007DB3C0
// FUNCTION: fn_09622
void UIHairBitmap::ResetCursor(int x, int y) {
  if (this->parent) {
    this->parent->ResetCursor(x, y);
  }
}

// OFFSET: 0x007DB340
// FUNCTION: fn_09618
void UIHairBitmap::OnLBtnUp(int x, int y) {
  if (this->parent) {
    this->parent->OnLBtnUp(x, y);
  }
}

// OFFSET: 0x007DB030
// FUNCTION: fn_09615
void UINewMakeCharWnd::Paint() {
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\make_character_ver2\\bg_makeBg.bmp"))), false);
  this->DrawTextAt(44, 17, LookupMessage(MSI_MAKECHARWND_TITLE), 0, 0, 12, 0x5F5F5F, 1, 0);

  for (int i = 0; i < 2; ++i) {
    CImfRes* offsets = static_cast<CImfRes*>(ResourceMgr::Instance().Load(this->m_view.imfName.c_str()));
    CActRes* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->m_view.actionNames[i].c_str()));
    CSprRes* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(this->m_view.spriteNames[i].c_str()));
    const ActionFrame& frame = action->Frame(this->m_view.action, this->m_view.frame);
    POINT offset = offsets->GetLongPoint(i, this->m_view.action, this->m_view.frame);

    if (i == SPRITE_LAYER_HEAD) {
      CActRes* first = static_cast<CActRes*>(ResourceMgr::Instance().Load(this->m_view.actionNames[SPRITE_LAYER_BODY].c_str()));
      const ActionFrame& firstFrame = first->Frame(this->m_view.action, this->m_view.frame);
      if (frame.anchorCount != 0 && firstFrame.anchorCount != 0 && frame.anchors[0].attachmentId == firstFrame.anchors[0].attachmentId) {
        offset.x += firstFrame.anchors[0].x - frame.anchors[0].x;
        offset.y += firstFrame.anchors[0].y - frame.anchors[0].y;
      }
    }

    const std::uint32_t* palette = sprite->palette;
    switch (i) {
    case SPRITE_LAYER_BODY:
      if (this->m_view.bodyPalette > 0) {
        CPaletteRes* bodyPalette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->m_view.bodyPaletteName.c_str()));
        palette = bodyPalette->palette;
      }
      break;
    case SPRITE_LAYER_HEAD:
      if (this->m_view.headPalette > 0) {
        CPaletteRes* headPalette = static_cast<CPaletteRes*>(ResourceMgr::Instance().Load(this->m_view.headPaletteName.c_str()));
        palette = headPalette->palette;
      }
      break;
    }

    const SpriteFrameCell& cell = frame.Cell(i);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    SpriteAtlasRecord record{};
    CTexture* texture;
    if (cell.imageType == 0) {
      texture = g_renderer->atlas.Find(image, palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, palette, record);
      }
    } else {
      texture = image->surface;
    }

    this->geometry.surface->DrawSurface(
      this->m_view.x + offset.x + cell.x, this->m_view.y + offset.y + cell.y, texture, static_cast<int>(record.u0 * 256.0f),
      static_cast<int>(record.v0 * 256.0f), image->width, image->height, cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
    );
  }
}

// OFFSET: 0x007DB3E0
// FUNCTION: fn_09623
void UINewMakeCharWnd::OnProcess() {
  this->m_raceViews[this->m_race]->Invalidate();
}

// OFFSET: 0x007DB400
// FUNCTION: fn_09624
int UIHairStyleButton::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETSTATE: {
    const bool previous = this->m_selected;
    this->m_selected = argument1 != 0;
    if (previous != this->m_selected) {
      if (argument1) {
        this->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_select.bmp", BUTTON_STATE_NORMAL, 0);
        this->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_select.bmp", BUTTON_STATE_HOVER, 0);
        this->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_select.bmp", BUTTON_STATE_PRESSED, 0);
      } else {
        this->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_normal.bmp", BUTTON_STATE_NORMAL, 0);
        this->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_over.bmp", BUTTON_STATE_HOVER, 0);
      }
      this->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_select.bmp", BUTTON_STATE_PRESSED, 0);
      this->Invalidate();
    }
    break;
  }
  case UM_SETCURITEM: {
    char name[128] = {};
    if (this->m_race == CREATION_RACE_HUMAN) {
      if (this->m_style > 22) {
        if (this->m_preview) {
          this->m_preview->Enable(0);
          this->InvalidateChildren();
        }
        return 0;
      }
      this->m_preview->Enable(1);
      sprintf_s(
        name, this->m_sex != 0 ? "유저인터페이스\\make_character_ver2\\img_hairStyle%02d.bmp" : "유저인터페이스\\make_character_ver2\\img_hairStyle_girl%02d.bmp",
        this->m_style + 1
      );
    } else if (this->m_race == CREATION_RACE_DORAM) {
      if (this->m_style > 5) {
        if (this->m_preview) {
          this->m_preview->Enable(0);
          this->InvalidateChildren();
        }
        return 0;
      }
      this->m_preview->Enable(1);
      if (this->m_sex == 0) {
        sprintf_s(name, "유저인터페이스\\make_character_ver2\\img_hairStyle_doramGirl%02d.bmp", this->m_style + 1);
      } else {
        sprintf_s(name, "유저인터페이스\\make_character_ver2\\img_hairStyle_doramBoy%02d.bmp", this->m_style + 1);
      }
    }
    if (this->m_preview) {
      this->m_preview->SetBitmap(name, BUTTON_STATE_NORMAL, 0);
      this->m_preview->SetBitmap(name, BUTTON_STATE_HOVER, 0);
      this->m_preview->SetBitmap(name, BUTTON_STATE_PRESSED, 0);
      this->m_preview->SetBitmap("유저인터페이스\\make_character_ver2\\img_hairStyle_none.bmp", BUTTON_STATE_DISABLED, 0);
    }
    this->InvalidateChildren();
    break;
  }
  default:
    UIBitmapButton::SendMsg(sender, message, argument1, argument2, argument3, argument4);
    break;
  }
  return 0;
}

// OFFSET: 0x007DA290
// FUNCTION: fn_09613
void UIHairStyleButton::OnCreate(int width, int height) {
  this->m_preview = new (std::nothrow) UIHairBitmap();
  this->m_preview->SetSize(36, 37);
  this->AddChild(this->m_preview);
  this->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
}

// OFFSET: 0x007DBFD0
// FUNCTION: fn_09626
void UINewMakeCharWnd::UpdatePreviewResources() {
  this->m_view.actionNames[0] =
    static_cast<const std::string&>(g_session.GetBodyActionResourceName(this->m_character.job, this->m_character.sex, this->m_character.job, 0));
  this->m_view.spriteNames[0] =
    static_cast<const std::string&>(g_session.GetBodySprName(this->m_character.job, this->m_character.sex, this->m_character.job, 0));
  int head = this->m_character.head;
  this->m_view.actionNames[1] = static_cast<const std::string&>(g_session.GetHeadActName(this->m_character.job, this->m_character.sex, &head));
  this->m_view.spriteNames[1] = static_cast<const std::string&>(g_session.GetHeadSprName(this->m_character.job, this->m_character.sex, &head));

  const int bodyPalette = this->m_character.bodyStyle;
  this->m_character.head = static_cast<short>(head);
  this->m_view.bodyPalette = bodyPalette;
  if (bodyPalette > 0) {
    this->m_view.bodyPaletteName =
      static_cast<const std::string&>(g_session.GetBodyPalName(this->m_character.job, this->m_character.sex, bodyPalette, this->m_character.job, 0, 0));
  }

  const int headPalette = this->m_character.headPalette;
  this->m_view.headPalette = headPalette;
  if (headPalette > 0) {
    this->m_view.headPaletteName = static_cast<const std::string&>(g_session.GetHeadPalName(head, this->m_character.job, this->m_character.sex, headPalette));
  }

  this->m_view.imfName = g_session.GetBodyImfName(this->m_character.job, this->m_character.sex, this->m_character.head, this->m_character.bodyCostume);
}

// OFFSET: 0x007DA340
// FUNCTION: fn_09614
void UINewMakeCharWnd::OnCreate(int width, int height) {
  UIBitmapButton* closeButton = new UIBitmapButton();
  closeButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_close_normal.bmp", BUTTON_STATE_NORMAL, 0);
  closeButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_close_over.bmp", BUTTON_STATE_HOVER, 0);
  closeButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_close_press.bmp", BUTTON_STATE_PRESSED, 0);
  closeButton->SetSize(closeButton->BitmapWidth(), closeButton->BitmapHeight());
  closeButton->Move(768, 9);
  closeButton->SetId(ID_CANCEL);
  this->AddChild(closeButton);

  UIBmpTextButton* makeButton = new UIBmpTextButton();
  makeButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_make_normal.bmp", BUTTON_STATE_NORMAL, 0);
  makeButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_make_over.bmp", BUTTON_STATE_HOVER, 0);
  makeButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_make_press.bmp", BUTTON_STATE_PRESSED, 0);
  makeButton->SetSize(makeButton->BitmapWidth(), makeButton->BitmapHeight());
  makeButton->Move(616, 379);
  makeButton->SetText(LookupMessage(MSI_MAKECHARWND_CREATE));
  makeButton->AddTextStyle(BUTTON_STATE_NORMAL, 14, 0x313131, 1, 1, -1000, -1000);
  makeButton->AddTextStyle(BUTTON_STATE_HOVER, 14, 0x313131, 1, 1, -1000, -1000);
  makeButton->AddTextStyle(BUTTON_STATE_PRESSED, 14, 0x313131, 1, 1, -1000, -1000);
  makeButton->SetId(ID_OK);
  this->AddChild(makeButton);

  UIBmpTextButton* cancelButton = new UIBmpTextButton();
  cancelButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_make_normal.bmp", BUTTON_STATE_NORMAL, 0);
  cancelButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_make_over.bmp", BUTTON_STATE_HOVER, 0);
  cancelButton->SetBitmap("유저인터페이스\\make_character_ver2\\bt_make_press.bmp", BUTTON_STATE_PRESSED, 0);
  cancelButton->SetSize(cancelButton->BitmapWidth(), cancelButton->BitmapHeight());
  cancelButton->Move(25, 379);
  cancelButton->SetText(LookupMessage(MSI_MAKECHARWND_CLOSE));
  cancelButton->AddTextStyle(BUTTON_STATE_NORMAL, 14, 0x313131, 1, 1, -1000, -1000);
  cancelButton->AddTextStyle(BUTTON_STATE_HOVER, 14, 0x313131, 1, 1, -1000, -1000);
  cancelButton->AddTextStyle(BUTTON_STATE_PRESSED, 14, 0x313131, 1, 1, -1000, -1000);
  cancelButton->SetId(ID_CANCEL);
  this->AddChild(cancelButton);

  this->m_nameEdit = new UIEditCtrl2();
  this->m_nameEdit->SetSize(130, 20);
  this->m_nameEdit->Move(435, 268);
  this->m_nameEdit->maximum = 23;
  this->AddChild(this->m_nameEdit);

  UIDescriptRace* human = new UIDescriptRace(CREATION_RACE_HUMAN);
  human->SetBitmap("유저인터페이스\\make_character_ver2\\img_human_off.bmp", BUTTON_STATE_NORMAL, 0);
  human->SetBitmap("유저인터페이스\\make_character_ver2\\img_human_on.bmp", BUTTON_STATE_HOVER, 0);
  human->SetBitmap("유저인터페이스\\make_character_ver2\\img_human_on.bmp", BUTTON_STATE_PRESSED, 0);
  human->SetSize(human->BitmapWidth(), human->BitmapHeight());
  human->Move(21, 36);
  this->m_raceViews[CREATION_RACE_HUMAN] = human;
  this->AddChild(human);

  UIDescriptRace* doram = new UIDescriptRace(CREATION_RACE_DORAM);
  const char* doramNormal;
  const char* doramActive;
  if (!g_session.m_makeableDoram) {
    doramActive = "유저인터페이스\\make_character_ver2\\img_doram_comingSoon.bmp";
    doramNormal = doramActive;
  } else {
    doramActive = "유저인터페이스\\make_character_ver2\\img_doram_on.bmp";
    doramNormal = "유저인터페이스\\make_character_ver2\\img_doram_off.bmp";
  }
  doram->SetBitmap(doramNormal, BUTTON_STATE_NORMAL, 0);
  doram->SetBitmap(doramActive, BUTTON_STATE_HOVER, 0);
  doram->SetBitmap(doramActive, BUTTON_STATE_PRESSED, 0);
  doram->SetSize(doram->BitmapWidth(), doram->BitmapHeight());
  doram->Move(21, 202);
  this->m_raceViews[CREATION_RACE_DORAM] = doram;
  this->AddChild(doram);

  this->m_genderButtons[1] = new UIBitmapButton();
  this->m_genderButtons[1]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_male_off.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_genderButtons[1]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_male_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_genderButtons[1]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_male_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_genderButtons[1]->SetSize(this->m_genderButtons[1]->BitmapWidth(), this->m_genderButtons[1]->BitmapHeight());
  this->m_genderButtons[1]->Move(437, 59);
  this->m_genderButtons[1]->SetId(MAKECHAR_BUTTON_GENDER);
  this->AddChild(this->m_genderButtons[1]);

  this->m_genderButtons[0] = new UIBitmapButton();
  this->m_genderButtons[0]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_female_off.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_genderButtons[0]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_female_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_genderButtons[0]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_female_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_genderButtons[0]->SetSize(this->m_genderButtons[0]->BitmapWidth(), this->m_genderButtons[0]->BitmapHeight());
  this->m_genderButtons[0]->Move(500, 59);
  this->m_genderButtons[0]->SetId(MAKECHAR_BUTTON_GENDER);
  this->AddChild(this->m_genderButtons[0]);

  if (this->m_character.sex == SEX_MALE) {
    this->m_genderButtons[1]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_male_on.bmp", BUTTON_STATE_NORMAL, 0);
  } else if (this->m_character.sex == SEX_FEMALE) {
    this->m_genderButtons[0]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_female_on.bmp", BUTTON_STATE_NORMAL, 0);
  }

  UIBitmapButton* leftTurn = new UIBitmapButton();
  leftTurn->SetBitmap("유저인터페이스\\make_character_ver2\\bt_leftTurn_normal.bmp", BUTTON_STATE_NORMAL, 0);
  leftTurn->SetBitmap("유저인터페이스\\make_character_ver2\\bt_leftTurn_over.bmp", BUTTON_STATE_HOVER, 0);
  leftTurn->SetBitmap("유저인터페이스\\make_character_ver2\\bt_leftTurn_press.bmp", BUTTON_STATE_PRESSED, 0);
  leftTurn->SetSize(leftTurn->BitmapWidth(), leftTurn->BitmapHeight());
  leftTurn->Move(426, 179);
  leftTurn->SetId(ID_LEFT);
  leftTurn->m_argument = 0;
  leftTurn->SetTooltip(LookupMessage(MSI_CHARACTER_LEFT_ROLL));
  this->AddChild(leftTurn);

  UIBitmapButton* rightTurn = new UIBitmapButton();
  rightTurn->SetBitmap("유저인터페이스\\make_character_ver2\\bt_rightTurn_normal.bmp", BUTTON_STATE_NORMAL, 0);
  rightTurn->SetBitmap("유저인터페이스\\make_character_ver2\\bt_rightTurn_over.bmp", BUTTON_STATE_HOVER, 0);
  rightTurn->SetBitmap("유저인터페이스\\make_character_ver2\\bt_rightTurn_press.bmp", BUTTON_STATE_PRESSED, 0);
  rightTurn->SetSize(rightTurn->BitmapWidth(), rightTurn->BitmapHeight());
  rightTurn->Move(551, 179);
  rightTurn->SetId(ID_RIGHT);
  rightTurn->m_argument = 0;
  rightTurn->SetTooltip(LookupMessage(MSI_CHARACTER_RIGHT_ROLL));
  this->AddChild(rightTurn);

  UIStaticText* hairStyleTitle = new UIStaticText();
  hairStyleTitle->SetSize(100, 15);
  hairStyleTitle->SetText(LookupMessage(MSI_MAKECHARWND_HAIR_STYLE), 0);
  hairStyleTitle->SetColor(0x40, 0x40, 0x40);
  hairStyleTitle->SetFont(0, 11, 1, 0);
  hairStyleTitle->Move(609, 46);
  this->AddChild(hairStyleTitle);

  for (int index = 0; index < 24; ++index) {
    this->m_hairStyleButtons[index] = new UIHairStyleButton(index, this->m_character.sex);
    this->m_hairStyleButtons[index]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_normal.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_hairStyleButtons[index]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_over.bmp", BUTTON_STATE_HOVER, 0);
    this->m_hairStyleButtons[index]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_hairStyle_select.bmp", BUTTON_STATE_PRESSED, 0);
    this->m_hairStyleButtons[index]->SetSize(36, 37);
    this->m_hairStyleButtons[index]->SetId(MAKECHAR_BUTTON_HAIR_STYLE);
    this->m_hairStyleButtons[index]->Move((index % 4) * 38 + 606, (index / 4) * 37 + 59);
    this->AddChild(this->m_hairStyleButtons[index]);
    if (index == 0) {
      this->m_hairStyleButtons[0]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
    }
  }

  UIStaticText* hairColorTitle = new UIStaticText();
  hairColorTitle->SetSize(100, 15);
  hairColorTitle->SetText(LookupMessage(MSI_MAKECHARWND_HAIR_COLOR), 0);
  hairColorTitle->SetColor(0x40, 0x40, 0x40);
  hairColorTitle->SetFont(0, 11, 1, 0);
  hairColorTitle->Move(609, 287);
  this->AddChild(hairColorTitle);

  char name[128];
  memset(name, 0, sizeof(name));
  for (int index = 0; index < 9; ++index) {
    UIBmpRadioBtn* button = new UIBmpRadioBtn();
    memset(name, 0, 0x40);
    sprintf(name, "유저인터페이스\\make_character_ver2\\color%02d_off.bmp", index + 1);
    button->SetBitmap(name, BUTTON_STATE_NORMAL);
    memset(name, 0, 0x40);
    sprintf(name, "유저인터페이스\\make_character_ver2\\color%02d_over.bmp", index + 1);
    button->SetBitmap(name, BUTTON_STATE_HOVER);
    memset(name, 0, 0x40);
    sprintf(name, "유저인터페이스\\make_character_ver2\\color%02d_on.bmp", index + 1);
    button->SetBitmap(name, BUTTON_STATE_PRESSED);
    if (index == 0) {
      button->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
    }
    button->m_value = 0x1EF;
    button->Move((index % 5) * 27 + 619, (index / 5) * 24 + 306);
    this->m_hairColorButtons[index] = button;
    this->AddChild(button);
  }

  g_windowMgr.SetFocus(this->m_nameEdit);
  this->m_message0 = ID_OK;
}

// OFFSET: 0x007DB630
// FUNCTION: fn_09625
int UINewMakeCharWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_OK: {
      for (int index = 0; index < 2; ++index) {
        if ((g_session.m_makeableDoram || index != CREATION_RACE_DORAM) && sender == this->m_raceViews[index]) {
          return 0;
        }
      }

      if (this->m_nameEdit->Length() < 4) {
        g_windowMgr.Confirm(LookupMessage(MSI_ENTER_NAME_MORE_THAN_4_CHAR), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else if (
        _mbsstr(reinterpret_cast<const unsigned char*>(this->m_nameEdit->Text()), reinterpret_cast<const unsigned char*>(s_makeCharItemLinkOpen.c_str())) !=
          nullptr ||
        _mbsstr(reinterpret_cast<const unsigned char*>(this->m_nameEdit->Text()), reinterpret_cast<const unsigned char*>(s_makeCharItemLinkClose.c_str())) !=
          nullptr
      ) {
        g_windowMgr.Confirm(LookupMessage(MSI_NOT_USING_TAG_TO_NAME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else {
        int valid = TRUE;
        if (g_serviceType == ServiceAmerica && !g_session.ValidateCharacterName(this->m_nameEdit->Text())) {
          valid = FALSE;
        }
        int allowed = g_forbiddenWords.Allows(this->m_nameEdit->Text());
        bool hasControlCharacter = false;
        if (g_session.HasControlCharacter(this->m_nameEdit->Text())) {
          hasControlCharacter = true;
        }
        int blank = g_session.IsBlankString(this->m_nameEdit->Text());

        if (!hasControlCharacter && allowed == TRUE && valid == TRUE && blank == FALSE) {
          if (this->m_nameEdit->Length() >= 24) {
            g_windowMgr.Confirm(LookupMessage(MSI_NAMELENGTH_TOO_LONG), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
            this->m_nameEdit->SetText("");
            return 0;
          }

          char name[24] = {};
          strcpy(name, this->m_nameEdit->Text());
          memcpy(this->m_character.name, name, sizeof(this->m_character.name));
          memcpy_s(&g_charInfo, sizeof(g_charInfo), &this->m_character, sizeof(g_charInfo));
          if (strstr(g_charInfo.name, "\xB1\xD7\xB6\xF3\xBA\xF1\xC6\xBC") != nullptr) {
            return 0;
          }
          _strlwr(name);
          if (strstr(name, "gravity") != nullptr) {
            return 0;
          }
          if ((name[0] == '[' && name[1] == 'g' && name[2] == 'm') || (name[1] == '[' && name[2] == 'g' && name[3] == 'm') ||
              (name[2] == '[' && name[3] == 'g' && name[4] == 'm')) {
            return 0;
          }

          g_modeMgr.currentMode->SendMsg(LMM_SENDCHARINFO, 0, 0, 0, 0);
          g_windowMgr.Schedule(this);
        } else {
          if (hasControlCharacter || !allowed) {
            g_windowMgr.Confirm(LookupMessage(MSI_BAD_NAME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          }
          if (!valid) {
            g_windowMgr.Confirm(LookupMessage(MSI_ENGLISHONLY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          }
          if (blank == TRUE) {
            g_windowMgr.Confirm(LookupMessage(MSI_NO_SPACE_IN_NAME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          }
        }

        {
        CMode* mode = g_modeMgr.currentMode;
        mode->SendMsg(LMM_SET_MAKING_CHAR_NAME, reinterpret_cast<int>(this->m_nameEdit->Text()), 0, 0, 0);
        int payload[8];
        for (int index = 0; index < 6; ++index) {
          payload[index] = this->m_character.stats[index];
        }
        payload[6] = this->m_character.headPalette;
        payload[7] = this->m_character.head;
        mode->SendMsg(LMM_SET_CHAR_PARAM, reinterpret_cast<int>(payload), 0, 0, 0);
        }
      }
      return 0;
    }

    case ID_CANCEL:
      g_windowMgr.Schedule(this);
      g_modeMgr.currentMode->SendMsg(MM_COMMAND, LMM_SELECTCHARACTER, 0, 0, 0);
      return 0;

    case ID_SLOT:
      if (g_session.m_makeableDoram || sender != this->m_raceViews[CREATION_RACE_DORAM]) {
        for (int index = 0; index < 2; ++index) {
          if (sender == this->m_raceViews[index]) {
            this->m_race = index;
            this->m_raceViews[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
          } else {
            this->m_raceViews[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
          }
          this->m_raceViews[index]->Invalidate();
        }

        if (sender == this->m_raceViews[this->m_race]) {
          this->m_character.head = 1;
          for (int index = 0; index < 24; ++index) {
            if (index == 0) {
              this->m_hairStyleButtons[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
            } else {
              this->m_hairStyleButtons[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
            }
            this->m_hairStyleButtons[index]->m_race = this->m_race;
            this->m_hairStyleButtons[index]->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
          }

          switch (this->m_race) {
          case CREATION_RACE_HUMAN:
            this->m_character.job = 0;
            break;
          case CREATION_RACE_DORAM:
            this->m_character.job = JT_DO_SUMMONER;
            break;
          }
          this->UpdatePreviewResources();
        }
      }
      return 0;

    case ID_RADIOBTN:
      if (argument2 == 0x1EF) {
        for (int index = 0; index < 9; ++index) {
          if (sender == this->m_hairColorButtons[index]) {
            this->m_hairColorButtons[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
            this->m_character.headPalette = static_cast<short>(index);
            if (0 > this->m_character.headPalette) {
              this->m_character.headPalette = 8;
            }
            this->UpdatePreviewResources();
          } else {
            this->m_hairColorButtons[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
          }
        }
      }
      return 0;

    case ID_RIGHT:
      if (argument2 == 0) {
        --this->m_view.action;
        if (this->m_view.action < this->m_view.actionBase) {
          this->m_view.action = this->m_view.actionBase + 7;
        }
        this->Invalidate();
      }
      break;

    case MAKECHAR_BUTTON_GENDER:
      for (int index = 0; index < 2; ++index) {
        if (sender == this->m_genderButtons[index]) {
          if (index == this->m_character.sex) {
            return 0;
          }
          this->m_character.sex = static_cast<unsigned char>(index);
          if (index == 1) {
            this->m_genderButtons[1]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_male_on.bmp", BUTTON_STATE_NORMAL, 0);
          } else if (index == 0) {
            this->m_genderButtons[0]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_female_on.bmp", BUTTON_STATE_NORMAL, 0);
          }
        } else if (index == 1) {
          this->m_genderButtons[index]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_male_off.bmp", BUTTON_STATE_NORMAL, 0);
        } else if (this->m_character.sex == 0) {
          this->m_genderButtons[index]->SetBitmap("유저인터페이스\\make_character_ver2\\bt_female_off.bmp", BUTTON_STATE_NORMAL, 0);
        }
        this->m_genderButtons[index]->Invalidate();
      }

      for (int index = 0; index < 24; ++index) {
        this->m_hairStyleButtons[index]->m_sex = this->m_character.sex;
        this->m_hairStyleButtons[index]->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
      }
      this->UpdatePreviewResources();
      return 0;

    case MAKECHAR_BUTTON_HAIR_STYLE:
      for (int index = 0; index < 24; ++index) {
        if (sender == this->m_hairStyleButtons[index]) {
          if (g_session.IsDoramJob(this->m_character.job) == true) {
            if (index >= 6) {
              return 0;
            }
          } else if (index >= 23) {
            return 0;
          }
          this->m_hairStyleButtons[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
          this->m_character.head = static_cast<short>(index + 1);
          if (this->m_character.head < 0) {
            this->m_character.head = 0;
          }
          this->UpdatePreviewResources();
        } else {
          this->m_hairStyleButtons[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      return 0;

    case ID_LEFT:
      if (argument2 == 0) {
        ++this->m_view.action;
        if (this->m_view.action >= this->m_view.actionBase + 8) {
          this->m_view.action = this->m_view.actionBase;
        }
        this->Invalidate();
      }
      return 0;
    }
    break;
  case UM_DEFPUSH: {
    char name[25] = {};
    strcpy(name, this->m_nameEdit->Text());
    memcpy(this->m_character.name, name, sizeof(this->m_character.name));
    this->SendMsg(nullptr, UM_COMMAND, this->m_message0, 0, 0, 0);
    return 0;
  }
  case UM_SETSTATE:
    this->m_race = argument1;
    [[fallthrough]];
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x007D90E0
// FUNCTION: fn_09596
void UINewSelectCharWnd::UpdateDeleteButtons() {
  const int slot = this->m_slotsPerPage * this->m_page + this->m_pageSlot;
  if (slot >= this->m_totalSlots) {
    return;
  }

  if (this->m_slotStatus[slot] == 1) {
    UIButton* button = this->m_windowC0;
    button->SetDisabled(1);
    button->Invalidate();
    this->m_windowC4->Enable(0);
    this->m_window100->Enable(0);
    return;
  }

  const CharacterInfo* info = reinterpret_cast<const CharacterInfo*>(g_modeMgr.currentMode->SendMsg(MM_QUERYCHARICTORINFO, slot, 0, 0, 0));
  if (!info) {
    return;
  }

  if (info->deleteDate > 0) {
    UIButton* button = this->m_windowC0;
    button->SetDisabled(1);
    button->Invalidate();
    this->m_window100->Enable(1);
    this->m_windowC4->Enable(1);
    Timestamp deleteDate(info->deleteDate);
    if (deleteDate.IsBeforeNow() == 1) {
      this->m_window100->Enable(1);
    } else {
      this->m_window100->Enable(0);
    }
  } else {
    UIButton* button = this->m_windowC0;
    button->SetDisabled(0);
    button->Invalidate();
    this->m_window100->Enable(0);
    this->m_windowC4->Enable(0);
  }
}

