#ifndef BUTTON_H
#define BUTTON_H

#include "game_state.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>

typedef struct {
  SDL_Rect rect;
  char *label;
  Game_state target;
} Button;

bool button_clicked(Button *b, const SDL_Event *e);
bool button_hovered(Button *b, int mx, int my);
void button_draw(SDL_Renderer *renderer, TTF_Font *font, Button *b,
                 bool hovered);

#endif