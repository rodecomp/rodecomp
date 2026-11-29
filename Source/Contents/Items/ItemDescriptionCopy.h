#pragma once

#include "Contents/Items/ItemDescription.h"

// INLINED
__forceinline ITEM_DESC::ITEM_DESC(InlineCopyTag, const ITEM_DESC& other)
    : identifiedName(other.identifiedName), identifiedResource(other.identifiedResource), identifiedDescription(other.identifiedDescription),
      unidentifiedName(other.unidentifiedName), unidentifiedResource(other.unidentifiedResource),
      unidentifiedDescription(other.unidentifiedDescription), descriptionFlags(other.descriptionFlags), slots(other.slots),
      descriptionValues(other.descriptionValues), viewId(other.viewId) {
}
