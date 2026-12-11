#include <stdio.h>
#include "gomoku.h"
#include "ui.h"

static char cell_symbol(Cell c) {
  switch (c) {
    case CELL_BLACK: return 'X';
    case CELL_WHITE: return 'O';
    default:         return '.';
  }
}

static void draw_board(const Game *game) {
  printf("\n  ");
  for (int col = 0; col < BOARD_SIZE; col++) {
    printf("%3d", col + 1);
  }
  printf("\n");

  for (int row = 0; row < BOARD_SIZE; row++) {
    printf("%2d ", row + 1);
    for (int col = 0; col < BOARD_SIZE; col++) {
      printf(" %c ", cell_symbol(game->board[row][col]));
    }
    printf("\n");
  }
  printf("\n");
}

void run_terminal_ui(void) {
  Game game;
  game_init(&game);

  while (game.winner == CELL_EMPTY && !is_game_draw(&game)) {
    draw_board(&game);
    printf("Player %s (row col): ", game.current_player == CELL_BLACK ? "Black (X)" : "White (O)");

    int row = -1;
    int col = -1;
    if (scanf("%d %d", &row, &col) != 2) {
      int ch;
      while ((ch = getchar()) != '\n' && ch != EOF) {}
      puts("Enter two integers: row col.");
      continue;
    }

    int idx_row = row - 1;
    int idx_col = col - 1;
    if (!game_place(&game, idx_row, idx_col)) {
      printf("Invalid move at (%d, %d).\n", row, col);
    }
  }

  draw_board(&game);
  if (game.winner == CELL_BLACK) {
    puts("Black won the game! Congratulations.");
  } else if (game.winner == CELL_WHITE) {
    puts("White won the game! Congratulations.");
  } else {
    puts("Game ended in a draw.");
  }
}
