#include <string.h>

#include "EnumItem.h"

const char *EngineEnumItemToString(const EnumItemType *Items, size_t Count,
                                   int Number) {
  for (size_t Index = 0; Index < Count; Index++) {
    if (Items[Index].Number == Number) {
      return Items[Index].Name;
    }
  }

  return "Unknown";
}

int EngineStringToEnumItem(const EnumItemType *Items, size_t Count,
                           const char *Name) {
  if (!Name) {
    return 0;
  }

  for (size_t Index = 0; Index < Count; Index++) {
    if (strcmp(Items[Index].Name, Name) == 0) {
      return Items[Index].Number;
    }
  }

  return 0;
}
