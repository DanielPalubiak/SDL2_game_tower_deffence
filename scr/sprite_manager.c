#include "sprite_manager.h"

#include <SDL.h>
#include <SDL_events.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <stdbool.h>
#include <stdint.h>
#include <wchar.h>

bool sprite_sheet_init(Sprite_sheet *s, SDL_Texture *texture, int frame_width,
                       int frame_height) {

  if (!texture || frame_width <= 0 || frame_height <= 0) {
    return false;
  }

  int w = 0;
  int h = 0;

  if (SDL_QueryTexture(texture, NULL, NULL, &w, &h) != 0) {
    return false;
  }

  s->texture = texture;
  s->frame_width = frame_width;
  s->frame_height = frame_height;
  s->cols = w / frame_width;
  s->count = s->cols * (h / frame_height);
  return s->count > 0;
}

void sprite_draw(SDL_Renderer *renderer, Sprite_sheet *s, int frame,
                 SDL_Rect *dst) {

  frame = frame % s->count;
  SDL_Rect src = {(frame % s->cols) * s->frame_width,
                  (frame / s->cols) * s->frame_height, s->frame_width,
                  s->frame_height};

  SDL_RenderCopy(renderer, s->texture, &src, dst);
}

void sprite_draw_rect(SDL_Renderer *renderer, Sprite_sheet *s, SDL_Rect *src,
                      SDL_Rect *dst) {

  SDL_RenderCopy(renderer, s->texture, src, dst);
}
