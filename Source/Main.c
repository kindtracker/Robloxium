#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>

#include "Engine.h"
#include "Robloxium.h"

int main(int Argc, char *Argv[]) {
  LogInfo("Booting Robloxium");

  char *ProjectPath = NULL;

  for (int Idx = 1; Idx < Argc; Idx++) {
    char *Argument = Argv[Idx];

    if (strcmp(Argument, "-Project") == 0 ||
        strcmp(Argument, "-ProjectPath") == 0) {
      Idx++;
      Argument = Argv[Idx];

      ProjectPath = Argument;
    }
  }

  if (ProjectPath == NULL) {
    LogFatal("No project file");
  }

  LogInfo("Found project path: %s", ProjectPath);

  if (EngineRun(ProjectPath) == RobloxiumFail) {
    return 1;
  } else {
    return 0;
  }

  return 0;
}
