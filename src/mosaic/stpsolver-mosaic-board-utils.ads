with Ada.Containers.Bounded_Ordered_Sets;

package Stpsolver.Mosaic.Board.Utils is

   type Board_Coord is record
      Y, X : Positive;
   end record;

   function "<" (Left, Right : Board_Coord) return Boolean;

   package Tile_Neighbors is new
     Ada.Containers.Bounded_Ordered_Sets (Element_Type => Board_Coord);

   type Neighbors_By_Mark is array (Tile_Mark) of Tile_Neighbors.Set (9);
   function Get_Neighbors_By_Mark
     (Self : Mosaic_Board; Tile_Coord : Board_Coord) return Neighbors_By_Mark;

   function Get_Numeric_Neighbors
     (Self : Mosaic_Board; Tile_Coord : Board_Coord) return Tile_Neighbors.Set;

end Stpsolver.Mosaic.Board.Utils;
