#ifndef INPUT_H
#define INPUT_H

#include "config.h"
#include <SDL.h>
#include <stdbool.h>

/* Return true when the user wants to quit (window close, 'q' or ESC). */
bool is_quit_event(const SDL_Event event);

/* Return true when the event is a left mouse button press. */
bool is_mouse_left_click(const SDL_Event event);

bool is_mouse_right_click(const SDL_Event event);

/* Clamp a mouse position inside the window bounds. */
void adjust_mouse_position(Vector2i *mouse_position);

/* Return the current mouse position, clamped inside the window bounds. */
Vector2i get_mouse_position(const SDL_Event event);

/* Convert a mouse position (pixels) to board coordinates (row, col). */
void square_from_mouse(Vector2i mouse_position, int *row, int *col);

/* Return true when (row, col) is inside the board. */
bool is_square_inside_board(int row, int col);

#endif
