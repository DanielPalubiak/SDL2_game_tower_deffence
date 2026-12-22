#include "game.h"
#include "map.h"
#include "sprite_manager.h"

Game_state game_handle_event(const SDL_Event *e, Game_state state) {
  if (e->type == SDL_KEYDOWN && e->key.keysym.sym == SDLK_ESCAPE)
    return STATE_MENU;
  return state;
}

void game_draw(SDL_Renderer *renderer, MAP *map, Sprite_sheet *tileset) {
  draw_map(map, renderer, tileset);
}