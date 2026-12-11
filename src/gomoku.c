#include "gomoku.h"

void game_init(Game *game) {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            game->board[r][c] = CELL_EMPTY;
        }
    }
    game->current_player = CELL_BLACK;
    game->winner = CELL_EMPTY;
    game->moves_played = 0;
}

static int count_direction(const Game *game, int row, int col, int dr, int dc, Cell player) {
    int count = 0;
    int r = row + dr;
    int c = col + dc;

    while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE && game->board[r][c] == player) {
        count++;
        r += dr;
        c += dc;
    }

    return count;
}

Cell check_winner(const Game *game, int last_row, int last_col) {
    if (last_row < 0 || last_row >= BOARD_SIZE || last_col < 0 || last_col >= BOARD_SIZE) {
        return CELL_EMPTY;
    }

    Cell player = game->board[last_row][last_col];
    if (player == CELL_EMPTY) {
        return CELL_EMPTY;
    }

    const int dirs[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 4; i++) {
        int dr = dirs[i][0];
        int dc = dirs[i][1];
        int total = 1
            + count_direction(game, last_row, last_col, dr, dc, player)
            + count_direction(game, last_row, last_col, -dr, -dc, player);

        if (total >= 5) {
            return player;
        }
    }

    return CELL_EMPTY;
}

bool is_game_draw(const Game *game) {
    return game->winner == CELL_EMPTY && game->moves_played >= BOARD_SIZE * BOARD_SIZE;
}

bool game_place(Game *game, int row, int col) {
    if (game->winner != CELL_EMPTY || is_game_draw(game)) {
        return false;
    }
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }
    if (game->board[row][col] != CELL_EMPTY) {
        return false;
    }

    game->board[row][col] = game->current_player;
    game->moves_played++;

    Cell win = check_winner(game, row, col);
    if (win != CELL_EMPTY) {
        game->winner = win;
    } else if (!is_game_draw(game)) {
        game->current_player = (game->current_player == CELL_BLACK) ? CELL_WHITE : CELL_BLACK;
    }

    return true;
}
