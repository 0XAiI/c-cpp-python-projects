#include <SDL_pixels.h>
#include <SDL_render.h>
#include <SDL_ttf.h>

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "../include/board.h"

#include "../include/input.h"
#include "../include/rules.h"

bool init_board(Board *board) {
  if (!board) {
    fprintf(stderr, "init_board: received NULL board\n");
    return false;
  }

  // clang-format off
  const char initial_map[BOARD_SIZE][BOARD_SIZE] = {
      {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
      {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
      {'.', '.', '.', '.', '.', '.', '.', '.'},
      {'.', '.', '.', '.', '.', '.', '.', '.'},
      {'.', '.', '.', '.', '.', '.', '.', '.'},
      {'.', '.', '.', '.', '.', '.', '.', '.'},
      {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
      {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
  };
  // clang-format on

  board->has_selection = false;
  board->white_turn = true;
  board->selected_row = -1;
  board->selected_col = -1;
  board->castling_rights.white_kingside = true;
  board->castling_rights.white_queenside = true;
  board->castling_rights.black_kingside = true;
  board->castling_rights.black_queenside = true;
  reset_en_passant();
  memcpy(board->map, initial_map, sizeof(initial_map));

  return true;
}

/* Update the selected square from a left click. */
void handle_board_events(Board *board, const SDL_Event event) {
  if (!board) {
    fprintf(stderr, "handle_board_events: received NULL board\n");
    return;
  }

  if (!is_mouse_left_click(event)) {
    return;
  }

  int clicked_row = -1;
  int clicked_col = -1;

  const Vector2i mouse_position = get_mouse_position(event);
  square_from_mouse(mouse_position, &clicked_row, &clicked_col);

  /* Clicking outside the board or on an empty square clears the selection. */
  if (!is_square_inside_board(clicked_row, clicked_col) ||
      !board_has_piece_at(board, clicked_row, clicked_col)) {
    clear_selection(board);
    return;
  }

  if (board->has_selection && board->selected_row == clicked_row &&
      board->selected_col == clicked_col) {
    clear_selection(board);
  } else {
    board->has_selection = true;
    board->selected_row = clicked_row;
    board->selected_col = clicked_col;
  }
}

bool board_has_piece_at(const Board *board, int row, int col) {
  if (!board) {
    fprintf(stderr, "board_has_piece_at: received NULL board\n");
    return false;
  }
  if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
    fprintf(stderr,
            "board_has_piece_at: out-of-bounds position (row=%d, col=%d)\n",
            row, col);
    return false;
  }

  return board->map[row][col] != '.';
}

void draw_board(SDL_Renderer *renderer, const Board *board, bool king_check) {
  if (!renderer) {
    fprintf(stderr, "draw_board: received NULL renderer\n");
    return;
  }
  if (!board) {
    fprintf(stderr, "draw_board: received NULL board\n");
    return;
  }

  int king_row = -1;
  int king_col = -1;
  if (king_check) {
    char king;
    if (board->white_turn) {
      king = 'K';
    } else {
      king = 'k';
    }
    find_piece(board, king, &king_row, &king_col);
  }

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      const SDL_Rect square = {col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE,
                               CELL_SIZE};

      /* Even (row + col) sums are the light squares of the checker pattern. */
      SDL_Color color;
      if (((row + col) % 2) == 0) {
        color = COLOR_BOARD_LIGHT;
      } else {
        color = COLOR_BOARD_GREEN;
      }

      if (board->has_selection && board->selected_row == row &&
          board->selected_col == col) {
        color = COLOR_BOARD_YELLOW;
      }

      if (king_check && king_row == row && king_col == col) {
        color = COLOR_BOARD_RED;
      }

      if (SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b,
                                 color.a) != 0 ||
          SDL_RenderFillRect(renderer, &square) != 0) {
        fprintf(stderr, "draw_board: failed to draw square: %s\n",
                SDL_GetError());
        return;
      }
    }
  }
}

/* Draw the file letters (a-h) at the bottom edge of each column. */
static void draw_file_labels(SDL_Renderer *renderer, TTF_Font *font) {
  for (int col = 0; col < BOARD_SIZE; col++) {
    const char text[] = {(char)('a' + col), '\0'};
    SDL_Color color;
    if ((col % 2) == 0) {
      color = COLOR_BOARD_LIGHT;
    } else {
      color = COLOR_BOARD_GREEN;
    }

    SDL_Surface *surface = TTF_RenderUTF8_Blended(font, text, color);
    if (!surface) {
      fprintf(stderr, "draw_file_labels: TTF_RenderUTF8_Blended failed: %s\n",
              TTF_GetError());
      return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) {
      fprintf(stderr,
              "draw_file_labels: SDL_CreateTextureFromSurface failed: %s\n",
              SDL_GetError());
      return;
    }

    SDL_Rect destination = {0, WINDOW_HEIGHT - CELL_SIZE / 3, 0, 0};
    if (SDL_QueryTexture(texture, NULL, NULL, &destination.w, &destination.h) !=
        0) {
      fprintf(stderr, "draw_file_labels: SDL_QueryTexture failed: %s\n",
              SDL_GetError());
      SDL_DestroyTexture(texture);
      return;
    }
    destination.x = (col + 1) * CELL_SIZE - destination.w - 4;

    if (SDL_RenderCopy(renderer, texture, NULL, &destination) != 0) {
      fprintf(stderr, "draw_file_labels: SDL_RenderCopy failed: %s\n",
              SDL_GetError());
    }
    SDL_DestroyTexture(texture);
  }
}

/* Draw the rank numbers (8-1) at the left edge of each row. */
static void draw_rank_labels(SDL_Renderer *renderer, TTF_Font *font) {
  for (int row = 0; row < BOARD_SIZE; row++) {
    const char text[] = {(char)('8' - row), '\0'};
    SDL_Color color;
    if ((row % 2) == 0) {
      color = COLOR_BOARD_GREEN;
    } else {
      color = COLOR_BOARD_LIGHT;
    }

    SDL_Surface *surface = TTF_RenderUTF8_Blended(font, text, color);
    if (!surface) {
      fprintf(stderr, "draw_rank_labels: TTF_RenderUTF8_Blended failed: %s\n",
              TTF_GetError());
      return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) {
      fprintf(stderr,
              "draw_rank_labels: SDL_CreateTextureFromSurface failed: %s\n",
              SDL_GetError());
      return;
    }

    SDL_Rect destination = {4, row * CELL_SIZE + 4, 0, 0};
    if (SDL_QueryTexture(texture, NULL, NULL, &destination.w, &destination.h) !=
        0) {
      fprintf(stderr, "draw_rank_labels: SDL_QueryTexture failed: %s\n",
              SDL_GetError());
      SDL_DestroyTexture(texture);
      return;
    }

    if (SDL_RenderCopy(renderer, texture, NULL, &destination) != 0) {
      fprintf(stderr, "draw_rank_labels: SDL_RenderCopy failed: %s\n",
              SDL_GetError());
    }
    SDL_DestroyTexture(texture);
  }
}

void draw_board_coordinates(SDL_Renderer *renderer, TTF_Font *font) {
  if (!renderer) {
    fprintf(stderr, "draw_board_coordinates: received NULL renderer\n");
    return;
  }
  if (!font) {
    fprintf(stderr, "draw_board_coordinates: received NULL font\n");
    return;
  }

  draw_file_labels(renderer, font);
  draw_rank_labels(renderer, font);
}

/* Find a piece character and return its coordinates. */
bool find_piece(const Board *board, char piece, int *row_out, int *col_out) {
  if (!board || !row_out || !col_out) {
    return false;
  }

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      if (board->map[row][col] == piece) {
        *row_out = row;
        *col_out = col;
        return true;
      }
    }
  }

  return false;
}

void clear_selection(Board *board) {
  if (!board) {
    return;
  }

  board->has_selection = false;
  board->selected_row = -1;
  board->selected_col = -1;
}

char get_piece_at(const Board *board, int row, int col) {
  if (!board) {
    return '.';
  }

  if (!is_square_inside_board(row, col)) {
    return '.';
  }

  return board->map[row][col];
}

/* Return true for two pieces of the same color. */
bool is_same_color(char piece_a, char piece_b) {
  if (piece_a == '.' || piece_b == '.') {
    return false;
  }

  return isupper((unsigned char)piece_a) == isupper((unsigned char)piece_b);
}

void free_board_font(TTF_Font **font) {
  if (!font || !*font) {
    return;
  }

  TTF_CloseFont(*font);
  *font = NULL;
}
