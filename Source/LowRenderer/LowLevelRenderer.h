#pragma once
#include <SDL2/SDL.h>

#include "Instance.h"

int LlrCreateWindow(SDL_Window **Window, SDL_GLContext *GlContext);
int LlrCloseWindow(SDL_Window *Window, SDL_GLContext *GlContext);
