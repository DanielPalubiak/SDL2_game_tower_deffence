#include "game_state.h"
#include "map.h"
#include "menu.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL_events.h>
#include <SDL_keycode.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/types.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(int argc, char *argv[]) {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Init(SDL_INIT_AUDIO);
  TTF_Init();

  SDL_Window *window = SDL_CreateWindow("Tower_defense", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH,
                                        WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024);
  Mix_Music *music = Mix_LoadMUS("assets/sounds/bg.mp3");
  Mix_PlayMusic(music, -1);

  TTF_Font *font = TTF_OpenFont("assets/fonts/Naluka.ttf", 34);

  Game_state state = menu(renderer, font);

  const char *path = "assets/maps/lvl1.txt";
  MAP map1 = {0};
  map_load(&map1, path);

  

  if (state == STATE_GAME) {
    // void running();
  }
  map_free(&map1);
  Mix_FreeMusic(music);
  Mix_CloseAudio();
  TTF_CloseFont(font);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_Quit();
  SDL_Quit();

  return 0;
}