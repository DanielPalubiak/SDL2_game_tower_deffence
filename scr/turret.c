#include "turret.h"
#include "config.h"
#include "game.h"
#include "map.h"
#include <math.h>

#include <stdbool.h>

Tower_stats tower_stats[TOWER_TYPE_COUNT] = {
    [TOWER_PHYSICAL] = {.damage = 10,
                        .cost = 50,
                        .range = 100.0f,
                        .fire_rate = 0.9f,
                        .rotation_speed = 100.0f,
                        .effect = EFFECT_NONE},

    [TOWER_SLOW] = {.damage = 18,
                    .cost = 150,
                    .range = 180.0f,
                    .fire_rate = 0.9f,
                    .rotation_speed = 160.0f,
                    .effect = EFFECT_NONE},

    [TOWER_DOT] = {.damage = 25,
                   .cost = 150,
                   .range = 210.0f,
                   .fire_rate = 1.1f,
                   .rotation_speed = 140.0f,
                   .effect = EFFECT_NONE}};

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

      turrets[i] = (Turret){
          .type = type,
          .x = x * TILE_SIZE + TILE_SIZE / 2.0f,
          .y = y * TILE_SIZE + TILE_SIZE / 2.0f,
          .tile_x = x,
          .tile_y = y,
          .angle = 0.0f,
          .target_angle = 0.0f,
          .cooldown = 0.0f,
          .target_index = -1,
          .placed = true,
          .laser_active = false,
          .laser_timer = 0.0f,
          .laser_end_x = 0.0f,
          .laser_end_y = 0.0f,
      };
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

    if (t->laser_active) {
      SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

      SDL_RenderDrawLine(renderer, (int)t->x, (int)t->y, (int)t->laser_end_x,
                         (int)t->laser_end_y);
    }

    SDL_Texture *texture = tower_textures[t->type];

    if (!texture) {
      continue;
    }
    SDL_Rect dst = {(int)(t->x - TILE_SIZE / 2), (int)(t->y - TILE_SIZE / 2),
                    TILE_SIZE, TILE_SIZE};

    SDL_Point center = {TILE_SIZE / 2, TILE_SIZE / 2};

    SDL_RenderCopyEx(renderer, texture, NULL, &dst, t->angle, &center,
                     SDL_FLIP_NONE);
  }
}

void turret_update(Turret turrets[], int turret_slots, Enemy enemies[],
                   float dt, int *gold) {

  for (int j = 0; j < turret_slots; j++) {

    Turret *t = &turrets[j];

    if (!t->placed) {
      continue;
    }

    if (t->laser_active) {
      t->laser_timer -= dt;

      if (t->laser_timer <= 0.0f)
        t->laser_active = false;
    }

    if (t->cooldown > 0.0f) {
      t->cooldown -= dt;

      if (t->cooldown < 0.0f)
        t->cooldown = 0.0f;
    }

    Tower_stats *stats = &tower_stats[t->type];

    int target_index = -1;
    float closest = stats->range * stats->range;

    for (int i = 0; i < MAX_ENEMIES; i++) {

      if (!enemies[i].alive)
        continue;

      float dx = enemies[i].x - t->x;
      float dy = enemies[i].y - t->y;

      float dist_sq = dx * dx + dy * dy;

      if (dist_sq <= closest) {
        closest = dist_sq;
        target_index = i;
      }
    }

    t->target_index = target_index;

    if (target_index == -1)
      continue;

    Enemy *target = &enemies[target_index];

    float dx = target->x - t->x;
    float dy = target->y - t->y;

    t->target_angle = atan2(dy, dx) * (180.0f / M_PI);
    t->target_angle += 90.0f;
    float turret_angle = t->target_angle - t->angle;

    while (turret_angle > 180.0f)
      turret_angle -= 360.0f;

    while (turret_angle < -180.0f)
      turret_angle += 360.0f;

    float step = stats->rotation_speed * dt;

    if (fabsf(turret_angle) <= step) {
      t->angle = t->target_angle;
    } else {
      if (turret_angle > 0) {
        t->angle += step;
      } else {
        t->angle -= step;
      }
    }
    if (fabsf(turret_angle) <= 5.0f && t->cooldown <= 0.0f) {

      t->laser_end_x = target->x;
      t->laser_end_y = target->y;

      t->laser_active = true;
      t->laser_timer = 0.1f;

      int reward = 0;

      enemy_damage_taken(target, stats->damage, &reward);

      *gold += reward;
      t->cooldown = 1.0f / stats->fire_rate;
    }
  }
}