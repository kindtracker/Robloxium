#pragma once
#include "Instance.h"
#include <SDL2/SDL_mouse.h>

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       float DeltaTime);
