#ifndef TURRET_H
#define TURRET_H

#include "enemy.h"
#include "game_state.h"
#include "map.h"
#include "sprite_manager.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>

typedef enum {
  TOWER_PHYSICAL,
  TOWER_SLOW,
  TOWER_DOT,
  TOWER_TYPE_COUNT
} Tower_type;

typedef enum { EFFECT_NONE, EFFECT_SLOW, EFFECT_DOT } Tower_effect;

typedef struct {
  int damage;
  float range;
  float fire_rate;
  float rotation_speed;
  Tower_effect effect;
} Tower_stats;

typedef struct {
  Tower_type type;
  float x;
  float y;
  int tile_x;
  int tile_y;
  float angle;
  float target_angle;
  float cooldown;
  int target_index;
  bool placed;
} Turret;

bool turret_placeable(MAP *m, Turret turrets[], int x, int y, int turret_slots);
bool turret_spawn(MAP *m, Turret turrets[], int x, int y, int turret_slots,
                  Tower_type type);
void turret_draw(SDL_Renderer *renderer, SDL_Texture *texture, Turret turrets[],
                 int turret_slots);

#endif