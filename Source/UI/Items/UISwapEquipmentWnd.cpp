#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Items/UISwapEquipmentWnd.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Items/ItemType.h"

#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/World/World.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Script/LuaScript.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Login/FuncDrawWNDChar.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Items/UIEquipWnd.h"
#include <windows.h>
#include <timeapi.h>

#include <cstdint>
#include <cstring>
#include <map>
#include <new>
#include <string>

// OFFSET: 0x0082F560
// FUNCTION: fn_10387
UISwapEquipmentWnd::UISwapEquipmentWnd()
    : UIFrameWnd(0), m_swapButton(nullptr), equipmentPage(0), previewTick(timeGetTime()), hoverSlot(-1), hoverSecondarySlot(-1),
      hoverTertiarySlot(-1) {
  this->geometry.state = 0;
}

// OFFSET: 0x0082F600
// FUNCTION: fn_48531
UISwapEquipmentWnd::~UISwapEquipmentWnd() = default;

// OFFSET: 0x0082F720
// FUNCTION: fn_52121
void UISwapEquipmentWnd::GetLayerOrder(int* order) {
  for (int index = 0; index < 8; ++index) {
    order[index] = index;
  }

  std::map<int, int> layers;
  for (int layer = 4; layer <= 6; ++layer) {
    int view = 0;
    int type = 0;
    switch (layer) {
    case 4:
      view = this->midAccessory;
      type = 4;
      break;
    case 5:
      view = this->topAccessory;
      type = 3;
      break;
    case 6:
      view = this->bottomAccessory;
      type = 2;
      break;
    }

    int priority = -1;
    g_session.m_hotkeyScript->Call("GetLayerPriority", "ddd>d", 0, type, view, &priority);
    const std::pair<int, int> entry(priority, layer);
    layers.insert(entry);
  }

  int index = 4;
  for (std::map<int, int>::iterator layer = layers.begin(); layer != layers.end(); ++layer, ++index) {
    order[index] = layer->second;
  }
}

// OFFSET: 0x0082F990
// FUNCTION: fn_10390
void UISwapEquipmentWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    UIWindow::DragAndDrop(x, y, value);
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  ITEM_INFO item(0);
  unsigned char equipped = 0;
  switch (drag->source) {
  case DRAG_ITEM_INVENTORY:
    item = g_session.LookupClientItemByIdentity(drag->id);
    break;
  case DRAG_ITEM_EQUIP:
    equipped = 1;
    item = g_session.GetEquippedItemAt(drag->slot);
    break;
  case DRAG_ITEM_EQUIP_COSTUME:
    equipped = 1;
    item = g_session.GetCostumeItemAt(drag->slot);
    break;
  }

  if (item.itemIndex > 0) {
    switch (item.itemType) {
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL:
      mode->SendMsg(MM_WEAR_SWAP_EQUIP, drag->id, item.location, 0, 0);
      break;
    default:
      if (equipped == 1) {
        mode->SendMsg(MM_SWAP_EQUIPMENT_BY_INDEX, reinterpret_cast<int>(&item), 0, 0, 0);
      } else if (item.location != 0 && item.identified != 0 && item.wearLocation == 0) {
        mode->SendMsg(MM_WEAR_SWAP_EQUIP, drag->id, item.location, 0, 0);
      }
      break;
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// INLINED
static void DrawGradeIcon(UIWindow* window, int x, int y, CBitmapRes* icon) {
  window->DrawBitmap(x, y, icon, true);
}

// OFFSET: 0x0082FBA0
// FUNCTION: fn_48911
void UISwapEquipmentWnd::DrawCharacter() {
  FuncDrawWNDChar(
    this,
    this->geometry.width / 2 + 1,
    this->geometry.height - 53,
    g_session.GetCurrentSex(),
    static_cast<short>(g_session.m_job),
    g_session.m_job,
    static_cast<short>(g_session.m_bodyCostume),
    static_cast<short>(g_session.m_head),
    static_cast<short>(this->bottomAccessory),
    static_cast<short>(this->topAccessory),
    static_cast<short>(this->midAccessory),
    this->robe,
    0,
    0,
    g_session.m_bodyStyle,
    g_session.m_headPalette,
    0,
    0,
    this->previewTick
  ).Draw(false);
}

// OFFSET: 0x0082FD00
// FUNCTION: fn_51436
void UISwapEquipmentWnd::DrawSlotIcon(int x, int y, const char* id, unsigned char identified) {
  char path[128];
  std::memset(path, 0, sizeof(path));
  g_session.IconPath(id, path, identified);
  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
  if (bitmap) {
    this->DrawAuxiliary(1, x, y, bitmap, true, false);
  }
}

// OFFSET: 0x0082FD90
// FUNCTION: fn_10391
void UISwapEquipmentWnd::DrawEquipmentSlots() {
  this->robe = 0;
  this->bottomAccessory = 0;
  this->topAccessory = 0;
  this->midAccessory = 0;

  for (int slot = 0; slot < 10; ++slot) {
    bool fromSwap = true;
    ITEM_INFO item = this->GetSlotItem(slot);
    if (item.itemIndex <= 0) {
      fromSwap = false;
      if (this->equipmentPage == 2) {
        item = g_session.GetCostumeItemAt(slot);
      } else {
        item = g_session.GetEquippedItemAt(slot);
      }
    }

    if (item.itemIndex <= 0 || item.quantity != 1) {
      continue;
    }

    int iconColumns[2] = {6, 250};
    int nameColumns[2] = {34, 173};
    int yCoords[4] = {54, 80, 106, 132};

    if (fromSwap == true) {
      this->SetSlotValue(slot, item.sprite);
      const int row = slot & 3;
      if (slot < 8) {
        const int iconY = row * 26 + 48;
        this->DrawItemIcon(iconColumns[slot / 4], iconY, item, 0);
        this->DrawItemName(nameColumns[slot / 4], yCoords[row], 70, &item, 0, 0, 12);
        if (0 < item.grade) {
          this->DrawBitmap(
            iconColumns[slot / 4], iconY + 12,
            static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", item.grade).c_str()))),
            true
          );
        }
      } else {
        this->DrawItemIcon(iconColumns[row], 22, item, 0);
        this->DrawItemName(nameColumns[slot - 8], 30, 70, &item, 0, 0, 12);
      }
    } else {
      {
        const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
        int locations[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};
        for (int i = 0; i < 3; ++i) {
          const ITEM_INFO occupant = this->GetSlotItem(locations[i]);
          fromSwap = occupant.itemIndex > 0;
        }
      }
      if (fromSwap == true) {
        continue;
      }
      {
        char path[128];
        this->SetSlotValue(slot, item.sprite);
        if (slot < 8) {
          const char* id = item.itemId.c_str();
          const int iconX = iconColumns[slot / 4];
          std::memset(path, 0, sizeof(path));
          g_session.IconPath(id, path, 1);
          CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
          const int row = slot & 3;
          if (bitmap) {
            this->DrawAuxiliary(1, iconX, row * 26 + 48, bitmap, true, false);
          }
          this->DrawItemName(nameColumns[slot / 4], yCoords[row], 70, &item, 0, 0, 12);
          if (0 < item.grade) {
            DrawGradeIcon(
              this, iconX, row * 26 + 60,
              static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", item.grade).c_str())))
            );
          }
        } else {
          const char* id = item.itemId.c_str();
          const int iconX = iconColumns[slot & 3];
          std::memset(path, 0, sizeof(path));
          g_session.IconPath(id, path, 1);
          CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
          if (bitmap) {
            this->DrawAuxiliary(1, iconX, 22, bitmap, true, false);
          }
          this->DrawItemName(nameColumns[slot - 8], 30, 70, &item, 0, 0, 12);
        }
      }
    }
  }
}

// OFFSET: 0x008315E0
// FUNCTION: fn_10400
void UISwapEquipmentWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->ItemAtPoint(x, y);
  if (item.itemIndex > 0) {
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x008316A0
// FUNCTION: fn_10401
int UISwapEquipmentWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_CANCEL:
      g_session.m_swapEquipmentMode = 0;
      if (g_windowMgr.equipWnd) {
        g_windowMgr.equipWnd->SendMsg(nullptr, UM_COMMAND, SWAPEQUIP_BUTTON_SWAP, 0, 0, 0);
      }
      break;
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_SWAPEQUIPMENTWND);
      return 1;
    case SWAPEQUIP_BUTTON_SWAP:
      if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAL)), 0xFF, 0, 0, 0);
        return 1;
      }
      if (g_modeMgr.GetGameMode()->isPlayerDead) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_DEAD)), 0xFF, 0, 0, 0);
        return 1;
      }
      if (g_windowMgr.merchantItemMyShopWnd) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
        return 1;
      }
      if (g_windowMgr.merchantItemPurchaseWnd) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
        return 1;
      }
      if (g_windowMgr.merchantShopMakeWnd) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_MERCHANTSHOP)), 0xFF, 0, 0, 0);
        return 1;
      }
      if (g_modeMgr.GetGameMode()->scene->player->actorWindows[3]) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_CASTING)), 0xFF, 0, 0, 0);
        return 1;
      }
      if (g_windowMgr.sayDialogWnd || g_windowMgr.choose3Wnd) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SWAP_EQUIPITEM_FAIL_USE_NPC)), 0xFF, 0, 0, 0);
        return 1;
      }
      g_modeMgr.GetGameMode()->SendMsg(MM_SWAP_EQUIPMENT, 0, 0, 0, 0);
      return 1;
    }
    break;
  case UM_REFRESH:
    this->Invalidate();
    this->InvalidateChildren();
    return 1;
  }
  return 1;
}

// OFFSET: 0x00831860
// FUNCTION: fn_10402
void UISwapEquipmentWnd::SetSlotValue(int index, int value) {
  switch (index) {
  case SWAPEQUIP_SLOT_HEAD_TOP:
    this->topAccessory = value;
    break;
  case SWAPEQUIP_SLOT_HEAD_MID:
    this->midAccessory = value;
    break;
  case SWAPEQUIP_SLOT_HEAD_LOW:
    this->bottomAccessory = value;
    break;
  case SWAPEQUIP_SLOT_GARMENT:
    this->robe = value;
    break;
  }
}

// OFFSET: 0x008318D0
// FUNCTION: fn_51440
void UISwapEquipmentWnd::SetSpriteNames(std::string* actNames, std::string* sprNames, bool* robeOnTop) {
  const int job = g_session.m_job;
  const int sex = g_session.GetCurrentSex();
  const int robe = this->robe;

  if (g_session.IsDoramJob(g_session.GetDisplayJob()) != true && robe > 0) {
    int layer = 2;
    if (g_session.IsTopLayerRobe(-1)) {
      layer = 7;
    }
    *robeOnTop = g_session.IsRobeDrawOnTop(0, 0, false);
    actNames[layer] = actNames[0] = g_session.GetRobeActName(job, job, sex, robe, 0, g_session.m_bodyCostume);
    sprNames[layer] = sprNames[0] = g_session.GetRobeSprName(job, job, sex, robe, 0, g_session.m_bodyCostume);
  }

  actNames[1] = static_cast<const std::string&>(g_session.GetBodyActionResourceName(job, sex, g_session.m_bodyCostume, 0));
  sprNames[1] = static_cast<const std::string&>(g_session.GetBodySprName(job, sex, g_session.m_bodyCostume, 0));
  actNames[3] = static_cast<const std::string&>(g_session.GetHeadActName(job, sex, &g_session.m_head));
  sprNames[3] = static_cast<const std::string&>(g_session.GetHeadSprName(job, sex, &g_session.m_head));
  actNames[4] = static_cast<const std::string&>(g_session.GetAccessoryActName(job, sex, g_session.m_head, this->midAccessory));
  sprNames[4] = static_cast<const std::string&>(g_session.GetAccessorySprName(job, sex, g_session.m_head, this->midAccessory));
  actNames[5] = static_cast<const std::string&>(g_session.GetAccessoryActName(job, sex, g_session.m_head, this->topAccessory));
  sprNames[5] = static_cast<const std::string&>(g_session.GetAccessorySprName(job, sex, g_session.m_head, this->topAccessory));
  actNames[6] = static_cast<const std::string&>(g_session.GetAccessoryActName(job, sex, g_session.m_head, this->bottomAccessory));
  sprNames[6] = static_cast<const std::string&>(g_session.GetAccessorySprName(job, sex, g_session.m_head, this->bottomAccessory));
}

// INLINED
static int SlotAtOffset(int x, int y, int width, int height) {
  int slot = -1;
  if (y > height || y < 22 || y > 151) {
    return -1;
  }

  if ((x >= 6 && x < 106) || (x >= 170 && x < width - 6)) {
    slot = (y - 22) / 26;
    if (x >= 170) {
      if (slot == 0) {
        slot = 9;
      } else {
        slot += 3;
      }
    } else {
      if (slot == 0) {
        slot = 8;
      } else {
        --slot;
      }
    }
  }

  if (x <= 112) {
    return slot;
  }

  if (x < 170 && y >= 28 && y <= 52) {
    slot = 15;
  }

  return slot;
}

// OFFSET: 0x00830340
// FUNCTION: fn_51439
int UISwapEquipmentWnd::SlotAtPoint(int x, int y) {
  return SlotAtOffset(x, y, this->geometry.width, this->geometry.height);
}

// OFFSET: 0x00830400
// FUNCTION: fn_10392
ITEM_INFO UISwapEquipmentWnd::ItemAtPoint(int x, int y) {
  const int slot = this->SlotAtPoint(x, y);
  return this->GetSlotItem(slot);
}

// OFFSET: 0x008304F0
// FUNCTION: fn_10393
ITEM_INFO UISwapEquipmentWnd::GetSlotItem(int slot) {
  if (slot == -1) {
    return ITEM_INFO(0);
  }

  if (this->equipmentPage == 2) {
    ITEM_INFO item = g_session.GetSwapEquippedItem(slot);
    return item.itemIndex > 0 ? item : ITEM_INFO(0);
  } else {
    ITEM_INFO item = g_session.GetSwapCostumeItem(slot);
    return item.itemIndex > 0 ? item : ITEM_INFO(0);
  }
}

// OFFSET: 0x00830760
// FUNCTION: fn_10394
void UISwapEquipmentWnd::OnCreate(int width, int height) {
  this->m_swapButton = new (std::nothrow) UISwapBitmapButton;
  this->m_swapButton->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_swapButton->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_swapButton->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_swapButton->SetSize(this->m_swapButton->BitmapWidth(), this->m_swapButton->BitmapHeight());
  this->m_swapButton->SetLabel(LookupMessage(MSI_SWAP_EQUIPITEM_CHANGE));
  this->m_swapButton->m_textColor = 0x172842;
  this->m_swapButton->Move(81, 155);
  this->m_swapButton->SetId(SWAPEQUIP_BUTTON_SWAP);
  this->AddChild(this->m_swapButton);

  UIBasicButton* close = new (std::nothrow) UIBasicButton();
  close->Configure(0x32, LookupMessage(MSI_CANCEL));
  close->Move(224, 155);
  close->SetId(ID_CANCEL);
  this->AddChild(close);
}

// OFFSET: 0x00831DD0
// FUNCTION: fn_52276
int UISwapEquipmentWnd::SlotFlagAtPoint(int x, int y) {
  if (x >= 251) {
    return 1;
  }

  switch (y / 26) {
  case -1:
  case 0:
    return 1;
  case 1:
    return 2;
  case 2:
    return 4;
  default:
    return 8;
  }
}

// OFFSET: 0x00831E30
// FUNCTION: fn_50883
bool UISwapBitmapButton::UpdateBitmaps() {
  if (timeGetTime() - g_session.m_swapEquipmentTick < 10000) {
    this->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_disable.bmp", BUTTON_STATE_NORMAL, 0);
    this->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_disable.bmp", BUTTON_STATE_HOVER, 0);
    this->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_disable.bmp", BUTTON_STATE_PRESSED, 0);
    return false;
  }

  this->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_over.bmp", BUTTON_STATE_HOVER, 0);
  this->SetBitmap("유저인터페이스\\swap_equipment\\btn_change2_press.bmp", BUTTON_STATE_PRESSED, 0);
  return true;
}

// OFFSET: 0x00830970
// FUNCTION: fn_10395
void UISwapBitmapButton::Paint() {
  UIBitmapButton::Paint();
  unsigned long elapsed = timeGetTime();
  elapsed -= g_session.m_swapEquipmentTick;
  this->SetBitmap(
    elapsed >= 10000 ? "유저인터페이스\\swap_equipment\\btn_change2_normal.bmp" : "유저인터페이스\\swap_equipment\\btn_change2_disable.bmp",
    BUTTON_STATE_NORMAL, 0
  );
  this->SetBitmap(
    elapsed >= 10000 ? "유저인터페이스\\swap_equipment\\btn_change2_over.bmp" : "유저인터페이스\\swap_equipment\\btn_change2_disable.bmp", BUTTON_STATE_HOVER, 0
  );
  this->SetBitmap(
    elapsed >= 10000 ? "유저인터페이스\\swap_equipment\\btn_change2_press.bmp" : "유저인터페이스\\swap_equipment\\btn_change2_disable.bmp",
    BUTTON_STATE_PRESSED, 0
  );
  this->m_textColor = elapsed < 10000 ? 0x969696 : 0x172842;
  this->DrawCenteredText(this->geometry.width / 2, this->geometry.height / 2 - 5, this->label.c_str(), this->label.size(), 0, 12, this->m_textColor, 0);
}

// OFFSET: 0x00830A30
// FUNCTION: fn_10396
void UISwapEquipmentWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  std::string background;
  int page = this->equipmentPage == 1 ? 1 : this->equipmentPage;
  if (page == 1) {
    background = "유저인터페이스\\swap_equipment\\equipwin_bg2_change.bmp";
  } else if (this->equipmentPage == 2) {
    background = "유저인터페이스\\swap_equipment\\equipwin_special_change.bmp";
  }

  CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(background.c_str())));
  if (bitmap) {
    this->DrawBitmap(0, 0, bitmap, false);
  }

  this->DrawCenteredText(140, 4, LookupMessage(MSI_SWAP_EQUIPITEM), std::strlen(LookupMessage(MSI_SWAP_EQUIPITEM)), 0, 12, 0x14234B, 0);

  this->DrawEquipmentSlots();
  this->DrawCharacter();

  ITEM_INFO dragItem = g_session.LookupClientItemByIdentity(g_session.swapArrowIndex);
  if (dragItem.itemIndex > 0) {
    this->DrawItemIcon(this->geometry.width / 2 - 24, 27, dragItem, 0);
    this->DrawFittedItemName(this->geometry.width / 2 - 24, 51, &dragItem, 0, 0, 12, 0);
  }
}

// OFFSET: 0x00830E20
// FUNCTION: fn_10397
void UISwapEquipmentWnd::OnLBtnDblClk(int x, int y) {
  if (y < 17) {
    this->SendMsg(this, UM_COMMAND, ID_MINI, 0, 0, 0);
  }

  ITEM_INFO item = this->ItemAtPoint(x, y);
  if (item.itemIndex > 0 && item.quantity > 0) {
    const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
    CMode* mode = g_modeMgr.currentMode;
    if (GetAsyncKeyState(VK_CONTROL)) {
      mode->SendMsg(MM_SWAP_EQUIPMENT_BY_INDEX, reinterpret_cast<int>(&item), 0, 0, 0);
    } else if (this->equipmentPage == 2) {
      mode->SendMsg(MM_TAKE_OFF_SWAP_EQUIP, std::get<0>(slots), 1, 0, 0);
    } else {
      mode->SendMsg(MM_TAKE_OFF_SWAP_EQUIP, std::get<0>(slots), 0, 0, 0);
    }
  }
}

// OFFSET: 0x00830F40
// FUNCTION: fn_10398
void UISwapEquipmentWnd::OnLBtnDown(int x, int y) {
  ITEM_INFO item = this->ItemAtPoint(x, y);
  if (item.itemIndex <= 0 || item.quantity <= 0) {
    return;
  }

  const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
  if (this->equipmentPage == 2) {
    g_modeMgr.GetGameMode()->BeginDragItem(DRAG_SWAP_EQUIP_COSTUME, item, item.quantity, std::get<0>(slots));
  } else {
    g_modeMgr.GetGameMode()->BeginDragItem(DRAG_SWAP_EQUIP, item, item.quantity, std::get<0>(slots));
  }

  if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
    if (g_windowMgr.GetHoverWindow() && item.identified != 0) {
      if (g_windowMgr.GetHoverWindow()->geometry.id == ID_NPC_TEXT_EDIT) {
        g_windowMgr.npcTextEditDialogWnd->InsertItemTag(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_WHISPER_EDIT) {
        static_cast<UIChatEditCtrl*>(g_windowMgr.GetHoverWindow())->InsertItemLink(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_CHAT_EDIT) {
        ChatWindow()->m_chatEdit->InsertItemLink(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_RODEX_COMPOSE_EDIT) {
        g_windowMgr.rodexComposeWnd->InsertItemTag(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_CHATROOM_EDIT) {
        static_cast<UIChatEditCtrl*>(g_windowMgr.GetHoverWindow())->InsertItemLink(item);
      }
    }
  }
}

// OFFSET: 0x00831130
// FUNCTION: fn_10399
void UISwapEquipmentWnd::OnMouseHover(int x, int y) {
  {
    ITEM_INFO item = this->ItemAtPoint(x, y);
    if (item.itemIndex > 0) {
      int tooltipX = 6;
      int tooltipY = y - (y - 22) % 26 - 19;
      if (x >= 170) {
        tooltipX = 175;
      } else if (x >= 106) {
        tooltipX = this->geometry.width / 2 - 20;
      }
      this->ToScreen(tooltipX, tooltipY);

      std::string text;
      if (item.quantity <= 1) {
        if (item.optionCount != 0) {
          text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_EA6), item.DisplayName(0).c_str(), item.optionCount));
        } else {
          text = item.DisplayName(0);
        }
      } else if (item.optionCount != 0) {
        text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_EA5), item.DisplayName(0)));
      } else {
        text = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_EA2), item.DisplayName(0).c_str(), item.quantity));
      }

      g_modeMgr.GetGameMode()->ShowTooltip(text.c_str(), tooltipX, tooltipY, g_session.GetItemNameColor(item), 0, 1);
    }
  }

  const int previousD4 = this->hoverSlot;
  const int previousD8 = this->hoverSecondarySlot;
  const int previousDC = this->hoverTertiarySlot;
  this->hoverSlot = -1;
  this->hoverSecondarySlot = -1;
  this->hoverTertiarySlot = -1;

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode->drag.source == DRAG_ITEM_INVENTORY) {
    const int id = mode->drag.id;
    const auto inColumn = [&](int left, int right) {
      return x >= left && x < right;
    };
    if (!inColumn(6, 30) && !inColumn(251, 275)) {
      return;
    }

    ITEM_INFO item = g_session.LookupClientItemByIdentity(id);
    if (item.itemIndex > 0 && item.location != 0) {
      const EquipSlots slots = g_session.GetEquipSlots(item.location);
      this->hoverSlot = std::get<0>(slots);
      if (std::get<1>(slots) != -1) {
        this->hoverSecondarySlot = std::get<1>(slots);
      }
      if (std::get<2>(slots) != -1) {
        this->hoverTertiarySlot = std::get<2>(slots);
      }
    }
  }

  if (previousD4 != this->hoverSlot || previousD8 != this->hoverSecondarySlot || previousDC != this->hoverTertiarySlot) {
    this->Invalidate();
  }
}
