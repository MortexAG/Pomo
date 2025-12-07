#include "./timer.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

const char *WINDOW_TITLE = "Morty Pomo";
const int WINDOW_WIDTH = 240;
const int WINDOW_HEIGHT = 110;

int main(int argc, char *argv[]) {
  if (SDL_Init(SDL_INIT_VIDEO) != 0 || TTF_Init() != 0) {
    std::cerr << "SDL or TTF init failed: " << SDL_GetError() << "\n";
    return 1;
  }

  int minutes, seconds;
  if (!parseArgs(argc, argv, minutes, seconds))
    return 0; // help or error

  SDL_Window *window =
      SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
  SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

  if (!window || !renderer) {
    std::cerr << "Failed to initialize SDL window/renderer: " << SDL_GetError()
              << "\n";
    return 1;
  }

  bool running = true;
  bool paused = false;

  SDL_Color white = {255, 255, 255, 255};
  SDL_Color bg = {30, 30, 30, 255};

  TTF_Font *font = openAnyFont("./assets", 128);
  if (!font) {
    std::cerr << "No font found in ./assets\n";
    return 1;
  }

  int total_seconds = minutes * 60 + seconds;
  Uint32 last_time = SDL_GetTicks();

  SDL_Event e;
  SDL_Rect timerRect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
  SDL_Surface *timerSurface = nullptr;
  SDL_Texture *timerTexture = nullptr;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT)
        running = false;
      if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym == SDLK_ESCAPE)
          running = false;
        if (e.key.keysym.sym == SDLK_p)
          paused = !paused;
      }
    }

    Uint32 now = SDL_GetTicks();
    if (!paused && now - last_time >= 1000) {
      total_seconds--;
      last_time = now;
    }

    if (total_seconds < 0)
      total_seconds = 0;
    int display_minutes = total_seconds / 60;
    int display_seconds = total_seconds % 60;

    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d", display_minutes, display_seconds);

    SDL_FreeSurface(timerSurface);
    SDL_DestroyTexture(timerTexture);

    timerSurface = TTF_RenderText_Solid(font, buf, white);
    timerTexture = SDL_CreateTextureFromSurface(renderer, timerSurface);

    SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, bg.a);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, timerTexture, nullptr, &timerRect);
    SDL_RenderPresent(renderer);
  }

  SDL_FreeSurface(timerSurface);
  SDL_DestroyTexture(timerTexture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  return 0;
}
