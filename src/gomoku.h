#ifndef GOMOKU_H
#define GOMOKU_H

#include <stdbool.h>

#define BOARD_SIZE 15

typedef enum {
  CELL_EMPTY = 0,
  CELL_WHITE = 1,
  CELL_BLACK = 2
} Cell;

typedef struct {
  Cell board[BOARD_SIZE][BOARD_SIZE];
  Cell current_player;
  Cell winner;
  int moves_played;
} Game;

void game_init(Game *game);
bool game_place(Game *game, int row, int col);
Cell check_winner(const Game *game, int last_row, int last_col);
bool is_game_draw(const Game *game);

#endif
