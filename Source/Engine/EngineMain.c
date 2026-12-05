#include <SDL2/SDL.h>
#include <stdio.h>

#include "Engine.h"
#include "Instance.h"
#include "LowLevelRenderer.h"
#include "Renderer.h"
#include "Robloxium.h"

static SDL_Window *Window;
static SDL_GLContext GlContext;

int EngineRun(const char *ProjectPath) {
  FILE *FilePtr = fopen(ProjectPath, "r");

  fseek(FilePtr, 0, SEEK_END);
  size_t Size = ftell(FilePtr);
  fseek(FilePtr, 0, SEEK_SET);

  char *ProjectText = Malloc(Size + 1);
  fread(ProjectText, Size, 1, FilePtr);
  ProjectText[Size] = '\0';

  fclose(FilePtr);

  InstanceType *RobloxiumInstance = EngineProjectParse(ProjectText);
  free(ProjectText);

  LlrCreateWindow(&Window, &GlContext);
  EngineRunMainLoop(Window, GlContext, RobloxiumInstance);
  LlrCloseWindow(Window, GlContext);

  free(RobloxiumInstance);

  return RobloxiumOk;
}
