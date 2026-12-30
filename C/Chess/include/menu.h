#ifndef MENU_H
#define MENU_H

#include <SDL.h>
#include <SDL_ttf.h>

#include <stdbool.h>

typedef enum {
  MENU_OPTION_PLAY,
  MENU_OPTION_SETTINGS,
  MENU_OPTION_RESUME,
  MENU_OPTION_RESTART,
  MENU_OPTION_QUIT
} MenuOption;

typedef struct {
  const char *text;
  const char *path;
  bool is_enabled;
  bool is_selected;
  SDL_Rect rect;
  TTF_Font *font;
} Button;

typedef struct {
  Button *button;
  MenuOption options;
} Menu;

bool menu_init(Menu *menu);

void menu_update(Menu *menu);
void menu_draw(const Menu *menu);
void menu_handle_event(Menu *menu, SDL_Event *event);
void menu_destroy(Menu *menu);

#endif
