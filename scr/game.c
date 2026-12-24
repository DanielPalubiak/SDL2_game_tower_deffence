#include "game.h"
#include "config.h"
#include "enemy.h"
#include "map.h"
#include "sprite_manager.h"

#include <stdio.h>

Game_state game_handle_event(const SDL_Event *e, Game_state state) {
  if (e->type == SDL_KEYDOWN && e->key.keysym.sym == SDLK_ESCAPE)
    return STATE_MENU;
  return state;
}

void game_update(Game *g, float dt) {
  g->lives -= enemy_update(g->enemies, &g->path, dt);
  if (g->lives < 0)
    g->lives = 0;
}

int hud_item(SDL_Renderer *renderer, TTF_Font *font, SDL_Texture *icon, int x,
             int y, SDL_Color color, const char *text) {

  int iw = 0;
  int ih = 0;
  SDL_QueryTexture(icon, NULL, NULL, &iw, &ih);

  int dw;
  if (ih > 0) {
    dw = iw * HUD_ICON / ih;
  } else {
    dw = HUD_ICON;
  }

  SDL_Rect dst = {x, y, dw, HUD_ICON};
  SDL_RenderCopy(renderer, icon, NULL, &dst);

  int tw = 0;
  int th = 0;
  TTF_SizeText(font, text, &tw, &th);
  draw_text(renderer, font, x + dw + 8, y + (HUD_ICON - th) / 2, color, text);

  return dw + 8 + tw;
}

void draw_text(SDL_Renderer *renderer, TTF_Font *font, int x, int y,
               SDL_Color color, const char *text) {
  SDL_Surface *surface = TTF_RenderText_Blended(font, text, color);

  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  if (texture) {
    SDL_Rect dst = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
  }
  SDL_FreeSurface(surface);
}

void hud_draw(SDL_Renderer *renderer, TTF_Font *font, Hud_icons *icons,
              Game *g) {

  SDL_Color gold = {255, 214, 120, 255};
  SDL_Color red = {255, 100, 100, 255};
  SDL_Color white = {255, 255, 255, 255};

  int x = HUD_MARGIN;
  int y = HUD_MARGIN;

  char text[32];

  snprintf(text, sizeof text, "%d", g->gold);
  x += hud_item(renderer, font, icons->coin, x, y, gold, text) + HUD_PAD;

  snprintf(text, sizeof text, "%d", g->lives);
  x += hud_item(renderer, font, icons->heart, x, y, red, text) + HUD_PAD;

  snprintf(text, sizeof text, "WAVE %d/%d", g->wave, g->wave_count);
  draw_text(renderer, font, x, y + 4, white, text);
}

void game_draw(SDL_Renderer *renderer, TTF_Font *hud_font, Game *g,
               Sprite_sheet *tileset, Hud_icons *icons,
               Sprite_sheet *enemy_sheet) {
  draw_map(&g->map, renderer, tileset);
  enemy_draw(renderer, g->enemies, enemy_sheet);
  hud_draw(renderer, hud_font, icons, g);
}