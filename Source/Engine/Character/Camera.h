#pragma once
#include "Instance.h"
#include <stdint.h>

extern Vector3Type CameraOrientation;
extern Vector3Type CameraPosition;

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       uint8_t *Keyboard, float DeltaTime);
