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
void draw_label(SDL_Renderer *renderer, TTF_Font *font, char *text,
                SDL_Color color, SDL_Rect *box) {
  SDL_Surface *surf =
      TTF_RenderText_Blended(font, text, (SDL_Color){255, 255, 255, 255});

  SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
  if (tex) {
    SDL_Rect dst = {box->x + (box->w - surf->w) / 2,
                    box->y + (box->h - surf->h) / 2, surf->w, surf->h};
    SDL_Rect shadow = {dst.x + 2, dst.y + 2, dst.w, dst.h};

    SDL_SetTextureColorMod(tex, 0, 0, 0);
    SDL_SetTextureAlphaMod(tex, 170);
    SDL_RenderCopy(renderer, tex, NULL, &shadow);

    SDL_SetTextureColorMod(tex, color.r, color.g, color.b);
    SDL_SetTextureAlphaMod(tex, 255);
    SDL_RenderCopy(renderer, tex, NULL, &dst);

    SDL_DestroyTexture(tex);
  }
  SDL_FreeSurface(surf);
}

void button_draw(SDL_Renderer *renderer, TTF_Font *font, Button *b,
                 bool hovered) {

  SDL_Rect *r = &b->rect;
  SDL_Rect shadow = {r->x + 4, r->y + 4, r->w, r->h};
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 110);
  SDL_RenderFillRect(renderer, &shadow);

  if (hovered) {
    SDL_SetRenderDrawColor(renderer, 52, 72, 130, 240);
  } else {
    SDL_SetRenderDrawColor(renderer, 18, 24, 48, 225);
  }
  SDL_RenderFillRect(renderer, r);

  if (hovered) {
    SDL_SetRenderDrawColor(renderer, 255, 196, 90, 255);
  } else {
    SDL_SetRenderDrawColor(renderer, 120, 150, 210, 255);
  }

  SDL_RenderDrawRect(renderer, r);
  SDL_Rect inner = {r->x + 1, r->y + 1, r->w - 2, r->h - 2};
  SDL_RenderDrawRect(renderer, &inner);

  SDL_Color text = {235, 240, 255, 255};
  if (hovered) {
    text.r = 255;
    text.g = 214;
    text.b = 120;
  }

  draw_label(renderer, font, b->label, text, r);
}