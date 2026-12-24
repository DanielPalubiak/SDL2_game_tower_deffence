#ifndef ENEMY_H
#define ENEMY_H

#include "config.h"
#include "sprite_manager.h"

#include <SDL.h>
#include <stdbool.h>

typedef enum {
  ENEMY_SLIME,
  ENEMY_BAT,
  ENEMY_LICH,
  ENEMY_NINJA,
  ENEMY_TYPE_COUNT
} Enemy_type;

typedef struct {
  int max_hp;
  float speed;
  int end_damage;
  int reward;
  SDL_Color color;
} Enemy_stats;

typedef struct {
  Enemy_type type;
  float x;
  float y;
  int hp;
  int wp_index;
  bool alive;
  int anim_frame;
  float anim_timer;
} Enemy;

typedef struct {
  SDL_FPoint points[MAX_WAYPOINTS];
  int count;
} Path;

bool path_build(Path *path);
const Enemy_stats *enemy_get_stats(Enemy_type type);
bool enemy_spawn(Enemy enemies[], const Path *path, Enemy_type type);
int enemy_update(Enemy enemies[], const Path *path, float timedelta);
bool enemy_damage_taken(Enemy *enemy, int damage, int *reward);
void enemy_draw(SDL_Renderer *renderer, Enemy enemies[],
                Sprite_sheet enemy_sheets[ENEMY_TYPE_COUNT]);

#endif