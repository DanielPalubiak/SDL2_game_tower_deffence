#include "map.h"
#include "sprite_manager.h"

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_render.h>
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
    int tile_id;
    if (fscanf(file, "%d", &tile_id) != 1) {
      printf("EOF\n");
      fclose(file);
      map_free(m);
      return false;
    }
    m->tiles[i] = tile_id;
  }
  fclose(file);
  return true;
}

void draw_map(MAP *m, SDL_Renderer *renderer) {} /*  {
    SDL_Texture *map_tex =
        IMG_LoadTexture(renderer, "assets/textures/TileSet.png");

    for (int i = 0; i < m->w * m->h; i++) {

      if (m->tiles[i] == 0) {
        sprite_draw(renderer, &tiles, &tile_id, &dst);
      }
    }
  }
   */
void map_free(MAP *m) {
  free(m->tiles);
  m->tiles = NULL;
  m->w = 0;
  m->h = 0;
}
