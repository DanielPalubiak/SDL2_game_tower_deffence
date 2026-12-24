#include "config.h"
#include "enemy.h"
#include "game.h"
#include "game_state.h"
#include "map.h"
#include "menu.h"
#include "sprite_manager.h"
#include "turret.h"

#include <SDL.h>
#include <SDL_events.h>
#include <SDL_image.h>
#include <SDL_keycode.h>
#include <SDL_mixer.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/types.h>
#include <wchar.h>

int main() {

  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;
  TTF_Font *font = NULL;
  TTF_Font *hud_font = NULL;
  Mix_Music *music = NULL;
  SDL_Texture *bg_tex = NULL;
  SDL_Texture *tileset_tex = NULL;
  Sprite_sheet bg = {0};
  Sprite_sheet tileset = {0};
  Game game = {.gold = 100, .lives = 20, .wave = 1, .wave_count = 10};
  Game_state state = STATE_MENU;
  Hud_icons icons = {0};
  SDL_Texture *enemy_tex = NULL;
  Sprite_sheet enemy_sheet = {0};
  SDL_Texture *tower_textures[TOWER_TYPE_COUNT] = {0};
  SDL_Texture *tower_icons[TOWER_TYPE_COUNT] = {0};

  SDL_Init(SDL_INIT_VIDEO);
  SDL_Init(SDL_INIT_AUDIO);
  IMG_Init(IMG_INIT_PNG);
  TTF_Init();

  window = SDL_CreateWindow("Tower Defense", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT,
                            SDL_WINDOW_SHOWN);

  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  SDL_RenderSetLogicalSize(renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
  SDL_RenderSetIntegerScale(renderer, SDL_TRUE);

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

  Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, 2, 2048);
  music = Mix_LoadMUS("assets/sounds/main_menu.ogg");
  Mix_PlayMusic(music, -1);

  font = TTF_OpenFont("assets/fonts/Naluka.ttf", 34);
  hud_font = TTF_OpenFont("assets/fonts/Naluka.ttf", 24);

  bg_tex = IMG_LoadTexture(renderer, "assets/bg/bg1.png");
  sprite_sheet_init(&bg, bg_tex, WINDOW_WIDTH, WINDOW_HEIGHT);

  tileset_tex = IMG_LoadTexture(renderer, "assets/textures/map_tiles.png");
  sprite_sheet_init(&tileset, tileset_tex, FRAME_WIDTH, FRAME_HEIGHT);

  icons.coin = IMG_LoadTexture(renderer, "assets/textures/coin.png");
  icons.heart = IMG_LoadTexture(renderer, "assets/textures/heart.png");

  tower_textures[TOWER_PHYSICAL] =
      IMG_LoadTexture(renderer, "assets/turrets/turret_physical.png");

  tower_textures[TOWER_SLOW] =
      IMG_LoadTexture(renderer, "assets/turrets/turret_slow.png");

  tower_textures[TOWER_DOT] =
      IMG_LoadTexture(renderer, "assets/turrets/turret_dot.png");

  tower_icons[TOWER_PHYSICAL] =
      IMG_LoadTexture(renderer, "assets/turrets/turret_physical_icon.png");

  tower_icons[TOWER_SLOW] =
      IMG_LoadTexture(renderer, "assets/turrets/turret_slow_icon.png");

  tower_icons[TOWER_DOT] =
      IMG_LoadTexture(renderer, "assets/turrets/turret_dot_icon.png");

  map_load(&game.map, LEVEL1_PATH);
  game.turret_slots = map_count_turret_slots(&game.map);
  path_build(&game.path);

  enemy_tex = IMG_LoadTexture(renderer, "assets/textures/Bat-Run.png");
  sprite_sheet_init(&enemy_sheet, enemy_tex, FRAME_WIDTH, FRAME_HEIGHT);

  enemy_spawn(game.enemies, &game.path, ENEMY_BAT);
  uint64_t begin = SDL_GetTicks64();

  while (state != STATE_QUIT) {

    uint64_t end = SDL_GetTicks64();
    uint64_t timedelta = end - begin;
    begin = end;
    double dt = timedelta / 1000.0;

    SDL_Event e;
    while (SDL_PollEvent(&e)) {

      if (e.type == SDL_QUIT) {
        state = STATE_QUIT;
        break;
      }

      if (state == STATE_MENU) {
        state = menu_handle_event(&e, state);
      }

      else if (state == STATE_GAME) {
        state = game_handle_event(&e, state, &game);
      }
    }
    if (state == STATE_GAME) {
      game_update(&game, dt);
    }
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    if (state == STATE_MENU) {
      menu_draw(renderer, font, &bg);

    } else if (state == STATE_GAME) {

    game_draw(renderer, hud_font, &game,
          &tileset, &icons, &enemy_sheet,
          tower_textures, tower_icons);
    }
    SDL_RenderPresent(renderer);
  }

  for (int i = 0; i < TOWER_TYPE_COUNT; i++) {
    SDL_DestroyTexture(tower_textures[i]);
    SDL_DestroyTexture(tower_icons[i]);
  }
  map_free(&game.map);
  SDL_DestroyTexture(icons.coin);
  SDL_DestroyTexture(icons.heart);
  SDL_DestroyTexture(bg_tex);
  SDL_DestroyTexture(tileset_tex);
  SDL_DestroyTexture(enemy_tex);
  Mix_FreeMusic(music);
  Mix_CloseAudio();
  TTF_CloseFont(hud_font);
  TTF_CloseFont(font);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_Quit();
  SDL_Quit();

  return 0;
}