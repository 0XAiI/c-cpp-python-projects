#include <stdio.h>

#include "../include/promotion.h"


static const char PROMOTION_CHOICES[PROMOTION_OPTION_COUNT] = {'Q', 'R', 'B',
                                                               'N'};
static const PieceType WHITE_PROMOTION_PIECES[PROMOTION_OPTION_COUNT] = {
    PIECE_WHITE_QUEEN, PIECE_WHITE_ROOK, PIECE_WHITE_BISHOP,
    PIECE_WHITE_KNIGHT};
static const PieceType BLACK_PROMOTION_PIECES[PROMOTION_OPTION_COUNT] = {
    PIECE_BLACK_QUEEN, PIECE_BLACK_ROOK, PIECE_BLACK_BISHOP,
    PIECE_BLACK_KNIGHT};

char promotion_choice_from_mouse(Vector2i mouse_position) {
  if (mouse_position.y < PROMOTION_PANEL_Y ||
      mouse_position.y >= PROMOTION_PANEL_Y + PROMOTION_CELL_SIZE) {
    return 0;
  }
  if (mouse_position.x < PROMOTION_PANEL_X ||
      mouse_position.x >=
          PROMOTION_PANEL_X + PROMOTION_OPTION_COUNT * PROMOTION_CELL_SIZE) {
    return 0;
  }

  const int choice_index =
      (mouse_position.x - PROMOTION_PANEL_X) / PROMOTION_CELL_SIZE;
  return PROMOTION_CHOICES[choice_index];
}

void draw_promotion_prompt(SDL_Renderer *renderer, const PieceTexture *textures,
                           bool white) {
  if (!renderer || !textures) {
    fprintf(stderr,
            "draw_promotion_prompt: received NULL renderer or textures\n");
    return;
  }

  if (textures->size.x <= 0 || textures->size.y <= 0) {
    fprintf(stderr, "draw_promotion_prompt: invalid texture size %dx%d\n",
            textures->size.x, textures->size.y);
    return;
  }

  const float piece_width = (float)textures->size.x * PIECE_SCALE_FACTOR;
  const float piece_height = (float)textures->size.y * PIECE_SCALE_FACTOR;
  const PieceType *promotion_pieces;
  promotion_pieces = white ? WHITE_PROMOTION_PIECES : BLACK_PROMOTION_PIECES;

  for (int option = 0; option < PROMOTION_OPTION_COUNT; option++) {
    const int cell_x = PROMOTION_PANEL_X + option * PROMOTION_CELL_SIZE;
    const SDL_Rect cell = {cell_x, PROMOTION_PANEL_Y, CELL_SIZE, CELL_SIZE};

    if (SDL_SetRenderDrawColor(renderer, COLOR_BOARD_YELLOW.r,
                               COLOR_BOARD_YELLOW.g, COLOR_BOARD_YELLOW.b,
                               COLOR_BOARD_YELLOW.a) != 0 ||
        SDL_RenderFillRect(renderer, &cell) != 0) {
      fprintf(stderr,
              "draw_promotion_prompt: failed to draw option background: %s\n",
              SDL_GetError());
      return;
    }

    if (SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255) != 0) {
      fprintf(stderr, "draw_promotion_prompt: failed to set border color: %s\n",
              SDL_GetError());
      return;
    }

    for (int thickness = 0; thickness < PROMOTION_BORDER_THICKNESS;
         thickness++) {
      const SDL_Rect border = {
          cell_x + thickness, PROMOTION_PANEL_Y + thickness,
          CELL_SIZE - 2 * thickness, CELL_SIZE - 2 * thickness};
      if (SDL_RenderDrawRect(renderer, &border) != 0) {
        fprintf(stderr,
                "draw_promotion_prompt: failed to draw option border: %s\n",
                SDL_GetError());
        return;
      }
    }

    for (int thickness = 0; thickness < PROMOTION_BORDER_THICKNESS;
         thickness++) {
      if (SDL_RenderDrawLine(renderer, cell_x + thickness, PROMOTION_PANEL_Y,
                             cell_x + thickness,
                             PROMOTION_PANEL_Y + CELL_SIZE) != 0) {
        fprintf(stderr,
                "draw_promotion_prompt: failed to draw border line: %s\n",
                SDL_GetError());
        return;
      }
    }

    SDL_Texture *texture = textures->texture[promotion_pieces[option]];
    if (!texture) {
      continue;
    }

    const SDL_FRect destination = {
        (float)cell_x + ((float)CELL_SIZE - piece_width) / 2.0f,
        (float)PROMOTION_PANEL_Y + ((float)CELL_SIZE - piece_height) / 2.0f,
        piece_width, piece_height};
    if (SDL_RenderCopyF(renderer, texture, NULL, &destination) != 0) {
      fprintf(stderr,
              "draw_promotion_prompt: failed to draw promotion piece: %s\n",
              SDL_GetError());
      return;
    }
  }
}
