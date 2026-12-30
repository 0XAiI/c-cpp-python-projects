#include <SDL.h>
#include <SDL_image.h>
#include <SDL_timer.h>
#include <SDL_ttf.h>
#include <SDL_video.h>

#include <ctype.h>
#include <math.h>
#include <stdio.h>

#include "../include/game.h"

#include "../include/input.h"
#include "../include/rules.h"

static bool sdl_initialized = false;
static bool img_initialized = false;
static bool ttf_initialized = false;

bool load_window_icon(SDL_Window *window, const char *path) {
  if (!window || !path) {
    fprintf(stderr, "load_window_icon: received NULL argument\n");
    return false;
  }

  SDL_Surface *loaded = IMG_Load(path);
  if (!loaded) {
    fprintf(stderr, "load_window_icon: IMG_Load failed for '%s': %s\n", path,
            SDL_GetError());
    return false;
  }

  SDL_Surface *icon =
      SDL_ConvertSurfaceFormat(loaded, SDL_PIXELFORMAT_ARGB8888, 0);
  SDL_FreeSurface(loaded);
  if (!icon) {
    fprintf(stderr, "load_window_icon: SDL_ConvertSurfaceFormat failed: %s\n",
            SDL_GetError());
    return false;
  }

  SDL_SetWindowIcon(window, icon);
  SDL_FreeSurface(icon);
  return true;
}

static bool init_font(TTF_Font **font, const char *path) {
  if (!font) {
    fprintf(stderr, "init_font: received NULL font pointer\n");
    return false;
  }
  if (!path) {
    fprintf(stderr, "init_font: received NULL path\n");
    return false;
  }

  /* Leave a clean state if loading fails. */
  *font = NULL;

  *font = TTF_OpenFont(path, FONT_SIZE);
  if (!*font) {
    fprintf(stderr, "init_font: TTF_OpenFont failed for '%s': %s\n", path,
            TTF_GetError());
    return false;
  }

  return true;
}

bool init_game(Game *game, Board *board) {
  if (!game) {
    fprintf(stderr, "init_game: received NULL game\n");
    return false;
  }
  if (!board) {
    fprintf(stderr, "init_game: received NULL board\n");
    return false;
  }

  *game = (Game){0};
  game->state = GAME_ONGOING;

  /* Prefer X11 and disable framebuffer acceleration on Linux. */
#ifdef __linux
  SDL_SetHint(SDL_HINT_VIDEODRIVER, "x11");
  SDL_SetHint(SDL_HINT_FRAMEBUFFER_ACCELERATION, "0");
#endif

  /* Smooth scaled piece sprites. */
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
    fprintf(stderr, "init_game: SDL_Init failed: %s\n", SDL_GetError());
    return false;
  }
  sdl_initialized = true;

  const int img_init_flags = IMG_INIT_PNG;
  const int img_init_result = IMG_Init(img_init_flags);
  if ((img_init_result & img_init_flags) != img_init_flags) {
    fprintf(stderr, "init_game: IMG_Init failed: %s\n", IMG_GetError());
    goto fail;
  }
  img_initialized = true;

  if (TTF_Init() != 0) {
    fprintf(stderr, "init_game: TTF_Init failed: %s\n", TTF_GetError());
    goto fail;
  }
  ttf_initialized = true;

  if (!init_sound(&game->sound_effects)) {
    fprintf(stderr, "init_game: init_sound failed\n");
    goto fail;
  }

  if (!init_board(board)) {
    fprintf(stderr, "init_game: init_board failed\n");
    goto fail;
  }

  const char *font_path = "assets/fonts/DejaVuSans-Bold.ttf";

  if (!init_font(&game->font, font_path)) {
    fprintf(stderr, "init_game: init_font failed for '%s'\n", font_path);
    goto fail;
  }

  /* Show the window only after loading succeeds. */
  game->window = SDL_CreateWindow(
      WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE);
  if (!game->window) {
    fprintf(stderr, "init_game: SDL_CreateWindow failed: %s\n", SDL_GetError());
    goto fail;
  }

  game->renderer = SDL_CreateRenderer(
      game->window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_SOFTWARE);
  if (!game->renderer) {
    fprintf(stderr, "init_game: SDL_CreateRenderer failed: %s\n",
            SDL_GetError());
    goto fail;
  }

  if (SDL_RenderSetLogicalSize(game->renderer, WINDOW_WIDTH, WINDOW_HEIGHT) !=
      0) {
    fprintf(stderr, "init_game: SDL_RenderSetLogicalSize failed: %s\n",
            SDL_GetError());
    goto fail;
  }

  /* Asset paths are relative to the current working directory. */
  const char *logo_path = "assets/logo/logo.png";
  if (!load_window_icon(game->window, logo_path)) {
    fprintf(stderr, "load_window_icon : failed\n");
    goto fail;
  }

  if (!load_piece_textures(game->renderer, &game->piece_textures)) {
    fprintf(stderr, "init_game: load_piece_textures failed\n");
    goto fail;
  }

  SDL_ShowWindow(game->window);
  return true;

fail:
  free_game(game);
  return false;
}

/* Clear castling rights when a king or rook moves, or a rook is captured. */
static void update_castling_rights(Board *board, char moving_piece,
                                   char captured_piece, int from_row,
                                   int from_col, int to_row, int to_col) {
  if (moving_piece == 'K') {
    board->castling_rights.white_kingside = false;
    board->castling_rights.white_queenside = false;
  } else if (moving_piece == 'k') {
    board->castling_rights.black_kingside = false;
    board->castling_rights.black_queenside = false;
  } else if (moving_piece == 'R') {
    if (from_row == 7 && from_col == 7) {
      board->castling_rights.white_kingside = false;
    } else if (from_row == 7 && from_col == 0) {
      board->castling_rights.white_queenside = false;
    }
  } else if (moving_piece == 'r') {
    if (from_row == 0 && from_col == 7) {
      board->castling_rights.black_kingside = false;
    } else if (from_row == 0 && from_col == 0) {
      board->castling_rights.black_queenside = false;
    }
  }

  if (captured_piece == 'R') {
    if (to_row == 7 && to_col == 7) {
      board->castling_rights.white_kingside = false;
    } else if (to_row == 7 && to_col == 0) {
      board->castling_rights.white_queenside = false;
    }
  } else if (captured_piece == 'r') {
    if (to_row == 0 && to_col == 7) {
      board->castling_rights.black_kingside = false;
    } else if (to_row == 0 && to_col == 0) {
      board->castling_rights.black_queenside = false;
    }
  }
}

static void finish_move(Game *game, Board *board, bool was_capture,
                        bool was_castling, bool was_promotion) {
  if (!game || !board) {
    fprintf(stderr, "finish_move: received NULL game or board\n");
    return;
  }

  board->white_turn = !board->white_turn;
  clear_selection(board);

  if (is_checkmate(board)) {
    game->state = GAME_CHECKMATE;
    play_sound(&game->sound_effects, SOUND_CHECKMATE);
  } else if (is_stalemate(board) || is_insufficient_material(board)) {
    game->state = GAME_DRAW;
    play_sound(&game->sound_effects, SOUND_DRAW);
  } else {
    if (was_promotion) {
      play_sound(&game->sound_effects, SOUND_PROMOTE);
    } else if (was_castling) {
      play_sound(&game->sound_effects, SOUND_CASTLE);
    } else if (was_capture) {
      play_sound(&game->sound_effects, SOUND_CAPTURE);
    } else {
      play_sound(&game->sound_effects, SOUND_MOVE);
    }
    if (is_king_in_check(board)) {
      play_sound(&game->sound_effects, SOUND_CHECK);
    }
  }
}

/* Validate and apply a move from the selected square. */
bool try_move(Game *game, Board *board, int row, int col) {
  if (!game || !board) {
    return false;
  }

  if (!board->has_selection) {
    return false;
  }

  if (!is_square_inside_board(row, col)) {
    return false;
  }

  const char moving_piece =
      get_piece_at(board, board->selected_row, board->selected_col);
  const char target_piece = get_piece_at(board, row, col);
  const bool is_white_piece = isupper((unsigned char)moving_piece) != 0;

  if (is_white_piece != board->white_turn) {
    return false;
  }

  if (is_same_color(moving_piece, target_piece)) {
    return false;
  }

  if (!is_legal_move(board, board->selected_row, board->selected_col, row,
                     col)) {
    return false;
  }

  if (move_leaves_king_in_check(board, board->selected_row, board->selected_col,
                                row, col)) {
    return false;
  }

  const int from_row = board->selected_row;
  const int from_col = board->selected_col;
  const bool is_castling =
      is_castling_move(board, from_row, from_col, row, col);
  const bool is_en_passant =
      target_piece == '.' && from_col != col &&
      en_passant(board, from_row, from_col, from_row, col);

  if (is_en_passant) {
    board->map[from_row][col] = '.';
  }

  reset_en_passant();

  board->map[row][col] = moving_piece;
  board->map[from_row][from_col] = '.';

  if (is_promotion(board, row, col)) {
    update_castling_rights(board, moving_piece, target_piece, from_row,
                           from_col, row, col);
    game->promotion.active = true;
    game->promotion.row = row;
    game->promotion.col = col;
    game->promotion.white = (moving_piece == 'P');
    game->promotion.was_capture = (target_piece != '.');
    clear_selection(board);
    return true;
  }

  if (is_castling) {
    int rook_from_col;
    int rook_to_col;
    if (col > from_col) {
      rook_from_col = 7;
      rook_to_col = col - 1;
    } else {
      rook_from_col = 0;
      rook_to_col = col + 1;
    }
    board->map[from_row][rook_to_col] = board->map[from_row][rook_from_col];
    board->map[from_row][rook_from_col] = '.';
  }

  update_castling_rights(board, moving_piece, target_piece, from_row, from_col,
                         row, col);

  if (tolower((unsigned char)moving_piece) == 'p' && abs(row - from_row) == 2) {
    set_en_passant(row, col);
  }

  finish_move(game, board, is_en_passant || target_piece != '.', is_castling,
              false);
  return true;
}

/* Main event and render loop. */
void run_game(Game *game, Board *board) {
  if (!game) {
    fprintf(stderr, "run_game: received NULL game\n");
    return;
  }
  if (!board) {
    fprintf(stderr, "run_game: received NULL board\n");
    return;
  }

  if (!game->renderer) {
    fprintf(stderr, "run_game: renderer is not initialized\n");
    return;
  }

  bool running = true;

  const Uint64 timer_frequency = SDL_GetPerformanceFrequency();

  double elapsed_time = 0.0;
  Uint64 previous_counter = SDL_GetPerformanceCounter();

  while (running) {
    const Uint64 current_counter = SDL_GetPerformanceCounter();
    const double delta_time =
        (double)(current_counter - previous_counter) / (double)timer_frequency;
    previous_counter = current_counter;

    /* Drain all pending events before drawing the next frame. */
    while (SDL_PollEvent(&game->event)) {
      if (is_quit_event(game->event)) {
        running = false;
        break;
      }

      if (game->state != GAME_ONGOING) {
        continue;
      }

      if (!is_mouse_left_click(game->event)) {
        continue;
      }

      const Vector2i mouse_position = get_mouse_position(game->event);
      if (game->promotion.active) {
        const char choice = promotion_choice_from_mouse(mouse_position);
        if (choice != 0) {
          const bool was_capture = game->promotion.was_capture;
          pawn_promotion(board, game->promotion.row, game->promotion.col,
                         choice);
          game->promotion.active = false;
          finish_move(game, board, was_capture, false, true);
        }
        continue; /* swallow click; don't select/move under the overlay */
      }
      int row = -1;
      int col = -1;
      square_from_mouse(mouse_position, &row, &col);
      if (!try_move(game, board, row, col)) {
        handle_board_events(board, game->event);
      }
    }

    if (!running) {
      break;
    }

    if (SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255) != 0 ||
        SDL_RenderClear(game->renderer) != 0) {
      fprintf(stderr, "run_game: clearing the renderer failed: %s\n",
              SDL_GetError());
      break;
    }

    draw_board(game->renderer, board, is_king_in_check(board));
    draw_board_coordinates(game->renderer, game->font);
    draw_pieces(game->renderer, &game->piece_textures, board);
    draw_legal_moves(game->renderer, board);
    if (game->promotion.active) {
      draw_promotion_prompt(game->renderer, &game->piece_textures,
                            game->promotion.white);
    }

    if (game->state != GAME_ONGOING) {
      elapsed_time += delta_time;
      if (fabs(elapsed_time) > EXIT_AFTER) {
        running = false;
      }
    }
    SDL_RenderPresent(game->renderer);
  }
}

void free_game(Game *game) {
  if (!game) {
    return;
  }

  free_board_font(&game->font);

  /* Destroy textures before the renderer. */
  free_piece_textures(&game->piece_textures);
  free_sound(&game->sound_effects);

  if (game->renderer) {
    SDL_DestroyRenderer(game->renderer);
    game->renderer = NULL;
  }

  if (game->window) {
    SDL_DestroyWindow(game->window);
    game->window = NULL;
  }

  if (ttf_initialized) {
    TTF_Quit();
    ttf_initialized = false;
  }

  if (img_initialized) {
    IMG_Quit();
    img_initialized = false;
  }

  if (sdl_initialized) {
    SDL_Quit();
    sdl_initialized = false;
  }
}
