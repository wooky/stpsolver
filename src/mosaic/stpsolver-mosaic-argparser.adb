with Stpsolver.Mosaic.Tile; use Stpsolver.Mosaic.Tile;
with Ada.Command_Line;      use Ada.Command_Line;
with Ada.Containers.Indefinite_Holders;

package body Stpsolver.Mosaic.Argparser is

   procedure Increment_Insertion_Index
     (Self : in out Parse_Tiles; Qty : Positive)
   is
      Delta_Y : constant Natural := Qty / Self.Width;
   begin
      Self.Y := Self.Y + Delta_Y;
      Self.X := Self.X + Qty - (Delta_Y * Self.Width);
      if Self.X > Self.Width then
         Self.X := Self.X - Self.Width;
         Self.Y := Self.Y + 1;
      end if;
   end Increment_Insertion_Index;

   package Parse_Data_Holders is new
     Ada.Containers.Indefinite_Holders (Parse_Data'Class);

   function Parse_Board return Mosaic_Board is
      Data : Parse_Data_Holders.Holder :=
        Parse_Data_Holders.To_Holder (Parse_Width'(others => <>));
   begin
      if Argument_Count /= 1 then
         raise Parse_Exception with "Usage: " & Command_Name & " <game ID>";
      end if;

      for C of Argument (1) loop
         declare
            Next : constant Parse_Data'Class := Data.Reference.Parse (C);
         begin
            Data.Replace_Element (Next);
         end;
      end loop;

      if Data.Element not in Parse_Tiles'Class then
         raise Parse_Exception with "Unexpected end of data";
      end if;

      declare
         Final_Data : Parse_Tiles renames
           Parse_Tiles (Data.Reference.Element.all);
      begin
         if Final_Data.Y <= Final_Data.Height then
            raise Parse_Exception with "Unexpected end of tile data";
         elsif Final_Data.Y > Final_Data.Height + 1
           or (Final_Data.Y = Final_Data.Height + 1 and Final_Data.X > 1)
         then
            raise Parse_Exception with "Too much tile data provided";
         end if;
         return Final_Data.The_Board;
      end;
   end Parse_Board;

   overriding
   function Parse
     (Self : in out Parse_Width; C : Character) return Parse_Data'Class is
   begin
      case C is
         when '0' .. '9' =>
            Self.Width :=
              (Self.Width * 10) + (Character'Pos (C) - Character'Pos ('0'));
            return Self;

         when 'x'        =>
            if Self.Width < 3 then
               raise Parse_Exception with "Width must be at least 3";
            end if;
            return Parse_Height'(Self.Width, others => <>);

         when others     =>
            raise Parse_Exception with "Invalid width";
      end case;
   end Parse;

   overriding
   function Parse
     (Self : in out Parse_Height; C : Character) return Parse_Data'Class is
   begin
      case C is
         when '0' .. '9' =>
            Self.Height :=
              (Self.Height * 10) + (Character'Pos (C) - Character'Pos ('0'));
            return Self;

         when ':'        =>
            if Self.Height < 3 then
               raise Parse_Exception with "Height must be at least 3";
            end if;
            return Parse_Tiles'(Self.Width, Self.Height, others => <>);

         when others     =>
            raise Parse_Exception with "Invalid height";
      end case;
   end Parse;

   overriding
   function Parse
     (Self : in out Parse_Tiles; C : Character) return Parse_Data'Class is
   begin
      case C is
         when '0' .. '9' =>
            Self.The_Board.Tiles (Self.Y, Self.X) :=
              (Tile_Type => Numbered_Tile,
               Quantity  =>
                 Tile_Quantity'(Character'Pos (C) - Character'Pos ('0')),
               others    => <>);
            Self.The_Board.Incomplete_Numbered_Tiles :=
              Self.The_Board.Incomplete_Numbered_Tiles + 1;
            Self.Increment_Insertion_Index (1);

         when 'a' .. 'z' =>
            Self.Increment_Insertion_Index
              (Character'Pos (C) - Character'Pos ('a') + 1);

         when others     =>
            raise Parse_Exception with "Invalid tile data";
      end case;
      return Self;
   end Parse;

end Stpsolver.Mosaic.Argparser;
