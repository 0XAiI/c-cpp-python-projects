#ifndef PIECE_H
#define PIECE_H

#include "board.h"
#include "config.h"
#include <SDL.h>
#include <stdbool.h>

typedef enum {
  PIECE_NONE = 0,
  PIECE_WHITE_PAWN,
  PIECE_WHITE_KNIGHT,
  PIECE_WHITE_BISHOP,
  PIECE_WHITE_ROOK,
  PIECE_WHITE_QUEEN,
  PIECE_WHITE_KING,
  PIECE_BLACK_PAWN,
  PIECE_BLACK_KNIGHT,
  PIECE_BLACK_BISHOP,
  PIECE_BLACK_ROOK,
  PIECE_BLACK_QUEEN,
  PIECE_BLACK_KING,
  PIECE_TYPE_COUNT
} PieceType;

/* Shared piece textures and cached sprite size. */
typedef struct {
  SDL_Texture *texture[PIECE_TYPE_COUNT];
  Vector2i size;
} PieceTexture;

PieceType piece_type_from_char(char symbol);

const char *get_piece_path(PieceType type);

bool load_piece_textures(SDL_Renderer *renderer, PieceTexture *textures);

void draw_pieces(SDL_Renderer *renderer, const PieceTexture *textures,
                 const Board *board);

void free_piece_textures(PieceTexture *textures);

#endif
