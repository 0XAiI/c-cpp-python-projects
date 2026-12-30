#ifndef PROMOTION_H
#define PROMOTION_H

#include "config.h"
#include "piece.h"
#include <SDL.h>
#include <stdbool.h>

#define PROMOTION_BORDER_THICKNESS 3
#define PROMOTION_OPTION_COUNT 4
#define PROMOTION_CELL_SIZE CELL_SIZE
#define PROMOTION_PANEL_X                                                      \
  ((WINDOW_WIDTH - PROMOTION_OPTION_COUNT * PROMOTION_CELL_SIZE) / 2)
#define PROMOTION_PANEL_Y ((WINDOW_HEIGHT - PROMOTION_CELL_SIZE) / 2)

typedef struct {
  bool active;
  int row;
  int col;
  bool white;
  bool was_capture; /* remembered so finish_move can play the right sound */
} PromotionPrompt;

/* Returns 'Q'/'R'/'B'/'N', or 0 if the click was outside the overlay. */
char promotion_choice_from_mouse(Vector2i mouse_position);

void draw_promotion_prompt(SDL_Renderer *renderer, const PieceTexture *textures,
                           bool white);

#endif
