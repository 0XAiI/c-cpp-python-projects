#ifndef CONFIG_H
#define CONFIG_H

#include <SDL.h>

#define BOARD_SIZE 8
#define CELL_SIZE 100
#define RADIUS_FOR_CAPTURING (CELL_SIZE / 2 - 8)
#define CAPTURE_RING_THICKNESS 10
#define RADIUS (CELL_SIZE / BOARD_SIZE)

#define WINDOW_WIDTH (CELL_SIZE * BOARD_SIZE)
#define WINDOW_HEIGHT (CELL_SIZE * BOARD_SIZE)
#define WINDOW_TITLE "Chess Game"

/* Frame presentation is synced to the display via PRESENTVSYNC. */

#define COLOR_BOARD_GREEN ((SDL_Color){118, 150, 86, 255})
#define COLOR_BOARD_LIGHT ((SDL_Color){238, 238, 210, 255})
#define COLOR_BOARD_YELLOW ((SDL_Color){247, 208, 70, 255})
#define COLOR_LEGAL_MOVE ((SDL_Color){20, 20, 20, 120})
#define COLOR_BOARD_RED ((SDL_Color){178, 34, 34, 128})
#define COLOR_CAPTURE_RING ((SDL_Color){20, 20, 20, 120})

#define EXIT_AFTER 3 /* seconds */
/* Piece sprite scale, relative to the source texture size. */
#define PIECE_SCALE_FACTOR 0.4f
#define FONT_SIZE 24

typedef struct {
  int x;
  int y;
} Vector2i;

typedef enum {
  GAME_ONGOING = 0,
  GAME_DRAW,
  GAME_CHECKMATE,
} GameState;

#endif
