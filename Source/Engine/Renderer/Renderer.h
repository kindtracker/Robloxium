#pragma once
#include "Instance.h"
#include "Shader.h"
#include "Texture.h"
#include "glad/gl.h"
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <cglm/cglm.h>

typedef struct {
  SDL_Window *Window;
  SDL_GLContext GlContext;
  mat4 View;
  mat4 Projection;
  ShaderType *ProgramShader;
  TextureType *StudTexture;
} RenderStateType;

int EngineRendererInitialize(SDL_Window *Window, SDL_GLContext *GlContext);
int EngineRunMainLoop(SDL_Window *Window, SDL_GLContext *Renderer,
                      InstanceType *RootInstance);

int EngineRenderInstance(InstanceType *Instance, RenderStateType *State);
