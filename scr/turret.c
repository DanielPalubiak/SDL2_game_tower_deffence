#include "turret.h"
#include "config.h"
#include "game.h"
#include "map.h"

#include <stdbool.h>

Tower_stats tower_stats[TOWER_TYPE_COUNT] = {
    [TOWER_PHYSICAL] = {.damage = 10,
                        .cost = 50,
                        .range = 180.0f,
                        .fire_rate = 1.0f,
                        .rotation_speed = 180.0f,
                        .effect = EFFECT_NONE},

    [TOWER_SLOW] = {.damage = 5,
                    .cost = 75,
                    .range = 150.0f,
                    .fire_rate = 1.5f,
                    .rotation_speed = 120.0f,
                    .effect = EFFECT_SLOW},

    [TOWER_DOT] = {.damage = 4,
                   .cost = 90,
                   .range = 200.0f,
                   .fire_rate = 1.2f,
                   .rotation_speed = 160.0f,
                   .effect = EFFECT_DOT}};

bool turret_placeable(MAP *m, Turret turrets[], int x, int y,
                      int turret_slots) {

  if (!m || !m->tiles || !turrets)
    return false;

  if (x < 0 || x >= m->w || y < 0 || y >= m->h)
    return false;

  if (m->tiles[y * m->w + x] != TILE_TURRET) {
    return false;
  }

  for (int i = 0; i < turret_slots; i++) {

    if (turrets[i].tile_x && turrets[i].x == x && turrets[i].tile_y == y) {
      return false;
    }
  }
  return true;
}

bool turret_spawn(MAP *m, Turret turrets[], int x, int y, int turret_slots,
                  Tower_type type, int *gold) {

  if (!turret_placeable(m, turrets, x, y, turret_slots) ||
      *gold < tower_stats[type].cost) {
    return false;
  }
  for (int i = 0; i < turret_slots; i++) {

    if (!turrets[i].placed) {

      turrets[i] = (Turret){.type = type,
                            .x = x * TILE_SIZE + TILE_SIZE / 2.0f,
                            .y = y * TILE_SIZE + TILE_SIZE / 2.0f,
                            .tile_x = x,
                            .tile_y = y,
                            .angle = 0.0f,
                            .target_angle = 0.0f,
                            .cooldown = 0.0f,
                            .target_index = -1,
                            .placed = true};

      *gold = *gold - tower_stats[type].cost;
      return true;
    }
  }
  return false;
}
void turret_draw(SDL_Renderer *renderer, SDL_Texture *tower_textures[],
                 Turret turrets[], int turret_slots) {
  for (int i = 0; i < turret_slots; i++) {
    Turret *t = &turrets[i];

    if (!t->placed)
      continue;

    SDL_Texture *texture = tower_textures[t->type];

    if (!texture)
      continue;

    SDL_Rect dst = {(int)(t->x - TILE_SIZE / 2), (int)(t->y - TILE_SIZE / 2),
                    TILE_SIZE, TILE_SIZE};

    SDL_Point center = {TILE_SIZE / 2, TILE_SIZE / 2};

    SDL_RenderCopyEx(renderer, texture, NULL, &dst, t->angle, &center,
                     SDL_FLIP_NONE);
  }
}