#include "menu.h"
#include "button.h"
#include "game_state.h"
#include "sprite_manager.h"

#include <math.h>
#include <stdbool.h>

#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 768
#define FRAME_MS 100

#define BTN_W 250
#define BTN_H 50
#define BTN_GAP 20
#define BTN_X ((WINDOW_WIDTH - BTN_W) / 2)
#define BTN_Y0 ((WINDOW_HEIGHT - (2 * BTN_H + BTN_GAP)) / 2)

Button buttons[] = {
    {{BTN_X, BTN_Y0, BTN_W, BTN_H}, "PLAY", STATE_GAME},
    {{BTN_X, BTN_Y0 + BTN_H + BTN_GAP, BTN_W, BTN_H}, "QUIT", STATE_QUIT},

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
  int wx;
  int wy;
  SDL_GetMouseState(&wx, &wy);

  float fmx;
  float fmy;
  SDL_RenderWindowToLogical(renderer, wx, wy, &fmx, &fmy);
  int mx = (int)fmx;
  int my = (int)fmy;

  sprite_draw(renderer, bg, SDL_GetTicks() / FRAME_MS, NULL);

  for (size_t i = 0; i < BUTTON_COUNT; i++) {
    bool hovered = button_hovered(&buttons[i], mx, my);
    button_draw(renderer, font, &buttons[i], hovered);
  }
}
