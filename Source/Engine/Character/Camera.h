#pragma once
#include "Instance.h"

extern Vector3Type CameraOrientation;
extern Vector3Type CameraPosition;

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       float DeltaTime);
