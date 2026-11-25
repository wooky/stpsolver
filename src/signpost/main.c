#include "argparser.h"
#include "solver.h"

int main(int argc, char** argv)
{
  __attribute__((cleanup(board_cleanup))) Board *board = argparser_create_board(argc, argv);
  if (!board)
  {
    return 1;
  }
  if (!solver_solve_board(board))
  {
    return 1;
  }

  return 0;
}
