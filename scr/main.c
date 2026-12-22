#include "game.h"
#include "game_state.h"
#include "map.h"
#include "menu.h"
#include "sprite_manager.h"

#include <SDL.h>
#include <SDL_events.h>
#include <SDL_image.h>
#include <SDL_keycode.h>
#include <SDL_mixer.h>
#include <SDL_render.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/types.h>

#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 768
#define MAP1_PATH "assets/maps/lvl1.txt"

int main(int argc, char *argv[]) {

  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;
  TTF_Font *font = NULL;
  SDL_Texture *bg_tex = NULL;
  SDL_Texture *tileset_tex = NULL;
  Sprite_sheet bg = {0};
  Sprite_sheet tileset = {0};
  MAP map1 = {0};

  SDL_Init(SDL_INIT_VIDEO);
  SDL_Init(SDL_INIT_AUDIO);
  IMG_Init(IMG_INIT_PNG);
  TTF_Init();

  window = SDL_CreateWindow("Tower_defense", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT,
                            SDL_WINDOW_SHOWN);

  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  SDL_RenderSetLogicalSize(renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
  SDL_RenderSetIntegerScale(renderer, SDL_TRUE);

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

  Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, 2, 2048);
  Mix_Music *music = Mix_LoadMUS("assets/sounds/main_menu.ogg");
  Mix_PlayMusic(music, -1);

  font = TTF_OpenFont("assets/fonts/Naluka.ttf", 34);

  bg_tex = IMG_LoadTexture(renderer, "assets/bg/bg1.png");
  sprite_sheet_init(&bg, bg_tex, WINDOW_WIDTH, WINDOW_HEIGHT);

  tileset_tex = IMG_LoadTexture(renderer, "assets/textures/tileset.png");
  sprite_sheet_init(&tileset, tileset_tex, 32, 32);

  map_load(&map1, MAP1_PATH);

  Game_state state = STATE_MENU;

  while (state != STATE_QUIT) {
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
        state = game_handle_event(&e, state);
      }
    }
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    if (state == STATE_MENU) {
      menu_draw(renderer, font, &bg);

    } else if (state == STATE_GAME) {

      game_draw(renderer, &map1, &tileset);
    }
    SDL_RenderPresent(renderer);
  }

  map_free(&map1);
  SDL_DestroyTexture(bg_tex);
  SDL_DestroyTexture(tileset_tex);
  Mix_FreeMusic(music);
  Mix_CloseAudio();
  TTF_CloseFont(font);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_Quit();
  SDL_Quit();

  return 0;
}