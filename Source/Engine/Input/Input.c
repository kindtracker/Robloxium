#include "Input.h"
#include "Camera.h"
#include "Robloxium.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_mouse.h>

bool EngineShiftLock = false;

int EngineInputUpdate(SDL_Window *Window, float DeltaTime) {
  (void)Window;

  int MouseX;
  int MouseY;

  uint32_t State = SDL_GetMouseState(&MouseX, &MouseY);
  Vector2Type MousePosition = (Vector2Type){.X = MouseX, .Y = MouseY};

  uint8_t *Keyboard = SDL_GetKeyboardState(NULL);

  EngineCameraUpdate(MousePosition, State, Keyboard, DeltaTime);

  return RobloxiumOk;
}

int EngieneInputCallback(SDL_Event *Event) {
  if (Event->type == SDL_KEYDOWN) {
    switch (Event->key.keysym.scancode) {
    case SDL_SCANCODE_LSHIFT:
    case SDL_SCANCODE_RSHIFT:
      EngineShiftLock = true;
    }
  } else if (Event->type == SDL_KEYUP) {
    switch (Event->key.keysym.scancode) {
    case SDL_SCANCODE_LSHIFT:
    case SDL_SCANCODE_RSHIFT:
      EngineShiftLock = false;
    }
  }

  return RobloxiumOk;
}
