#include "glad/gl.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>

#include "Engine.h"
#include "Renderer.h"
#include "Robloxium.h"

static int EngineRenderInstance(SDL_GLContext *GlContext,
                                InstanceType *Instance) {
  InstanceType *ChildInstance = Instance->Children;

  while (ChildInstance) {
    EngineRenderInstance(GlContext, ChildInstance);
    ChildInstance = ChildInstance->Next;
  }

  // printf("%s\n", Instance->ClassName);

  return RobloxiumOk;
}

int EngineRender(SDL_GLContext *GlContext, InstanceType *RobloxiumRoot) {
  EngineRenderInstance(GlContext, RobloxiumRoot);

  return RobloxiumOk;
}

int EngineRunMainLoop(SDL_Window *Window, SDL_GLContext *GlContext,
                      InstanceType *RootInstance) {
  LogTrace("Entering main loop");

  bool Running = true;

  SDL_Event Event;
  int Width = 0;
  int Height = 0;

  while (Running) {
    while (SDL_PollEvent(&Event)) {
      if (Event.type == SDL_QUIT) {
        Running = false;
      }
    }

    SDL_GetWindowSize(Window, &Width, &Height);
    glViewport(0, 0, Width, Height);

    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    EngineRender(GlContext, RootInstance);

    SDL_GL_SwapWindow(Window);
  }

  return RobloxiumOk;
}
