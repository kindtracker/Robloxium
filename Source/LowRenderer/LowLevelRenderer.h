#pragma once
#include "Instance.h"
#include <SDL2/SDL.h>

int LlrCreateWindow(SDL_Window **Window, SDL_GLContext *GlContext);
int LlrCloseWindow(SDL_Window *Window, SDL_GLContext *GlContext);
