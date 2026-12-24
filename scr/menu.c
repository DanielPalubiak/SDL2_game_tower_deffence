#include "menu.h"
#include "button.h"
#include "config.h"
#include "game_state.h"
#include "sprite_manager.h"

#include <stdbool.h>

Button buttons[] = {
    {{BTN_X, BTN_Y, BTN_W, BTN_H}, "PLAY", STATE_GAME},
    {{BTN_X, BTN_Y + BTN_H + BTN_GAP, BTN_W, BTN_H}, "QUIT", STATE_QUIT},

};

Game_state menu_handle_event(const SDL_Event *e, Game_state state) {
  if (e->type == SDL_QUIT)
    return STATE_QUIT;

  for (int i = 0; i < 2; i++) {
    if (button_clicked(&buttons[i], e))
      return buttons[i].target;
  }
  return state;
}

void menu_draw(SDL_Renderer *renderer, TTF_Font *font, Sprite_sheet *bg) {
  int wx;
  int wy;
  SDL_GetMouseState(&wx, &wy);

  float fmx;
  float fmy;

  SDL_RenderWindowToLogical(renderer, wx, wy, &fmx, &fmy);
  int mx = (int)fmx;
  int my = (int)fmy;

  sprite_draw(renderer, bg, SDL_GetTicks() / FRAME_MS, NULL);

  for (int i = 0; i < 2; i++) {
    bool hovered = button_hovered(&buttons[i], mx, my);
    button_draw(renderer, font, &buttons[i], hovered);
  }
}
