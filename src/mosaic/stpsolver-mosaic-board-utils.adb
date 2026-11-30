package body Stpsolver.Mosaic.Board.Utils is

   function "<" (Left, Right : Board_Coord) return Boolean is
   begin
      return (Left.Y < Right.Y) or (Left.Y = Right.Y and Left.X < Right.X);
   end "<";

   function Get_Neighbors_By_Mark
     (Self : Mosaic_Board; Tile_Coord : Board_Coord) return Neighbors_By_Mark
   is
      Neighbors : Neighbors_By_Mark;
      CY        : Positive renames Tile_Coord.Y;
      CX        : Positive renames Tile_Coord.X;
   begin
      for Y in Positive'Max (CY - 1, 1) .. Positive'Min (CY + 1, Self.Height)
      loop
         for X in Positive'Max (CX - 1, 1) .. Positive'Min (CX + 1, Self.Width)
         loop
            Neighbors (Self.Tiles (Y, X).Mark).Insert (Board_Coord'(Y, X));
         end loop;
      end loop;
      return Neighbors;
   end Get_Neighbors_By_Mark;

   function Get_Numeric_Neighbors
     (Self : Mosaic_Board; Tile_Coord : Board_Coord) return Tile_Neighbors.Set
   is
      Neighbors : Tile_Neighbors.Set (9);
      CY        : Positive renames Tile_Coord.Y;
      CX        : Positive renames Tile_Coord.X;
   begin
      for Y in Positive'Max (CY - 1, 1) .. Positive'Min (CY + 1, Self.Height)
      loop
         for X in Positive'Max (CX - 1, 1) .. Positive'Min (CX + 1, Self.Width)
         loop
            if Self.Tiles (Y, X).Tile_Type = Numbered_Tile then
               Neighbors.Insert (Board_Coord'(Y, X));
            end if;
         end loop;
      end loop;
      return Neighbors;
   end Get_Numeric_Neighbors;

end Stpsolver.Mosaic.Board.Utils;
