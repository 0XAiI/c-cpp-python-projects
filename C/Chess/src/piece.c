#include <SDL_error.h>
#include <SDL_image.h>
#include <SDL_render.h>

#include <stdio.h>

#include "../include/piece.h"


PieceType piece_type_from_char(char symbol) {
  switch (symbol) {
  case 'P':
    return PIECE_WHITE_PAWN;
  case 'N':
    return PIECE_WHITE_KNIGHT;
  case 'B':
    return PIECE_WHITE_BISHOP;
  case 'R':
    return PIECE_WHITE_ROOK;
  case 'Q':
    return PIECE_WHITE_QUEEN;
  case 'K':
    return PIECE_WHITE_KING;

  case 'p':
    return PIECE_BLACK_PAWN;
  case 'n':
    return PIECE_BLACK_KNIGHT;
  case 'b':
    return PIECE_BLACK_BISHOP;
  case 'r':
    return PIECE_BLACK_ROOK;
  case 'q':
    return PIECE_BLACK_QUEEN;
  case 'k':
    return PIECE_BLACK_KING;

  default:
    return PIECE_NONE; /* empty or unknown */
  }
}

/* Asset paths are relative to the current working directory. */
const char *get_piece_path(PieceType type) {
  switch (type) {
  case PIECE_WHITE_KING:
    return "assets/pieces/wK.png";
  case PIECE_WHITE_QUEEN:
    return "assets/pieces/wQ.png";
  case PIECE_WHITE_ROOK:
    return "assets/pieces/wR.png";
  case PIECE_WHITE_BISHOP:
    return "assets/pieces/wB.png";
  case PIECE_WHITE_KNIGHT:
    return "assets/pieces/wN.png";
  case PIECE_WHITE_PAWN:
    return "assets/pieces/wP.png";

  case PIECE_BLACK_KING:
    return "assets/pieces/bK.png";
  case PIECE_BLACK_QUEEN:
    return "assets/pieces/bQ.png";
  case PIECE_BLACK_ROOK:
    return "assets/pieces/bR.png";
  case PIECE_BLACK_BISHOP:
    return "assets/pieces/bB.png";
  case PIECE_BLACK_KNIGHT:
    return "assets/pieces/bN.png";
  case PIECE_BLACK_PAWN:
    return "assets/pieces/bP.png";

  case PIECE_NONE:
  default:
    return NULL;
  }
}

bool load_piece_textures(SDL_Renderer *renderer, PieceTexture *textures) {
  if (!renderer) {
    fprintf(stderr, "load_piece_textures: received NULL renderer\n");
    return false;
  }
  if (!textures) {
    fprintf(stderr, "load_piece_textures: received NULL texture table\n");
    return false;
  }

  /* Reset textures before loading. */
  for (int i = 0; i < PIECE_TYPE_COUNT; i++) {
    textures->texture[i] = NULL;
  }
  textures->size = (Vector2i){0, 0};

  for (PieceType type = PIECE_WHITE_PAWN; type <= PIECE_BLACK_KING; type++) {
    const char *path = get_piece_path(type);
    if (!path) {
      fprintf(stderr,
              "load_piece_textures: missing asset path for piece type %d\n",
              (int)type);
      free_piece_textures(textures);
      return false;
    }

    textures->texture[type] = IMG_LoadTexture(renderer, path);
    if (!textures->texture[type]) {
      fprintf(stderr,
              "load_piece_textures: IMG_LoadTexture failed for '%s': "
              "%s\n",
              path, IMG_GetError());
      free_piece_textures(textures);
      return false;
    }
  }

  /* Cache the shared sprite dimensions. */
  if (SDL_QueryTexture(textures->texture[PIECE_WHITE_PAWN], NULL, NULL,
                       &textures->size.x, &textures->size.y) != 0) {
    fprintf(stderr, "load_piece_textures: SDL_QueryTexture failed: %s\n",
            SDL_GetError());
    free_piece_textures(textures);
    return false;
  }

  return true;
}

void draw_pieces(SDL_Renderer *renderer, const PieceTexture *textures,
                 const Board *board) {
  if (!renderer) {
    fprintf(stderr, "draw_pieces: received NULL renderer\n");
    return;
  }
  if (!textures) {
    fprintf(stderr, "draw_pieces: received NULL texture table\n");
    return;
  }
  if (!board) {
    fprintf(stderr, "draw_pieces: received NULL board\n");
    return;
  }

  if (textures->size.x <= 0 || textures->size.y <= 0) {
    fprintf(stderr, "draw_pieces: texture table has invalid size %dx%d\n",
            textures->size.x, textures->size.y);
    return;
  }

  const float piece_width = (float)textures->size.x * PIECE_SCALE_FACTOR;
  const float piece_height = (float)textures->size.y * PIECE_SCALE_FACTOR;

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      const PieceType type = piece_type_from_char(board->map[row][col]);
      if (type == PIECE_NONE) {
        continue;
      }

      SDL_Texture *texture = textures->texture[type];
      if (!texture) {
        fprintf(stderr,
                "draw_pieces: missing texture for piece type %d at "
                "(row=%d, col=%d)\n",
                (int)type, row, col);
        continue;
      }

      /* Center the scaled piece sprite inside its board cell. */
      const SDL_FRect destination = {
          (float)(col * CELL_SIZE) + ((float)CELL_SIZE - piece_width) / 2.0f,
          (float)(row * CELL_SIZE) + ((float)CELL_SIZE - piece_height) / 2.0f,
          piece_width, piece_height};

      if (SDL_RenderCopyF(renderer, texture, NULL, &destination) != 0) {
        fprintf(stderr,
                "draw_pieces: SDL_RenderCopyF failed for piece type %d at "
                "(row=%d, col=%d): %s\n",
                (int)type, row, col, SDL_GetError());
      }
    }
  }
}

void free_piece_textures(PieceTexture *textures) {
  if (!textures) {
    return;
  }

  for (int i = 0; i < PIECE_TYPE_COUNT; i++) {
    if (textures->texture[i]) {
      SDL_DestroyTexture(textures->texture[i]);
      textures->texture[i] = NULL;
    }
  }
  textures->size = (Vector2i){0, 0};
}
