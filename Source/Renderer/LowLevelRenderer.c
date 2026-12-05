#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>

#include "Robloxium.h"

int LlrCreateWindow(SDL_Window **Window, SDL_Renderer **Renderer) {
  LogTrace("Creating window");

  *Window = SDL_CreateWindow("Robloxium", 0, 0, 800, 600,
                             SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  LogTrace("Creating renderer");

  *Renderer = SDL_CreateRenderer(
      *Window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_SOFTWARE);

  return RobloxiumOk;
}

int LlrRunMainLoop(SDL_Window **Window, SDL_Renderer **Renderer) {
  (void)Window;

  LogTrace("Entering main loop");

  bool Running = true;
  SDL_Event Event;

  while (Running) {
    while (SDL_PollEvent(&Event)) {
      if (Event.type == SDL_QUIT) {
        Running = false;
      }
    }

    SDL_SetRenderDrawColor(*Renderer, 135, 206, 235, 255);
    SDL_RenderClear(*Renderer);
    SDL_RenderPresent(*Renderer);
  }

  return RobloxiumOk;
}

int LlrCloseWindow(SDL_Window **Window) {
  LogTrace("Closing window");

  SDL_DestroyWindow(*Window);
  SDL_Quit();

  return RobloxiumOk;
}
