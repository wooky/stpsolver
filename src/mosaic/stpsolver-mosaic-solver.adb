with Ada.Containers;               use Ada.Containers;
with Ada.Containers.Doubly_Linked_Lists;
with Stpsolver.Mosaic.Board.Utils; use Stpsolver.Mosaic.Board.Utils;
with Stpsolver.Mosaic.Tile;        use Stpsolver.Mosaic.Tile;

package body Stpsolver.Mosaic.Solver is

   package Tile_Queues is new
     Ada.Containers.Doubly_Linked_Lists (Element_Type => Board_Coord);

   function Mark_Tiles_And_Notify_Neighbors
     (The_Board   : in out Mosaic_Board;
      Tile_Coords : Tile_Neighbors.Set;
      New_Mark    : Tile_Mark) return Tile_Neighbors.Set
   is
      Neighbors_To_Notify : Tile_Neighbors.Set (25);
   begin
      for C of Tile_Coords loop
         The_Board.Tiles (C.Y, C.X).Mark := New_Mark;
         Neighbors_To_Notify.Union (Get_Numeric_Neighbors (The_Board, C));
      end loop;
      The_Board.Incomplete_Numbered_Tiles :=
        The_Board.Incomplete_Numbered_Tiles - 1;
      return Neighbors_To_Notify;
   end Mark_Tiles_And_Notify_Neighbors;

   function Process_Tile
     (The_Board : in out Mosaic_Board; Tile_Coord : Board_Coord)
      return Tile_Neighbors.Set
   is
      The_Tile : Mosaic_Tile renames
        The_Board.Tiles (Tile_Coord.Y, Tile_Coord.X);
      Qty      : constant Count_Type := Count_Type (The_Tile.Quantity);
   begin
      if The_Tile.Completed then
         return Tile_Neighbors.Empty_Set;
      end if;
      declare
         Neighbors          : constant Neighbors_By_Mark :=
           Get_Neighbors_By_Mark (The_Board, Tile_Coord);
         Remaining_Tile_Qty : constant Count_Type :=
           Qty - Neighbors (Black).Length;
      begin
         if Remaining_Tile_Qty = 0 then
            The_Tile.Completed := True;
            return
              Mark_Tiles_And_Notify_Neighbors
                (The_Board, Neighbors (Unmarked), White);
         elsif Remaining_Tile_Qty = Neighbors (Unmarked).Length then
            The_Tile.Completed := True;
            return
              Mark_Tiles_And_Notify_Neighbors
                (The_Board, Neighbors (Unmarked), Black);
         end if;
         return Tile_Neighbors.Empty_Set;
      end;
   end Process_Tile;

   procedure Solve_Board (The_Board : in out Mosaic_Board) is
      Tile_Queue : Tile_Queues.List;
   begin
      for Y in The_Board.Tiles'Range (1) loop
         for X in The_Board.Tiles'Range (2) loop
            if The_Board.Tiles (Y, X).Tile_Type = Numbered_Tile then
               Tile_Queue.Append ((Y, X));
            end if;
         end loop;
      end loop;

      while not Tile_Queue.Is_Empty loop
         declare
            Tile_Coord : constant Board_Coord := Tile_Queue.First_Element;
         begin
            Tile_Queue.Delete_First;
            for C of Process_Tile (The_Board, Tile_Coord) loop
               Tile_Queue.Append (C);
            end loop;
         end;
      end loop;
   end Solve_Board;

end Stpsolver.Mosaic.Solver;
