#include "board.h"
#include "logger.h"
#include "tile.h"
#include <stdint.h>
#include <stdlib.h>

bool board_init(Board** board, BoardParams params)
{
  uint8_t tile_count = params.width * params.height;
  *board = malloc(sizeof(Board) + tile_count * sizeof(Tile));
  if (!*board)
  {
    LOG_ERROR("Board allocation failure");
    return false;
  }
  for (uint8_t i = 0; i < tile_count; i++)
  {
    tile_init(&(*board)->tiles[i]);
  }
  (*board)->params = params;
  return true;
}

void board_cleanup(Board** board_ptr)
{
  Board *board = *board_ptr;
  if (!board)
  {
    return;
  }
  uint8_t tile_count = board->params.width * board->params.height;
  for (uint8_t i = 0; i < tile_count; i++)
  {
    tile_free(&board->tiles[i]);
  }
  free(board);
}
