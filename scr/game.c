#include "game.h"
#include "config.h"
#include "enemy.h"
#include "map.h"
#include "sprite_manager.h"

#include <SDL_events.h>
#include <SDL_render.h>
#include <stdio.h>

Game_state game_handle_event(const SDL_Event *e, Game_state state, Game *g) {

  if (e->type == SDL_KEYDOWN && e->key.keysym.sym == SDLK_ESCAPE) {
    g->build_menu.open = false;
    return STATE_MENU;
  }
  if (e->type != SDL_MOUSEBUTTONDOWN || e->button.button != SDL_BUTTON_LEFT)
    return state;

  SDL_Point mouse = {e->button.x, e->button.y};

  if (g->build_menu.open) {
    int menu_x = (g->build_menu.tile_x - 1) * TILE_SIZE;
    int menu_y = (g->build_menu.tile_y - 1) * TILE_SIZE;

    for (int i = 0; i < TOWER_TYPE_COUNT; i++) {
      SDL_Rect icon = {menu_x + i * 56, menu_y, HUD_ICON, HUD_ICON};

      if (SDL_PointInRect(&mouse, &icon)) {
        Tower_type type = (Tower_type)i;

        if (turret_spawn(&g->map, g->turrets, g->build_menu.tile_x,
                         g->build_menu.tile_y, g->turret_slots, type,
                         &g->gold)) {

          g->build_menu.open = false;
        }
        return state;
      }
    }
    g->build_menu.open = false;
    return state;
  }
  int x = mouse.x / TILE_SIZE;
  int y = mouse.y / TILE_SIZE;

  if (turret_placeable(&g->map, g->turrets, x, y, g->turret_slots)) {

    g->build_menu.open = true;
    g->build_menu.tile_x = x;
    g->build_menu.tile_y = y;
  }

  return state;
}

Game_state game_update(Game *g, float dt) {
  wave_update(&g->wave, g->enemies, &g->path, dt);
  int lost = enemy_update(g->enemies, &g->path, dt);
  g->lives -= lost;

  if (g->lives <= 0) {
    return STATE_LOSE;
  }
  turret_update(g->turrets, g->turret_slots, g->enemies, dt, &g->gold);

  if (g->wave.finished) {
    return STATE_WIN;
  }
  return STATE_GAME;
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

  snprintf(text, sizeof text, "WAVE %d/%d", g->wave.number, g->wave.total);
  draw_text(renderer, font, x, y + 4, white, text);
}

void build_menu_draw(SDL_Renderer *renderer, Game *g,
                     SDL_Texture *tower_icons[TOWER_TYPE_COUNT]) {

  if (!g->build_menu.open)
    return;

  int menu_w = BUILD_MENU_PADDING * 2 + TOWER_TYPE_COUNT * HUD_ICON +
               (TOWER_TYPE_COUNT - 1) * BUILD_MENU_GAP;

  int x = (g->build_menu.tile_x - 1) * TILE_SIZE;
  int y = (g->build_menu.tile_y - 1) * TILE_SIZE;

  if (x + menu_w > g->map.w * TILE_SIZE)
    x = g->build_menu.tile_x * TILE_SIZE - menu_w;

  if (x < 0) {
    x = 0;
  }
  for (int i = 0; i < TOWER_TYPE_COUNT; i++) {

    SDL_Rect dst = {x + BUILD_MENU_PADDING + i * (HUD_ICON + BUILD_MENU_GAP),
                    y + BUILD_MENU_PADDING, HUD_ICON, HUD_ICON};

    SDL_RenderCopy(renderer, tower_icons[i], NULL, &dst);
  }
}

void game_draw(SDL_Renderer *renderer, TTF_Font *hud_font, Game *g,
               Sprite_sheet *tileset, Hud_icons *icons,
               Sprite_sheet enemy_sheets[ENEMY_TYPE_COUNT],
               SDL_Texture *tower_textures[], SDL_Texture *tower_icons[]) {
  draw_map(&g->map, renderer, tileset);
  enemy_draw(renderer, g->enemies, enemy_sheets);
  turret_draw(renderer, tower_textures, g->turrets, g->turret_slots);
  hud_draw(renderer, hud_font, icons, g);
  if (g->build_menu.open) {
    build_menu_draw(renderer, g, tower_icons);
  }
}