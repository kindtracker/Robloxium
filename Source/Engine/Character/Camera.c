#include "Camera.h"
#include "Input.h"
#include "Robloxium.h"
#include <SDL2/SDL_mouse.h>
#include <math.h>

static Vector2Type MouseOffset = {0};

Vector3Type CameraOrientation = {0};
Vector3Type CameraPosition = {0};

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       float DeltaTime) {
  (void)State;

  if (State & SDL_BUTTON(3) || EngineShiftLock) {
    Vector2Type MouseVelocity =
        (Vector2Type){.X = MousePosition.X - MouseOffset.X,
                      .Y = MousePosition.Y - MouseOffset.Y};

    CameraOrientation.X += MouseVelocity.X / CameraSensitivity * DeltaTime;
    CameraOrientation.Y -= MouseVelocity.Y / CameraSensitivity * DeltaTime;

    CameraOrientation.X =
        fmodf(CameraOrientation.X + CameraYawLimit, CameraYawLimit * 2.0f);

    if (CameraOrientation.X < 0.0f) {
      CameraOrientation.X += CameraYawLimit * 2.0f;
    }

    CameraOrientation.X -= CameraYawLimit;
    CameraOrientation.Y =
        fmaxf(-CameraPitchLimit, fminf(CameraPitchLimit, CameraOrientation.Y));
  }

  MouseOffset = MousePosition;

  return RobloxiumOk;
}
