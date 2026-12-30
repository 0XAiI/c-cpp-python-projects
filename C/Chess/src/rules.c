#include <SDL_render.h>

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/rules.h"

#include "../include/input.h"

static int en_passant_row = -1;
static int en_passant_col = -1;

/* Check that no piece blocks the path between two squares. */
static bool is_path_clear(const Board *board, int from_row, int from_col,
                          int to_row, int to_col) {
  if (!board || !is_square_inside_board(from_row, from_col) ||
      !is_square_inside_board(to_row, to_col)) {
    return false;
  }

  while (from_row != to_row || from_col != to_col) {
    if (from_row < to_row) {
      from_row++;
    } else if (from_row > to_row) {
      from_row--;
    }

    if (from_col < to_col) {
      from_col++;
    } else if (from_col > to_col) {
      from_col--;
    }

    if (from_row == to_row && from_col == to_col) {
      break;
    }

    if (board->map[from_row][from_col] != '.') {
      return false;
    }
  }

  return true;
}

/* Clear the en passant target square. */
void reset_en_passant(void) {
  en_passant_row = -1;
  en_passant_col = -1;
}

/* Remember the pawn square available for en passant. */
void set_en_passant(int enemy_row, int enemy_col) {
  en_passant_row = enemy_row;
  en_passant_col = enemy_col;
}

/* Check whether a pawn can capture the adjacent pawn en passant. */
bool en_passant(const Board *board, int pawn_row, int pawn_col, int enemy_row,
                int enemy_col) {
  if (!board) {
    return false;
  }

  if (pawn_row != enemy_row) {
    return false;
  }

  if (abs(pawn_col - enemy_col) != 1) {
    return false;
  }

  if (enemy_row != en_passant_row || enemy_col != en_passant_col) {
    return false;
  }

  const char pawn = get_piece_at(board, pawn_row, pawn_col);
  const char enemy = get_piece_at(board, enemy_row, enemy_col);

  if (tolower((unsigned char)pawn) != 'p' ||
      tolower((unsigned char)enemy) != 'p') {
    return false;
  }

  if (is_same_color(pawn, enemy)) {
    return false;
  }

  int direction;
  if (isupper((unsigned char)pawn)) {
    direction = -1;
  } else {
    direction = 1;
  }
  const int dest_row = pawn_row + direction;
  const int dest_col = enemy_col;
  if (!is_square_inside_board(dest_row, dest_col)) {
    return false;
  }

  if (board->map[dest_row][dest_col] != '.') {
    return false;
  }

  return true;
}

bool is_promotion(const Board *board, int row, int col) {
  if (!board) {
    return false;
  }

  const char piece = get_piece_at(board, row, col);
  if (piece == 'P') {
    return row == 0;
  }
  if (piece == 'p') {
    return row == BOARD_SIZE - 1;
  }

  return false;
}

void pawn_promotion(Board *board, int row, int col, char choice) {
  if (!board) {
    return;
  }

  if (!is_promotion(board, row, col)) {
    return;
  }

  const char pawn = get_piece_at(board, row, col);
  const bool is_white_pawn = isupper((unsigned char)pawn);
  if (is_white_pawn) {
    const char upper_choice = (char)toupper((unsigned char)choice);
    switch (upper_choice) {
    case 'Q':
      board->map[row][col] = 'Q';
      break;

    case 'N':
      board->map[row][col] = 'N';
      break;

    case 'B':
      board->map[row][col] = 'B';
      break;

    case 'R':
      board->map[row][col] = 'R';
      break;

    default:
      board->map[row][col] = 'Q';
      break;
    }
  } else {
    const char lower_choice = (char)tolower((unsigned char)choice);
    switch (lower_choice) {
    case 'q':
      board->map[row][col] = 'q';
      break;

    case 'n':
      board->map[row][col] = 'n';
      break;

    case 'b':
      board->map[row][col] = 'b';
      break;

    case 'r':
      board->map[row][col] = 'r';
      break;

    default:
      board->map[row][col] = 'q';
      break;
    }
  }
}

/* Check the static conditions for castling (king safety is checked separately).
 */
bool is_castling_move(const Board *board, int from_row, int from_col,
                      int to_row, int to_col) {
  if (!board) {
    return false;
  }

  if (!is_square_inside_board(from_row, from_col) ||
      !is_square_inside_board(to_row, to_col)) {
    return false;
  }

  const char moving = board->map[from_row][from_col];
  if (moving != 'K' && moving != 'k') {
    return false;
  }

  const bool is_white = moving == 'K';
  int home_row;
  char rook;
  if (is_white) {
    home_row = 7;
    rook = 'R';
  } else {
    home_row = 0;
    rook = 'r';
  }

  if (from_row != home_row || from_col != 4 || to_row != home_row) {
    return false;
  }

  if (to_col == 6) {
    if (is_white) {
      if (!board->castling_rights.white_kingside) {
        return false;
      }
    } else {
      if (!board->castling_rights.black_kingside) {
        return false;
      }
    }
    if (board->map[home_row][7] != rook) {
      return false;
    }
    if (board->map[home_row][5] != '.' || board->map[home_row][6] != '.') {
      return false;
    }
    return true;
  }

  if (to_col == 2) {
    if (is_white) {
      if (!board->castling_rights.white_queenside) {
        return false;
      }
    } else {
      if (!board->castling_rights.black_queenside) {
        return false;
      }
    }
    if (board->map[home_row][0] != rook) {
      return false;
    }
    if (board->map[home_row][1] != '.' || board->map[home_row][2] != '.' ||
        board->map[home_row][3] != '.') {
      return false;
    }
    return true;
  }

  return false;
}

/* Check piece movement and capture rules, ignoring king safety. */
bool is_legal_move(const Board *board, int from_row, int from_col, int to_row,
                   int to_col) {
  if (!board) {
    return false;
  }

  if (!is_square_inside_board(from_row, from_col) ||
      !is_square_inside_board(to_row, to_col)) {
    return false;
  }

  if (from_row == to_row && from_col == to_col) {
    return false;
  }

  const char moving = board->map[from_row][from_col];
  const char target = board->map[to_row][to_col];

  if (moving == '.') {
    return false;
  }

  if (is_same_color(moving, target)) {
    return false;
  }

  const int row_delta = to_row - from_row;
  const int col_delta = to_col - from_col;
  const int abs_row_delta = abs(row_delta);
  const int abs_col_delta = abs(col_delta);
  const bool is_white = isupper((unsigned char)moving) != 0;
  const char piece_kind = (char)tolower((unsigned char)moving);

  switch (piece_kind) {
  case 'p': {
    int direction;
    int start_row;
    if (is_white) {
      direction = -1;
      start_row = 6;
    } else {
      direction = 1;
      start_row = 1;
    }

    if (col_delta == 0 && row_delta == direction && target == '.') {
      return true;
    }
    if (col_delta == 0 && from_row == start_row && row_delta == 2 * direction &&
        target == '.' && board->map[from_row + direction][from_col] == '.') {
      return true;
    }
    if (target != '.' && abs_col_delta == 1 && row_delta == direction) {
      return true;
    }

    if (target == '.' && abs_col_delta == 1 && row_delta == direction &&
        en_passant(board, from_row, from_col, from_row, to_col)) {
      return true;
    }

    return false;
  }

  case 'n': {
    return (abs_row_delta == 2 && abs_col_delta == 1) ||
           (abs_row_delta == 1 && abs_col_delta == 2);
  }

  case 'q': {
    return (col_delta == 0 || row_delta == 0 ||
            abs_row_delta == abs_col_delta) &&
           is_path_clear(board, from_row, from_col, to_row, to_col);
  }

  case 'b': {
    return abs_row_delta == abs_col_delta && abs_row_delta > 0 &&
           is_path_clear(board, from_row, from_col, to_row, to_col);
  }

  case 'r': {
    return (col_delta == 0 || row_delta == 0) &&
           is_path_clear(board, from_row, from_col, to_row, to_col);
  }

  case 'k': {
    return (abs_col_delta <= 1 && abs_row_delta <= 1) ||
           is_castling_move(board, from_row, from_col, to_row, to_col);
  }

  default: {
    return false;
  }
  }
}

/* Draw a filled circle using horizontal lines. */
void draw_filled_circle(SDL_Renderer *renderer, int center_x, int center_y) {
  if (!renderer) {
    fprintf(stderr, "draw_filled_circle: received NULL renderer\n");
    return;
  }

  for (int y = -RADIUS; y <= RADIUS; y++) {
    int x = (int)sqrtf((float)(RADIUS * RADIUS - y * y));

    if (SDL_RenderDrawLine(renderer, center_x - x, center_y + y, center_x + x,
                           center_y + y) != 0) {
      fprintf(stderr, "draw_filled_circle: SDL_RenderDrawLine failed: %s\n",
              SDL_GetError());
      return;
    }
  }
}

/* Draw an unfilled circle to mark capture moves. */
void draw_unfilled_circle(SDL_Renderer *renderer, int center_x, int center_y) {
  if (!renderer) {
    fprintf(stderr, "draw_unfilled_circle: received NULL renderer\n");
    return;
  }

  const int outer_radius = RADIUS_FOR_CAPTURING;
  const int inner_radius = outer_radius - CAPTURE_RING_THICKNESS;
  if (inner_radius <= 0) {
    return;
  }

  for (int dy = -outer_radius; dy <= outer_radius; dy++) {
    const int outer_x =
        (int)sqrtf((float)(outer_radius * outer_radius - dy * dy));
    const int inner_sq = inner_radius * inner_radius - dy * dy;

    if (inner_sq > 0) {
      const int inner_x = (int)sqrtf((float)inner_sq);
      if (outer_x > inner_x) {
        if (SDL_RenderDrawLine(renderer, center_x - outer_x, center_y + dy,
                               center_x - inner_x - 1, center_y + dy) != 0 ||
            SDL_RenderDrawLine(renderer, center_x + inner_x + 1, center_y + dy,
                               center_x + outer_x, center_y + dy) != 0) {
          fprintf(stderr,
                  "draw_unfilled_circle: SDL_RenderDrawLine failed: %s\n",
                  SDL_GetError());
          return;
        }
      }
    } else if (SDL_RenderDrawLine(renderer, center_x - outer_x, center_y + dy,
                                  center_x + outer_x, center_y + dy) != 0) {
      fprintf(stderr, "draw_unfilled_circle: SDL_RenderDrawLine failed: %s\n",
              SDL_GetError());
      return;
    }
  }
}

bool is_capture_move(const Board *board, int from_row, int from_col, int to_row,
                     int to_col) {
  if (!board || !is_square_inside_board(from_row, from_col) ||
      !is_square_inside_board(to_row, to_col)) {
    return false;
  }

  if (get_piece_at(board, to_row, to_col) != '.') {
    return true;
  }

  return from_col != to_col &&
         en_passant(board, from_row, from_col, from_row, to_col);
}

/* Draw move hints for the selected piece. */
void draw_legal_moves(SDL_Renderer *renderer, const Board *board) {
  if (!renderer || !board || !board->has_selection) {
    return;
  }
  const char moving =
      get_piece_at(board, board->selected_row, board->selected_col);
  if (moving == '.') {
    return;
  }

  const bool is_white_piece = isupper((unsigned char)moving) != 0;
  if (is_white_piece != board->white_turn) {
    return;
  }

  if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) != 0) {
    fprintf(stderr, "draw_legal_moves: failed to set blend mode: %s\n",
            SDL_GetError());
    return;
  }

  const int from_row = board->selected_row;
  const int from_col = board->selected_col;

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      if (!is_legal_move(board, from_row, from_col, row, col) ||
          move_leaves_king_in_check(board, from_row, from_col, row, col)) {
        continue;
      }

      const bool capture = is_capture_move(board, from_row, from_col, row, col);
      SDL_Color color;
      if (capture) {
        color = COLOR_CAPTURE_RING;
      } else {
        color = COLOR_LEGAL_MOVE;
      }

      if (SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b,
                                 color.a) != 0) {
        fprintf(stderr, "draw_legal_moves: failed to set draw color: %s\n",
                SDL_GetError());
        return;
      }

      const int center_x = col * CELL_SIZE + CELL_SIZE / 2;
      const int center_y = row * CELL_SIZE + CELL_SIZE / 2;

      if (capture) {
        draw_unfilled_circle(renderer, center_x, center_y);
      } else {
        draw_filled_circle(renderer, center_x, center_y);
      }
    }
  }
}

/* Simulate a move on a copy and test the moving side's king. */
bool move_leaves_king_in_check(const Board *board, int from_row, int from_col,
                               int to_row, int to_col) {
  if (!board) {
    return false;
  }

  if (!is_square_inside_board(from_row, from_col) ||
      !is_square_inside_board(to_row, to_col)) {
    return false;
  }

  Board copy = *board;
  const char moving = copy.map[from_row][from_col];
  const char target = copy.map[to_row][to_col];
  const bool moving_is_white = isupper((unsigned char)moving) != 0;

  if (is_castling_move(board, from_row, from_col, to_row, to_col)) {
    Board current = *board;
    current.white_turn = moving_is_white;
    if (is_king_in_check(&current)) {
      return true;
    }

    int step;
    if (to_col > from_col) {
      step = 1;
    } else {
      step = -1;
    }

    Board transit = current;
    transit.map[from_row][from_col] = '.';
    transit.map[from_row][from_col + step] = moving;
    if (is_king_in_check(&transit)) {
      return true;
    }

    Board castled = current;
    castled.map[from_row][from_col] = '.';
    castled.map[to_row][to_col] = moving;

    int rook_from_col;
    int rook_to_col;
    if (to_col > from_col) {
      rook_from_col = 7;
      rook_to_col = to_col - 1;
    } else {
      rook_from_col = 0;
      rook_to_col = to_col + 1;
    }
    castled.map[from_row][rook_to_col] = castled.map[from_row][rook_from_col];
    castled.map[from_row][rook_from_col] = '.';
    castled.white_turn = moving_is_white;
    return is_king_in_check(&castled);
  }

  if (target == '.' && from_col != to_col &&
      en_passant(board, from_row, from_col, from_row, to_col)) {
    copy.map[from_row][to_col] = '.';
  }

  copy.map[to_row][to_col] = moving;
  copy.map[from_row][from_col] = '.';
  copy.white_turn = moving_is_white;

  return is_king_in_check(&copy);
}

/* Check whether the side to move is in check. */
bool is_king_in_check(const Board *board) {
  if (!board) {
    return false;
  }
  int king_row = -1;
  int king_col = -1;
  char king;
  if (board->white_turn) {
    king = 'K';
  } else {
    king = 'k';
  }
  if (!find_piece(board, king, &king_row, &king_col)) {
    return false;
  }
  const bool enemy_is_white = !board->white_turn;

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      const char piece = board->map[row][col];
      if (piece == '.') {
        continue;
      }
      const bool piece_is_white = isupper((unsigned char)piece) != 0;
      if (piece_is_white != enemy_is_white) {
        continue;
      }
      if (is_legal_move(board, row, col, king_row, king_col)) {
        return true;
      }
    }
  }
  return false;
}

/* Return true if the side to move has at least one legal move. */
bool has_any_legal_move(const Board *board) {
  if (!board) {
    return false;
  }

  for (int from_row = 0; from_row < BOARD_SIZE; from_row++) {
    for (int from_col = 0; from_col < BOARD_SIZE; from_col++) {
      const char piece = board->map[from_row][from_col];

      if (piece == '.') {
        continue;
      }
      const bool piece_is_white = isupper((unsigned char)piece) != 0;
      if (piece_is_white != board->white_turn) {
        continue;
      }

      for (int to_row = 0; to_row < BOARD_SIZE; to_row++) {
        for (int to_col = 0; to_col < BOARD_SIZE; to_col++) {
          if (is_legal_move(board, from_row, from_col, to_row, to_col) &&
              !move_leaves_king_in_check(board, from_row, from_col, to_row,
                                         to_col)) {
            return true;
          }
        }
      }
    }
  }

  return false;
}

/* Check for a draw by insufficient material. */
bool is_insufficient_material(const Board *board) {
  if (!board) {
    return false;
  }

  int other_pieces = 0;
  int white_minor_count = 0;
  int black_minor_count = 0;

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      const char piece = board->map[row][col];
      switch (piece) {
      case 'K':
      case 'k':
      case '.': {
        break;
      }

      case 'B':
      case 'N': {
        white_minor_count++;
        break;
      }
      case 'b':
      case 'n': {
        black_minor_count++;
        break;
      }

      default: {
        other_pieces++;
        break;
      }
      }
    }
  }

  if (other_pieces > 0) {
    return false;
  }

  if (white_minor_count == 0 && black_minor_count == 0) {
    return true;
  } else if ((white_minor_count == 1 && black_minor_count == 0) ||
             (black_minor_count == 1 && white_minor_count == 0)) {
    return true;
  }

  return false;
}

/* No legal moves and the king is not in check. */
bool is_stalemate(const Board *board) {
  if (!board) {
    return false;
  }

  return !has_any_legal_move(board) && !is_king_in_check(board);
}

/* No legal moves and the king is in check. */
bool is_checkmate(const Board *board) {
  if (!board) {
    return false;
  }
  return !has_any_legal_move(board) && is_king_in_check(board);
}
