#include "Camera.h"
#include "Robloxium.h"

static Vector2Type OldMousePositon = {0};

Vector3Type CameraOrientation = {0};

int EngineCameraUpdate(Vector2Type MousePosition, uint32_t State,
                       float DeltaTime) {
  Vector2Type MouseVelocity =
      (Vector2Type){.X = MousePosition.X - OldMousePositon.X,
                    .Y = MousePosition.Y - OldMousePositon.Y};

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

  printf("%f %f\n", CameraOrientation.X, CameraOrientation.Y);

  OldMousePositon = MousePosition;
  return RobloxiumOk;
}
