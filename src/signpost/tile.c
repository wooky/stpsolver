#include "tile.h"
#include "logger.h"

void tile_init(Tile* tile)
{
  tile->number = 0;
  tile->pointing_to_idxs = NULL;
  tile->pointed_by_idxs = NULL;
}

bool tile_init_ptrs(Tile* tile, uint8_t pointing_to_count, uint8_t pointed_by_count)
{
  if (pointing_to_count != 0)
  {
    tile->pointing_to_idxs = malloc(pointing_to_count * sizeof(tile->pointing_to_idxs));
    if (!tile->pointing_to_idxs)
    {
      LOG_ERROR("Tile pointing to allocation failure");
      return false;
    }
  }
  if (pointed_by_count != 0)
  {
    tile->pointed_by_idxs = malloc(pointed_by_count * sizeof(tile->pointed_by_idxs));
    if (!tile->pointed_by_idxs)
    {
      LOG_ERROR("Tile pointer allocation failure");
      return false;
    }
  }
  return true;
}

void tile_free(Tile* tile)
{
  free(tile->pointing_to_idxs);
  free(tile->pointed_by_idxs);
}