#ifndef SPRITE_MANAGER
#define SPRITE_MANAGER

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>

typedef struct {

  SDL_Texture *texture;
  int frame_width;
  int frame_height;
  int cols;
  int count;

} Sprite_sheet;

bool sprite_sheet_init(Sprite_sheet *s, SDL_Texture *texture, int frame_width,
                       int frame_height);

void sprite_draw(SDL_Renderer *renderer, const Sprite_sheet *s, int frame,
                 const SDL_Rect *dst);
#endif