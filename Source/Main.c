#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>

#include "Renderer/LowLevelRenderer.h"

SDL_Window *Window;
SDL_Renderer *Renderer;

int main(int Argc, char *Argv[]) {
  (void)Argc;
  (void)Argv;

  LlrCreateWindow(&Window, &Renderer);
  LlrRunMainLoop(&Window, &Renderer);
  LlrCloseWindow(&Window);

  return 0;
}
