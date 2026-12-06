#pragma once
#include <SDL2/SDL.h>

extern bool EngineShiftLock;

int EngineInputUpdate(SDL_Window *Window, float DeltaTime);
int EngieneInputCallback(SDL_Event *Event);
