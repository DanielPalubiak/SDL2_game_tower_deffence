#ifndef MENU_H
#define MENU_H
#include "game_state.h"
#include "sprite_manager.h"
#include <SDL.h>
#include <SDL_ttf.h>

void menu_draw(SDL_Renderer *renderer, TTF_Font *font, Sprite_sheet *bg);
Game_state menu_handle_event(const SDL_Event *e, Game_state state);

#endif