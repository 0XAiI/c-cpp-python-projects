#include <SDL_events.h>
#include <SDL_keycode.h>
#include <SDL_mouse.h>

#include <stdio.h>

#include "../include/input.h"


bool is_quit_event(const SDL_Event event) {
  if (event.type == SDL_QUIT) {
    return true;
  }

  if (event.type == SDL_KEYDOWN) {
    return event.key.keysym.sym == SDLK_q ||
           event.key.keysym.sym == SDLK_ESCAPE;
  }

  return false;
}

bool is_mouse_left_click(const SDL_Event event) {
  return event.type == SDL_MOUSEBUTTONDOWN &&
         event.button.button == SDL_BUTTON_LEFT;
}

bool is_mouse_right_click(const SDL_Event event) {
  return event.type == SDL_MOUSEBUTTONDOWN &&
         event.button.button == SDL_BUTTON_RIGHT;
}

void adjust_mouse_position(Vector2i *mouse_position) {
  if (!mouse_position) {
    fprintf(stderr, "adjust_mouse_position: received NULL pointer\n");
    return;
  }

  /* Keep the position inside the window. */
  if (mouse_position->x < 0) {
    mouse_position->x = 0;
  } else if (mouse_position->x >= WINDOW_WIDTH) {
    mouse_position->x = WINDOW_WIDTH - 1;
  }

  if (mouse_position->y < 0) {
    mouse_position->y = 0;
  } else if (mouse_position->y >= WINDOW_HEIGHT) {
    mouse_position->y = WINDOW_HEIGHT - 1;
  }
}

/* Read the mouse position from the matching event fields. */
Vector2i get_mouse_position(const SDL_Event event) {
  Vector2i mouse_position = {0, 0};

  if (event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) {
    mouse_position.x = event.button.x;
    mouse_position.y = event.button.y;
  } else if (event.type == SDL_MOUSEMOTION) {
    mouse_position.x = event.motion.x;
    mouse_position.y = event.motion.y;
  }

  adjust_mouse_position(&mouse_position);
  return mouse_position;
}

/* Convert pixel coordinates to board row and column. */
void square_from_mouse(Vector2i mouse_position, int *row, int *col) {
  if (!row || !col) {
    fprintf(stderr, "square_from_mouse: received NULL row or col pointer\n");
    return;
  }

  adjust_mouse_position(&mouse_position);
  *row = mouse_position.y / CELL_SIZE;
  *col = mouse_position.x / CELL_SIZE;
}

bool is_square_inside_board(int row, int col) {
  const bool row_inside = (row >= 0) && (row < BOARD_SIZE);
  const bool col_inside = (col >= 0) && (col < BOARD_SIZE);
  return row_inside && col_inside;
}
