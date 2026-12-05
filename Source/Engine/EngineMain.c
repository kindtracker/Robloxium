#include <SDL2/SDL.h>
#include <stdio.h>

#include "Engine.h"
#include "Instance.h"
#include "LowLevelRenderer.h"
#include "Robloxium.h"

static SDL_Window *Window;
static SDL_Renderer *Renderer;

int EngineRun(const char *ProjectPath) {
  FILE *FilePtr = fopen(ProjectPath, "r");

  fseek(FilePtr, 0, SEEK_END);
  size_t Size = ftell(FilePtr);
  fseek(FilePtr, 0, SEEK_SET);

  char *ProjectText = Malloc(Size + 1);
  fread(ProjectText, Size, 1, FilePtr);
  ProjectText[Size] = '\0';

  fclose(FilePtr);

  InstanceType *Project = EngineProjectParse(ProjectText);
  free(ProjectText);

  LlrCreateWindow(Window, Renderer);
  LlrRunMainLoop(Window, Renderer);
  LlrCloseWindow(Window);

  free(Project);

  return RobloxiumOk;
}
