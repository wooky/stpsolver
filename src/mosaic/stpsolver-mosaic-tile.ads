package Stpsolver.Mosaic.Tile is

   type Tile_Mark is (Unmarked, Black, White);

   type Tile_Kind is (Blank_Tile, Numbered_Tile);

   type Tile_Quantity is range 0 .. 9;

   type Mosaic_Tile (Tile_Type : Tile_Kind := Blank_Tile) is record
      Mark : Tile_Mark := Unmarked;
      case Tile_Type is
         when Blank_Tile =>
            null;

         when Numbered_Tile =>
            Quantity  : Tile_Quantity;
            Completed : Boolean := False;
      end case;
   end record;

end Stpsolver.Mosaic.Tile;
