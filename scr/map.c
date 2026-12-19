#include "map.h"

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

bool map_load(MAP *m, const char *path) {
  m->tiles = NULL;
  m->w = 0;
  m->h = 0;

  FILE *file = fopen(path, "r");
  if (file == NULL) {
    perror(path);
    return false;
  }

  if (fscanf(file, "%d %d", &m->w, &m->h) != 2 || m->w <= 0 || m->h <= 0) {
    fclose(file);
    return false;
  }

  m->tiles = malloc(m->w * m->h * sizeof(*m->tiles));

  if (!m->tiles) {
    fclose(file);
    return false;
  }

  for (int i = 0; i < m->w * m->h; i++) {
    int title_id;
    if (fscanf(file, "%d", &title_id) != 1) {
      printf("EOF\n");
      fclose(file);
      map_free(m);
      return false;
    }
    m->tiles[i] = title_id;
  }
  fclose(file);
  return true;
}

void map_free(MAP *m) {
  free(m->tiles);
  m->tiles = NULL;
  m->w = 0;
  m->h = 0;
}
