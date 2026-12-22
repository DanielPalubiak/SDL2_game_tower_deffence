#ifndef GAME_H
#define GAME_H

#include "game_state.h"
#include "map.h"
#include "sprite_manager.h"
#include <SDL.h>
#include <stdbool.h>

typedef struct {

  int coins;
  int lifes;
} PLAYER;

Game_state game_handle_event(const SDL_Event *e, Game_state state);
void game_draw(SDL_Renderer *renderer, MAP *map, Sprite_sheet *tileset);

#endif