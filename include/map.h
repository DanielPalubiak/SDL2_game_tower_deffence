#ifndef MAP_H
#define MAP_H

#include "sprite_manager.h"
#include <SDL.h>
#include <stdbool.h>

typedef struct {
  int w;
  int h;
  int *tiles;
} MAP;

typedef enum {
  TILE_GRASS,
  TILE_WATER,
  TILE_PATH,
  TILE_START,
  TILE_END,
  TILE_TURRET
} Title_id;

bool map_load(MAP *m, const char *path);
int map_count_turret_slots(MAP *m);
void draw_map(MAP *m, SDL_Renderer *renderer, Sprite_sheet *tileset);
void map_free(MAP *m);

#endif