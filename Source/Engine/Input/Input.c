#include "Input.h"
#include "Camera.h"
#include "Robloxium.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_mouse.h>

int EngineInputUpdate(SDL_Window *Window, float DeltaTime) {
  (void)Window;

  int MouseX;
  int MouseY;

  uint32_t State = SDL_GetMouseState(&MouseX, &MouseY);
  Vector2Type MousePosition = (Vector2Type){.X = MouseX, .Y = MouseY};

  EngineCameraUpdate(MousePosition, State, DeltaTime);

  return RobloxiumOk;
}
