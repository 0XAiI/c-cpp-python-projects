#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "config.h"
#include "menu.h"
#include "piece.h"
#include "promotion.h"
#include "sound.h"
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>

typedef struct {
  Menu menu;
  GameState state;
  PromotionPrompt promotion;

  SoundEffects sound_effects;
  SDL_Event event;
  SDL_Renderer *renderer;
  SDL_Window *window;

  PieceTexture piece_textures;

  TTF_Font *font;
} Game;

bool init_game(Game *game, Board *board);
bool try_move(Game *game, Board *board, int row, int col);
void run_game(Game *game, Board *board);

/* Safe to call after a partial init. */
void free_game(Game *game);

#endif
