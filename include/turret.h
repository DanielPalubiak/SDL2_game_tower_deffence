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
  int cost;
  float range;
  float fire_rate;
  float rotation_speed;
  Tower_effect effect;
} Tower_stats;

typedef struct {
  Tower_type type;
  int level;
  float x;
  float y;
  int tile_x;
  int tile_y;
  float angle;
  float target_angle;
  float cooldown;
  int target_index;
  bool placed;
  bool laser_active;
  float laser_timer;
  float laser_end_x;
  float laser_end_y;
} Turret;

int turret_slots_count(MAP *m);
bool turret_placeable(MAP *m, Turret turrets[], int x, int y, int turret_slots);
void turret_update(Turret turrets[], int turret_slots, Enemy enemies[],
                   float dt, int *gold);
bool turret_spawn(MAP *m, Turret turrets[], int x, int y, int turret_slots,
                  Tower_type type, int *gold);
void turret_draw(SDL_Renderer *renderer, SDL_Texture *tower_textures[],
                 Turret turrets[], int turret_slot);

#endif