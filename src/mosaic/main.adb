with Stpsolver.Mosaic.Argparser; use Stpsolver.Mosaic.Argparser;
with Stpsolver.Mosaic.Board;     use Stpsolver.Mosaic.Board;
with Stpsolver.Mosaic.Solver;    use Stpsolver.Mosaic.Solver;
with Stpsolver.Mosaic.Tile;      use Stpsolver.Mosaic.Tile;
with Ada.Text_IO;                use Ada.Text_IO;

procedure Main is
   The_Board : Mosaic_Board := Parse_Board;
begin
   Solve_Board (The_Board);
   for Y in The_Board.Tiles'Range (1) loop
      for X in The_Board.Tiles'Range (2) loop
         case The_Board.Tiles (Y, X).Mark is
            when Black  =>
               Put ("■");

            when White  =>
               Put ("□");

            when others =>
               Put ("▣");
         end case;
      end loop;
      Put_Line ("");
   end loop;
   if The_Board.Incomplete_Numbered_Tiles /= 0 then
      Put_Line
        ("Unable to find solution to board, missing"
         & The_Board.Incomplete_Numbered_Tiles'Image
         & " tile(s)");
   end if;
end Main;
