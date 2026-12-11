#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "gomoku.h"
#include "raylib.h"
#include "ui.h"

typedef struct {
  float origin_x;
  float origin_y;
  float cell_size;
} BoardLayout;

static BoardLayout calc_layout(int width, int height) {
  float pad = 48.0f;
  float max_w = (float)width - pad * 2.0f;
  float max_h = (float)height - pad * 2.0f - 36.0f;
  float span = (max_w < max_h) ? max_w : max_h;
  if (span < 120.0f) span = 120.0f;

  float cell = span / (float)BOARD_SIZE;
  float grid = cell * (float)BOARD_SIZE;

  return (BoardLayout){
    .origin_x = ((float)width - grid) * 0.5f,
    .origin_y = ((float)height - grid) * 0.5f + 16.0f,
    .cell_size = cell
  };
}

static bool pick_cell(BoardLayout layout, Vector2 pos, int *out_row, int *out_col) {
  float fx = (pos.x - layout.origin_x) / layout.cell_size;
  float fy = (pos.y - layout.origin_y) / layout.cell_size;

  int col = (int)floorf(fx);
  int row = (int)floorf(fy);

  if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) return false;

  *out_row = row;
  *out_col = col;
  return true;
}

static void render_board(const Game *game, BoardLayout layout) {
  float ox = roundf(layout.origin_x);
  float oy = roundf(layout.origin_y);
  float grid = roundf(layout.cell_size * (float)BOARD_SIZE);

  for (int i = 0; i <= BOARD_SIZE; i++) {
    float d = roundf((float)i * layout.cell_size);
    DrawLineEx(
      (Vector2){ ox, oy + d },
      (Vector2){ ox + grid, oy + d },
      1.0f,
      DARKGRAY
    );
    DrawLineEx(
      (Vector2){ ox + d, oy },
      (Vector2){ ox + d, oy + grid },
      1.0f,
      DARKGRAY
    );
  }

  float radius = layout.cell_size * 0.38f;
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      Cell cell = game->board[row][col];
      if (cell == CELL_EMPTY) continue;

      Vector2 center = {
        layout.origin_x + ((float)col + 0.5f) * layout.cell_size,
        layout.origin_y + ((float)row + 0.5f) * layout.cell_size
      };
      Color fill = (cell == CELL_BLACK) ? BLACK : RAYWHITE;
      Color stroke = (cell == CELL_BLACK) ? RAYWHITE : BLACK;
      DrawCircleV(center, radius, fill);
      DrawCircleLinesV(center, radius, stroke);
    }
  }
}

void run_visual_ui(void) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(1024, 960, "Gomoku");
  SetTargetFPS(60);
  if (!IsWindowReady()) {
    fprintf(stderr, "Failed to initialize raylib window\n");
    return;
  }

  Game game;
  game_init(&game);

  while (!WindowShouldClose()) {
    BoardLayout layout = calc_layout(GetScreenWidth(), GetScreenHeight());

    if (IsKeyPressed(KEY_R)) game_init(&game);

    if (game.winner == CELL_EMPTY && !is_game_draw(&game) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      int row = -1;
      int col = -1;
      if (pick_cell(layout, GetMousePosition(), &row, &col)) {
        game_place(&game, row, col);
      }
    }

    BeginDrawing();
    ClearBackground((Color){ 214, 178, 124, 255 });
    render_board(&game, layout);

    const char *msg = NULL;
    switch (game.winner) {
      case CELL_BLACK:
        msg = "Black won! Press R to restart.";
        break;
      case CELL_WHITE:
        msg = "White won! Press R to restart.";
        break;
      default:
        if (is_game_draw(&game)) {
          msg = "Draw! Press R to restart.";
        } else {
          msg = (game.current_player == CELL_BLACK) ? "Turn: Black" : "Turn: White";
        }
        break;
    }

    DrawText(msg, 20, 14, 24, BLACK);
    EndDrawing();
  }

  CloseWindow();
}
