#include "button.h"
#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>

SDL_Color Color = {255, 255, 255, 255};

bool button_clicked(Button *b, const SDL_Event *e) {
  if (e->type != SDL_MOUSEBUTTONDOWN || e->button.button != SDL_BUTTON_LEFT)
    return false;

  SDL_Point p = {e->button.x, e->button.y};
  return SDL_PointInRect(&p, &b->rect);
}

bool button_hovered(Button *b, int mx, int my) {
  SDL_Point p = {mx, my};
  return SDL_PointInRect(&p, &b->rect);
}

void button_draw(SDL_Renderer *renderer, TTF_Font *font, Button *b,
                 bool hovered) {

  if (hovered) {

    SDL_SetRenderDrawColor(renderer, 160, 160, 240, 255);
  } else {
    SDL_SetRenderDrawColor(renderer, 80, 80, 200, 255);
  }

  SDL_RenderFillRect(renderer, &b->rect);

  SDL_Surface *surface = TTF_RenderText_Blended(font, b->label, Color);

  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  if (texture) {
    SDL_Rect dst = {b->rect.x + (b->rect.w - surface->w) / 2,
                    b->rect.y + (b->rect.h - surface->h) / 2, surface->w,
                    surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
  }
  SDL_FreeSurface(surface);
}