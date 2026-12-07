#pragma once
#include "EnumItem.h"

enum {
  PartTypeSphere = 0,
  PartTypeBall = 0,
  PartTypeBlock = 1,
  PartTypeCylinder = 2,
  PartTypeWedge = 3,
  PartTypeCornerWedge = 4,
  PartTypeEof = 5
};

extern const EnumItemType PartTypeEnum[];
#define PartTypeEnumCount PartTypeEof
