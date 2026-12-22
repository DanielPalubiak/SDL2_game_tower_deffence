#ifndef MENU_H
#define MENU_H
#include "game_state.h"
#include "sprite_manager.h"
#include <SDL.h>
#include <SDL_ttf.h>

Game_state menu(SDL_Renderer *renderer, TTF_Font *font, Sprite_sheet *bg);

#endif