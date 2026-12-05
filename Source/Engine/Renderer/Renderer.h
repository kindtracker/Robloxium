#pragma once
#include "Instance.h"
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

int EngineRender(SDL_GLContext *GlContext, InstanceType *RootInstance);
int EngineRendererInitialize(SDL_Window *Window, SDL_GLContext *GlContext);
int EngineRunMainLoop(SDL_Window *Window, SDL_GLContext *Renderer,
                      InstanceType *RootInstance);
