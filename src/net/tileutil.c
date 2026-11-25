#include "tileutil.h"

bool tile_is_leaf(Tile *tile)
{
  return
    tile->shape_directions == DIRECTION_EAST ||
    tile->shape_directions == DIRECTION_NORTH ||
    tile->shape_directions == DIRECTION_WEST ||
    tile->shape_directions == DIRECTION_SOUTH;
}
