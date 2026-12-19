#ifndef MAP_H
#define MAP_H

#include <SDL.h>
#include <stdbool.h>

typedef struct {
  int w;
  int h;
  int *tiles;
} MAP;

typedef enum {
  TITLE_GRASS,
  TITLE_WATER,
  TITLE_PATH,
  TITLE_START,
  TITLE_END
} Title_id;

bool map_load(MAP *m, const char *path);
void map_free(MAP *m);
// int map_tile_at(MAP *m, int x, int y);

#endif