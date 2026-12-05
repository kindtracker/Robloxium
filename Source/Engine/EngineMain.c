#include <SDL2/SDL.h>
#include <stdio.h>

#include "Engine.h"
#include "File.h"
#include "Instance.h"
#include "LowLevelRenderer.h"
#include "Renderer.h"
#include "Robloxium.h"

static SDL_Window *Window;
static SDL_GLContext GlContext;

int EngineRun(const char *ProjectPath) {
  const char *ProjectText = Fopen(ProjectPath);

  InstanceType *RobloxiumInstance = EngineProjectParse(ProjectText);
  free(ProjectText);

  LlrCreateWindow(&Window, &GlContext);
  EngineRunMainLoop(Window, GlContext, RobloxiumInstance);
  LlrCloseWindow(Window, GlContext);

  free(RobloxiumInstance);

  return RobloxiumOk;
}
