
#include "menu.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef enum {
  STATE_MENU,
  STATE_GAME,
  STATE_QUIT

} Game_state;

bool point_in_rect(int x, int y, SDL_Rect r) {
  return x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h;
}

void menu() {

  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *menu =
      SDL_CreateWindow("Menu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

  SDL_Renderer *renderer = SDL_CreateRenderer(
      menu, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  SDL_Rect play_btn = {300, 200, 200, 60};
  SDL_Rect quit_btn = {300, 300, 200, 60};
  Game_state state = STATE_MENU;

  while (state != STATE_QUIT) {
    SDL_Event e;

    while (SDL_PollEvent(&e)) {

      if (e.type == SDL_QUIT) {
        state = STATE_QUIT;
      }
      if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        int mx = e.button.x;
        int my = e.button.y;
        if (state == STATE_MENU) {
          if (point_in_rect(mx, my, play_btn)) {
            state = STATE_GAME;
          }
          if (point_in_rect(mx, my, quit_btn)) {
            state = STATE_QUIT;
          }
        }
      }
    }

    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 180, 0, 255);
    SDL_RenderFillRect(renderer, &play_btn);

    SDL_SetRenderDrawColor(renderer, 180, 0, 0, 255);
    SDL_RenderFillRect(renderer, &quit_btn);

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(menu);
  SDL_Quit();
}
