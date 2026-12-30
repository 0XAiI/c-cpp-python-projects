#include <stdio.h>
#include <stdlib.h>

#include "../include/game.h"

int main(void) {
  Game game = {0};
  Board board = {0};

  if (!init_game(&game, &board)) {
    fprintf(stderr, "main: game initialization failed\n");
    return EXIT_FAILURE;
  }

  run_game(&game, &board);
  free_game(&game);

  return EXIT_SUCCESS;
}
