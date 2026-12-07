#include <string.h>

#include "EnumItem.h"
#include "Logger.h"

const char *EngineEnumItemToString(const EnumItemType *Items,
                                   const char *EnumName, size_t Count,
                                   int Number) {
  for (size_t Index = 0; Index < Count; Index++) {
    if (Items[Index].Number == Number) {
      return Items[Index].Name;
    }
  }

  LogWarn("Invalid Enum.%s Id: %d", EnumName, Number);

  return Items[Count].Name;
}

int EngineStringToEnumItem(const EnumItemType *Items, const char *EnumName,
                           size_t Count, const char *Name) {
  if (!Name) {
    return 0;
  }

  for (size_t Index = 0; Index < Count; Index++) {
    if (strcmp(Items[Index].Name, Name) == 0) {
      return Items[Index].Number;
    }
  }

  LogWarn("Invalid Enum.%s: '%s'", EnumName, Name);

  return Items[Count].Number;
}
