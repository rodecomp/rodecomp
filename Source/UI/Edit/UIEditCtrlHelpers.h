#ifndef RAGNAROK_SOURCE_UI_EDIT_UIEDITCTRLHELPERS_H
#define RAGNAROK_SOURCE_UI_EDIT_UIEDITCTRLHELPERS_H

#include "UI/Edit/UIEditCtrl.h"

// INLINED
static void SetEditDisabled(UIEditCtrl& edit, unsigned char value) {
  edit.disabled = value;
  edit.Invalidate();
}

#endif
