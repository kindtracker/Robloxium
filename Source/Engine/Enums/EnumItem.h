#pragma once
#include <stddef.h>

typedef struct {
  int Number;
  const char *Name;
} EnumItemType;

const char *EngineEnumItemToString(const EnumItemType *Items,
                                   const char *EnumName, size_t Count,
                                   int Number);
int EngineStringToEnumItem(const EnumItemType *Items, const char *EnumName,
                           size_t Count, const char *Name);
