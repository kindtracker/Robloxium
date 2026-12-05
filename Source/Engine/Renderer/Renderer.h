#pragma once
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

#include "Instance.h"

int EngineRender(SDL_GLContext *GlContext, InstanceType *RootInstance);
int EngineRunMainLoop(SDL_Window *Window, SDL_GLContext *Renderer,
                      InstanceType *RootInstance);
