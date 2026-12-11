#include <stdio.h>
#include <string.h>
#include "ui.h"


int main(int argc, char **argv) {
  if (argc > 1) {
    if (strcmp(argv[1], "--term") == 0 || strcmp(argv[1], "-t") == 0) {
      run_terminal_ui();
      return 0;
    }
    if (strcmp(argv[1], "--visual") == 0 || strcmp(argv[1], "-v") == 0) {
      run_visual_ui();
      return 0;
    }
    if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
      puts( "Usage:\n"
          "Options:\n"
          "   -h | --help   Print usage information and exit.\n"
          "   -t | --term   Start new terminal game.\n"
          "   -v | --visual Start new visual game."
          );
      return 0;
    }
    fprintf(stderr, "Unknown option: '%s'\n", argv[1]);
    return 1;
  }

  int choice = 0;
  printf("Select mode:\n1. Terminal\n2. Visual\n> ");
  if (scanf("%d", &choice) != 1) {
    return 1;
  }

  if (choice == 1) {
    run_terminal_ui();
  } else if (choice == 2) {
    run_visual_ui();
  }

  return 0;
}
