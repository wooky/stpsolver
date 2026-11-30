with Stpsolver.Mosaic.Board; use Stpsolver.Mosaic.Board;

package Stpsolver.Mosaic.Argparser is

   Parse_Exception : exception;

   function Parse_Board return Mosaic_Board;

private

   type Parse_Data is abstract tagged null record;

   function Parse
     (Self : in out Parse_Data; C : Character) return Parse_Data'Class
   is abstract;

   type Parse_Width is new Parse_Data with record
      Width : Natural := 0;
   end record;

   type Parse_Height is new Parse_Data with record
      Width  : Natural;
      Height : Natural := 0;
   end record;

   type Parse_Tiles (Width, Height : Natural) is new Parse_Data with record
      The_Board : Mosaic_Board (Width, Height) :=
        (Width, Height, others => <>);
      Y, X      : Positive := 1;
   end record;

   overriding
   function Parse
     (Self : in out Parse_Width; C : Character) return Parse_Data'Class;

   overriding
   function Parse
     (Self : in out Parse_Height; C : Character) return Parse_Data'Class;

   overriding
   function Parse
     (Self : in out Parse_Tiles; C : Character) return Parse_Data'Class;

end Stpsolver.Mosaic.Argparser;
