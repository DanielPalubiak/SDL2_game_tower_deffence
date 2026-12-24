#ifndef WAVE_H
#define WAVE_H

#include "enemy.h"

typedef struct {
  int number;
  int total;
  int spawned;
  float spawn_timer;
  float delay_timer;
  bool finished;
} Wave;

typedef struct {
  Enemy_type type;
  int count;
  float interval;
} Wave_config;

void wave_update(Wave *wave, Enemy enemies[], const Path *path, float dt);

#endif