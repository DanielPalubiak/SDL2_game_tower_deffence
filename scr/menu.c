#include "menu.h"
#include "button.h"
#include "game_state.h"
#include "sprite_manager.h"

#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define FRAME_MS 100

Button buttons[] = {
    {{300, 200, 200, 50}, "PLAY", STATE_GAME},
    // {{300, 200, 200, 50}, "MAP 1", STATE_GAME},
    {{300, 270, 200, 50}, "QUIT", STATE_QUIT},

};
#define BUTTON_COUNT (sizeof buttons / sizeof buttons[0])

Game_state menu_handle_event(const SDL_Event *e, Game_state state) {
  if (e->type == SDL_QUIT)
    return STATE_QUIT;

  for (size_t i = 0; i < BUTTON_COUNT; i++) {
    if (button_clicked(&buttons[i], e))
      return buttons[i].target;
  }
  return state;
}

void menu_draw(SDL_Renderer *renderer, TTF_Font *font, Sprite_sheet *bg) {
  int mx;
  int my;
  SDL_GetMouseState(&mx, &my);

  SDL_RenderClear(renderer);
  sprite_draw(renderer, bg, SDL_GetTicks() / FRAME_MS, NULL);

  for (size_t i = 0; i < BUTTON_COUNT; i++) {
    bool hovered = button_hovered(&buttons[i], mx, my);
    button_draw(renderer, font, &buttons[i], hovered);
  }
  SDL_RenderPresent(renderer);
}

Game_state menu(SDL_Renderer *renderer, TTF_Font *font, Sprite_sheet *bg) {

  Game_state state = STATE_MENU;

  while (state == STATE_MENU) {
    SDL_Event e;
    while (state == STATE_MENU && SDL_PollEvent(&e)) {
      state = menu_handle_event(&e, state);
    }
    menu_draw(renderer, font, bg);
  }

  return state;
}
