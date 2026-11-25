#include "argparser.h"

int main(int argc, char** argv)
{
  Board *board = argparser_create_board(argc, argv);
  if (!board)
  {
    return 1;
  }

// cleanup_board:
  board_free(board);
  return 0;
}
