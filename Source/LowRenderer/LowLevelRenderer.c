#include "glad/gl.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>

#include "Instance.h"
#include "Renderer.h"
#include "Robloxium.h"

int LlrCreateWindow(SDL_Window **Window, SDL_GLContext *GlContext) {
  LogTrace("Initializing video");

  SDL_Init(SDL_INIT_VIDEO);

  LogTrace("Creating window");

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

  *Window = SDL_CreateWindow("Robloxium", 0, 0, 800, 600,
                             SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  if (!*Window) {
    LogError("Failed to create SDL2 window: %s", SDL_GetError());
  }

  LogTrace("Creating context");

  *GlContext = SDL_GL_CreateContext(*Window);

  if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
    LogError("Failed to initialize Glad\n");
  }

  return RobloxiumOk;
}

int LlrCloseWindow(SDL_Window *Window, SDL_GLContext *GlContext) {
  LogTrace("Closing window");

  SDL_GL_DeleteContext(GlContext);
  SDL_DestroyWindow(Window);
  SDL_Quit();

  return RobloxiumOk;
}
