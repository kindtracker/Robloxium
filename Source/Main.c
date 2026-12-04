#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>

SDL_Window *Window;
SDL_Renderer *Renderer;

int main(int Argc, char *Argv[]) {
  Window = SDL_CreateWindow("Robloxium", 0, 0, 800, 600,
                            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  Renderer = SDL_CreateRenderer(
      Window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_SOFTWARE);

  bool Running = true;
  SDL_Event Event;

  while (Running) {
    while (SDL_PollEvent(&Event)) {
      if (Event.type == SDL_QUIT) {
        Running = false;
      }
    }

    SDL_SetRenderDrawColor(Renderer, 0, 0, 0, 255);
    SDL_RenderClear(Renderer);
    SDL_RenderPresent(Renderer);
  }

  SDL_DestroyWindow(Window);
  SDL_Quit();

  printf("Meow\n");

  return 0;
}
