#include "enemy.h"
#include "config.h"
#include <stdbool.h>

#include <math.h>

const int level1_waypoints[][2] = {
    {0, 2}, {4, 2}, {4, 9}, {9, 9}, {9, 3}, {13, 3}, {13, 9}, {15, 9},
};

bool enemy_type_valid(Enemy_type type) {
  return type >= 0 && type < ENEMY_TYPE_COUNT;
}

const Enemy_stats stats[ENEMY_TYPE_COUNT] = {[ENEMY_SLIME] =
                                                 {
                                                     .max_hp = 25,
                                                     .speed = 45.0f,
                                                     .end_damage = 1,
                                                     .reward = 5,
                                                 },

                                             [ENEMY_BAT] =
                                                 {
                                                     .max_hp = 16,
                                                     .speed = 105.0f,
                                                     .end_damage = 1,
                                                     .reward = 7,
                                                 },

                                             [ENEMY_NINJA] =
                                                 {
                                                     .max_hp = 32,
                                                     .speed = 130.0f,
                                                     .end_damage = 4,
                                                     .reward = 10,
                                                 },

                                             [ENEMY_LICH] =
                                                 {
                                                     .max_hp = 75,
                                                     .speed = 110.0f,
                                                     .end_damage = 5,
                                                     .reward = 20,
                                                 }

};

const Enemy_stats *enemy_get_stats(Enemy_type type) { return &stats[type]; }

bool path_build(Path *path) {

  int count = sizeof(level1_waypoints) / sizeof(level1_waypoints[0]);
  path->count = 0;

  if (count < 2 || count > MAX_WAYPOINTS)
    return false;

  for (int i = 0; i < count; i++) {
    path->points[path->count++] = (SDL_FPoint){
        .x = level1_waypoints[i][0] * TILE_SIZE + TILE_SIZE / 2.0f,
        .y = level1_waypoints[i][1] * TILE_SIZE + TILE_SIZE / 2.0f};
  }
  return true;
}

bool enemy_spawn(Enemy enemies[], const Path *path, Enemy_type type) {
  if (enemies == NULL || path == NULL)
    return false;

  if (path->count < 2 || path->count > MAX_WAYPOINTS)
    return false;

  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (!enemies[i].alive) {

      enemies[i] = (Enemy){.type = type,
                           .x = path->points[0].x,
                           .y = path->points[0].y,
                           .hp = stats[type].max_hp,
                           .wp_index = 1,
                           .anim_frame = 0,
                           .anim_timer = 0.0f,
                           .alive = true};
      return true;
    }
  }
  return false;
}

int enemy_update(Enemy enemies[], const Path *path, float timedelta) {

  if (enemies == NULL || path == NULL)
    return 0;

  if (path->count < 2 || path->count > MAX_WAYPOINTS)
    return 0;

  if (timedelta <= 0.0f)
    return 0;

  int lives_lost = 0;

  for (int i = 0; i < MAX_ENEMIES; i++) {

    Enemy *e = &enemies[i];

    if (!e->alive)
      continue;

    if (!enemy_type_valid(e->type) || e->wp_index < 1 ||
        e->wp_index >= path->count) {

      e->alive = false;
      continue;
    }

    int frame_count;

    if (e->type == ENEMY_NINJA || e->type == ENEMY_SLIME) {
      frame_count = 6;
    } else {
      frame_count = 8;
    }

    e->anim_timer += timedelta;

    while (e->anim_timer >= ANIM_FRAME_TIME) {
      e->anim_timer -= ANIM_FRAME_TIME;
      e->anim_frame++;

      e->anim_frame %= frame_count;
    }

    float remaining = stats[e->type].speed * timedelta;

    while (e->wp_index < path->count && remaining > 0.0f) {

      SDL_FPoint target = path->points[e->wp_index];

      float dx = target.x - e->x;
      float dy = target.y - e->y;

      float dist_sq = dx * dx + dy * dy;

      if (dist_sq == 0.0f) {
        e->x = target.x;
        e->y = target.y;
        e->wp_index++;
        continue;
      }

      float dist = sqrtf(dist_sq);

      if (dist <= remaining) {

        e->x = target.x;
        e->y = target.y;

        remaining -= dist;
        e->wp_index++;

      } else {

        e->x += (dx / dist) * remaining;
        e->y += (dy / dist) * remaining;

        remaining = 0.0f;
      }
    }

    if (e->wp_index >= path->count) {

      lives_lost += stats[e->type].end_damage;

      e->alive = false;
    }
  }

  return lives_lost;
}
bool enemy_damage_taken(Enemy *enemy, int damage, int *reward) {

  if (reward != NULL)
    *reward = 0;

  if (enemy == NULL || !enemy->alive)
    return false;

  if (damage <= 0 || !enemy_type_valid(enemy->type))
    return false;

  if (damage >= enemy->hp) {

    enemy->hp = 0;
    enemy->alive = false;

    if (reward != NULL)
      *reward = stats[enemy->type].reward;

    return true;
  }

  enemy->hp -= damage;

  return false;
}

void enemy_draw(SDL_Renderer *renderer, Enemy enemies[],
                Sprite_sheet enemy_sheets[ENEMY_TYPE_COUNT]) {

  for (int i = 0; i < MAX_ENEMIES; i++) {

    Enemy *e = &enemies[i];

    if (!e->alive)
      continue;

    Sprite_sheet *sheet = &enemy_sheets[e->type];

    const Enemy_stats *s = enemy_get_stats(e->type);

    if (s == NULL || s->max_hp <= 0)
      continue;

    SDL_Rect dst = {(int)(e->x - TILE_SIZE / 2), (int)(e->y - TILE_SIZE / 2),
                    TILE_SIZE, TILE_SIZE};

    sprite_draw(renderer, sheet, e->anim_frame, &dst);

    SDL_Rect hp_bg = {dst.x, dst.y - 8, TILE_SIZE, 5};

    SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
    SDL_RenderFillRect(renderer, &hp_bg);

    float ratio = (float)e->hp / s->max_hp;

    if (ratio > 1.0f)
      ratio = 1.0f;
    if (ratio < 0.0f)
      ratio = 0.0f;

    SDL_Rect hp_fg = {dst.x, dst.y - 8, (int)(TILE_SIZE * ratio), 5};

    SDL_SetRenderDrawColor(renderer, 70, 220, 90, 255);

    if (hp_fg.w > 0)
      SDL_RenderFillRect(renderer, &hp_fg);
  }
}