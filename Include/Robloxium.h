#pragma once
#include <stdlib.h>
#include <string.h>

#include "Logging/Logger.h"

extern int Result;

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
