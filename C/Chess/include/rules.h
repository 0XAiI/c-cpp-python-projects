#ifndef RULES_H
#define RULES_H

#include "board.h"
#include "config.h"

#include <stdbool.h>

bool is_legal_move(const Board *board, int from_row, int from_col, int to_row,
                   int to_col);

void draw_filled_circle(SDL_Renderer *renderer, int center_x, int center_y);

void draw_unfilled_circle(SDL_Renderer *renderer, int center_x, int center_y);

bool is_capture_move(const Board *board, int from_row, int from_col, int to_row,
                     int to_col);

bool is_promotion(const Board *board, int row, int col);

void pawn_promotion(Board *board, int row, int col, char choice);

void draw_legal_moves(SDL_Renderer *renderer, const Board *board);

bool move_leaves_king_in_check(const Board *board, int from_row, int from_col,
                               int to_row, int to_col);

void reset_en_passant(void);

void set_en_passant(int enemy_row, int enemy_col);

bool en_passant(const Board *board, int pawn_row, int pawn_col, int enemy_row,
                int enemy_col);

bool is_castling_move(const Board *board, int from_row, int from_col,
                      int to_row, int to_col);

bool is_king_in_check(const Board *board);

bool has_any_legal_move(const Board *board);

bool is_checkmate(const Board *board);

bool is_insufficient_material(const Board *board);

bool is_stalemate(const Board *board);

#endif
