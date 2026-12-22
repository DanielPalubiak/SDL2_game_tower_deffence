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
#include <stdbool.h>
#include <stdio.h>
#include <sys/types.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(int argc, char *argv[]) {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Init(SDL_INIT_AUDIO);
  IMG_Init(IMG_INIT_PNG);
  TTF_Init();

  SDL_Window *window = SDL_CreateWindow("Tower_defense", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH,
                                        WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, 2, 2048);
  Mix_Music *music = Mix_LoadMUS("assets/sounds/main_menu.ogg");
  Mix_PlayMusic(music, -1);

  SDL_Texture *bg_tex = IMG_LoadTexture(renderer, "assets/bg/800x600.png");
  Sprite_sheet bg = {0};
  sprite_sheet_init(&bg, bg_tex, WINDOW_WIDTH, WINDOW_HEIGHT);

  TTF_Font *font = TTF_OpenFont("assets/fonts/Naluka.ttf", 34);

  Game_state state = menu(renderer, font, &bg);

  const char *path = "assets/maps/lvl1.txt";
  MAP map1 = {0};
  map_load(&map1, path);
  draw_map(&map1, renderer);

  if (state == STATE_GAME) {
    game();
  }
  map_free(&map1);
  SDL_DestroyTexture(bg_tex);
  Mix_FreeMusic(music);
  Mix_CloseAudio();
  TTF_CloseFont(font);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_Quit();
  SDL_Quit();

  return 0;
}