#include "Camera.h"
#include "Input.h"
#include "Robloxium.h"
#include <SDL2/SDL_mouse.h>
#include <math.h>

static Vector2Type MouseOffset = {0};

Vector3Type CameraOrientation = {0};
Vector3Type CameraPosition = {0};

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       uint8_t *Keyboard, float DeltaTime) {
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

  float Yaw = -CameraOrientation.X;
  float Pitch = CameraOrientation.Y;
  float SinYaw = sinf(Yaw);
  float CosYaw = cosf(Yaw);
  float SinPitch = sinf(Pitch);
  float CosPitch = cosf(Pitch);

  (void)CosPitch;

  float Speed = WalkSpeed * DeltaTime;

  if (Keyboard[SDL_SCANCODE_D]) {
    CameraPosition.X += SinYaw * Speed;
    CameraPosition.Z += CosYaw * Speed;
  }

  if (Keyboard[SDL_SCANCODE_A]) {
    CameraPosition.X -= SinYaw * Speed;
    CameraPosition.Z -= CosYaw * Speed;
  }

  if (Keyboard[SDL_SCANCODE_S]) {
    CameraPosition.X -= CosYaw * Speed;
    CameraPosition.Y -= SinPitch * Speed;
    CameraPosition.Z += SinYaw * Speed;
  }

  if (Keyboard[SDL_SCANCODE_W]) {
    CameraPosition.X += CosYaw * Speed;
    CameraPosition.Y += SinPitch * Speed;
    CameraPosition.Z -= SinYaw * Speed;
  }

  if (Keyboard[SDL_SCANCODE_SPACE]) {
    CameraPosition.Y += Speed;
  }

  if (Keyboard[SDL_SCANCODE_LCTRL]) {
    CameraPosition.Y -= Speed;
  }

  MouseOffset = MousePosition;

  return RobloxiumOk;
}
