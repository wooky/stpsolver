with Stpsolver.Mosaic.Tile; use Stpsolver.Mosaic.Tile;

package Stpsolver.Mosaic.Board is

   type Tile_Array is
     array (Positive range <>, Positive range <>) of Mosaic_Tile;

   type Mosaic_Board
     (Width  : Positive;
      Height : Positive)
   is record
      Tiles                     : Tile_Array (1 .. Height, 1 .. Width);
      Incomplete_Numbered_Tiles : Natural := 0;
   end record;

end Stpsolver.Mosaic.Board;
