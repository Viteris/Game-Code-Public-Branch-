#include <iostream>
#include "Board.h"

#ifndef linkBoard
#define

//All commands link a board into specified x and y values.
//Default shape is rectangle.
//Default order is rows, starting at NW corner
	//If you don't like the defaults, make your own version. 
		


//Links an already existing board.
	//Will throw error if size is too small.
void link(int length, int height, Board b);


//Assumes board hasn't been made.
Board newLinkedBoard(int length, int height);


//Lets you remove certain tiles, to make custom shapes.	
	//Doesn't actually... remove the tile. 
	//Just turns every connection, to and from it, into Out of Bounds.
		//Updates its own wall type to Out of Bounds. 
void unlinkTile(int x, int y);


//Here to remind you that if you made a custom shape, the wall types didn't adapt.
	//Didn't want to handle wallType of custom corridors... that's 2^8 possible combinations. 
changeWallType(int x, int y, int wall, Board b);				//256. Yea you do you. Wall types past 9 are safe. Write your own system. 


//Creates a rectangle within an existing board. 
	//Needs the intended length and height, 
	//x and y coords of the rectangle's NW corner.
		//WARNING: Board must know Length and Height.
createRect(int legthRect, int heightRect, int x, int y, Board b);



//Moved getTile to Board.h.
//Seemed useful enough to call outside of linking the board, despite assuming LinkBoard ordering.




#endif