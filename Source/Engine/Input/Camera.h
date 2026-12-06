#pragma once
#include "Instance.h"
#include <SDL2/SDL_mouse.h>

extern Vector3Type CameraOrientation;

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       float DeltaTime);
