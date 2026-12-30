#ifndef BOARD_H
#define BOARD_H

#include "config.h"
#include <SDL_events.h>
#include <SDL_render.h>
#include <SDL_ttf.h>
#include <stdbool.h>

/* Remaining castling availability for each side and wing. */
typedef struct {
  bool white_kingside;
  bool white_queenside;
  bool black_kingside;
  bool black_queenside;
} CastlingRights;

/* Board state.
 * map[row][col] uses FEN-like chars:
 *   uppercase = white (P,N,B,R,Q,K), lowercase = black (p,n,b,r,q,k),
 *   '.' = empty.
 */
typedef struct {
  bool has_selection;
  bool white_turn;
  int selected_row;
  int selected_col;
  CastlingRights castling_rights;
  char map[BOARD_SIZE][BOARD_SIZE];
} Board;

bool init_board(Board *board);

void handle_board_events(Board *board, const SDL_Event event);

bool board_has_piece_at(const Board *board, int row, int col);

void draw_board(SDL_Renderer *renderer, const Board *board, bool king_check);

void draw_board_coordinates(SDL_Renderer *renderer, TTF_Font *font);

char get_piece_at(const Board *board, int row, int col);

bool find_piece(const Board *board, char piece, int *row_out, int *col_out);

bool is_same_color(char piece_a, char piece_b);

void clear_selection(Board *board);

void free_board_font(TTF_Font **font);

#endif
