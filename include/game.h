#ifndef GAME_H
#define GAME_H

#include "enemy.h"
#include "game_state.h"
#include "map.h"
#include "sprite_manager.h"
#include "turret.h"
#include "wave.h"
#include <SDL.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>

typedef struct {
  bool open;
  int tile_x;
  int tile_y;
} Build_menu;

typedef struct {
  MAP map;
  Path path;
  Enemy enemies[MAX_ENEMIES];
  Turret turrets[MAX_TURRETS];
  Build_menu build_menu;
  int turret_slots;
  int gold;
  int lives;
  Wave wave;
} Game;

typedef struct {
  SDL_Texture *coin;
  SDL_Texture *heart;
} Hud_icons;

void draw_text(SDL_Renderer *renderer, TTF_Font *font, int x, int y,
               SDL_Color color, const char *text);
Game_state game_handle_event(const SDL_Event *e, Game_state state, Game *g);
void game_draw(SDL_Renderer *renderer, TTF_Font *hud_font, Game *g,
               Sprite_sheet *tileset, Hud_icons *icons,
               Sprite_sheet enemy_sheets[ENEMY_TYPE_COUNT],
               SDL_Texture *tower_textures[], SDL_Texture *tower_icons[]);
void hud_draw(SDL_Renderer *renderer, TTF_Font *font, Hud_icons *icons,
              Game *g);
void build_menu_draw(SDL_Renderer *renderer, Game *g,
                     SDL_Texture *tower_icons[TOWER_TYPE_COUNT]);
Game_state game_update(Game *g, float dt);

#endif