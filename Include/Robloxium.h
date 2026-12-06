#pragma once
#include "Constants.h"
#include "Logging/Logger.h"
#include <stdlib.h>
#include <string.h>

#define RobloxiumOk 1
#define RobloxiumFail 0

#define Malloc(Size)                                                           \
  ({                                                                           \
    void *Memory = malloc(Size);                                               \
    if (Memory == NULL) {                                                      \
      LogError("Failed to allocate %zu bytes of memory", Size);                \
    }                                                                          \
    memset(Memory, 0, Size);                                                   \
    Memory;                                                                    \
  })

#define StrDup(String) strcpy(Malloc(strlen(String) + 1), String)
