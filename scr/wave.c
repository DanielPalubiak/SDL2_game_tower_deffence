#include "wave.h"
#include "enemy.h"

#include <SDL_events.h>
#include <SDL_render.h>

static const Wave_config waves[] = {
    {ENEMY_SLIME, 4, 1.0f}, {ENEMY_SLIME, 6, 0.9f},  {ENEMY_BAT, 5, 1.0f},
    {ENEMY_SLIME, 8, 0.8f}, {ENEMY_BAT, 8, 0.8f},    {ENEMY_NINJA, 4, 1.0f},
    {ENEMY_BAT, 10, 0.7f},  {ENEMY_NINJA, 6, 0.85f}, {ENEMY_LICH, 3, 1.2f},
    {ENEMY_LICH, 4, 1.0f}};

bool enemies_alive(Enemy enemies[]) {

  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].alive)
      return true;
  }

  return false;
}

void wave_update(Wave *wave, Enemy enemies[], const Path *path, float dt) {

  if (!wave || !enemies || !path || dt < 0.0f)
    return;

  if (wave->finished)
    return;

  if (wave->number > WAVE_COUNT) {
    wave->finished = true;
    return;
  }

  const Wave_config *current = &waves[wave->number - 1];

  if (wave->spawned < current->count) {

    wave->spawn_timer -= dt;

    if (wave->spawn_timer <= 0.0f) {

      if (enemy_spawn(enemies, path, current->type)) {
        wave->spawned++;
        wave->spawn_timer = current->interval;
      }
    }

    return;
  }

  if (enemies_alive(enemies)) {
    wave->delay_timer = 0.0f;
    return;
  }

  wave->delay_timer += dt;

  if (wave->delay_timer >= 3.0f) {

    wave->delay_timer = 0.0f;

    if (wave->number == wave->total) {
      wave->finished = true;
    } else {
      wave->number++;
      wave->spawned = 0;
      wave->spawn_timer = 0.0f;
    }
  }
}