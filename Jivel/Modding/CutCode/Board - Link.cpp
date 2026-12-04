
#include <iostream>
#include <cstdlib>
#include "../../Program/Board/Board.h"


//Very old code, most functions were reworked. Still might salvage some pieces from here.
/*


//Functions used for linkBoard

//I was copy pasting these waaaay too much.
	//Ordered as called in code, so each assumes the previous was called. 



//Let's try that annoying board link.
	//Needs to cover all 9 wall types.
void link(std::vector<Tile> allTiles, int l, int h) {



};

//Yes, this is it. 
	//Having to put a command as an input looked really wrong, and you're already inputting the x,y
public Board newLinkedBoard(int x, int y) {
	b = initializeBoard(x, y);
	return link(x, y, b);
};


//If you already have the Tile, you could just do Tile.wallType = wall;
	//Having this work off coords makes it a tiny bit useful.
public changeWallType(int x, int y, int wall, Board b) {
	Tile a = getTile(x, y, b);
	a.wallType = wall;
};

//Check for valid inputs.
void rectangleHangleErrors(int lr, int hr, int x, int y, int l, int h Board b) {
	//Basic check for negative numbers.
	if (lengthRect <= 0 || heightRec <= 0) { throw std::invalid_argument("Error. Negative numbers in rectangle length or height.") };
	if (l <= 0 || h <= 0) { throw std::invalid_argument("Error. Board has no defined length or height.") };
	if (int x < 0 || int y < 0) { throw std::invalid_argument("Error. Input negative numbers for x or y.") };

	//Makes sure Board has all the tiles needed.
	if (b.allTiles.size() == 0) { throw std::invalid_argument("Error. Board has no tiles.") };
	if (b.allTiles.size() < l * h) { throw std::invalid_argument("Error. Board has less tiles than its dimensions.") };

	//Makes sure rectangle size plus starting location isn't bigger than the board.
	if ( (l < lr + x) || (h < hr + y) ) { throw std::invalid_argument("Error. Rectange does not fit within board dimensions.") };
};

//Handles the unique case of at least one dimension being 1.
Board 1dRectangle(int lr, int hr, int x, int y, int l, int h, int location, Board b) {
	Tile a = b.allTiles.at(location);

	//Mostly just an edge case to ensure at least one side is larger than 1.
	if (lr && hr == 1) {
		return b;
	}

	int nextLine = down;
	int finalLine = 
	int stop = location + x;
	Tile c; 
	Tile d; 


	if (lr == 1) {
		int down = location + l;
		Tile c = b.allTiles.at(down);
		linkS(a, c);
									//Overshoots by 1; would be fixed by having hr start at 0 instead of 1, but that's counterintuitive to input.
		int finalLine = ( l * (y + hr - 1) + x );
		while (location != finalLine) {
			a = c;
			location += l;
			down += l;
			c = b.allTiles.at(down);
		};
	};

	if (hr == 1) {
		Tile d = b.allTiles.at(location + 1);

		int stop = location + lr;
	};


	location += 1;
	down += 1;

	while (location != stop) {
		

	}






	if (lr == 1) {
		a.wallType = 0;
		linkEast(a, d);
		linkSouth(a, c);
		linkSouthEast(a, e);

		location +

		while (location < )

	}

};

//Input the rectangle length, height, then the x,y coords of the top left corner.
createRectangle(int lengthRect, int heightRect, int x, int y, Board b) {
	
	//We're going to use these alot, and needing to call a command each time would be annoying.
	int l = b.Length; 
	int h = b.Height;

	//Separated to make the function easier to read.
	rectangleHandleErrors(lengthRect, heightRect, x, y, l, h, b);

	//Moving down a y value means adding the entire length of the row.
	//x is then the displacement fromt the start of the row.
	int location = (y * l) + x;

	//Special case for at least one dimension being 1.
	if (lengthRect == 1 || heightRect == 1) {
		return 1dRectangle(lengthRect, heightRect, x, y, l, h, location, b)
	}

	//Add an entire length to get exactly below your current location.
	int down = location + l;
	//We'll be modifying down alot; nextLine stores the initial value.
	int nextLine = down;
	//Unlike our x,y coordinates, length and height input start at 1 instead of 0.
	//So all numbers are off by 1
	int stop = location + lengthRect - 1;
	int finalLine = (l * (y + heightRect - 1) + x);
	Tile a = linkCornerNW(location, down);
	location += 1;
	down += 1;

	while (location != stop) {
		a = linkWallN(a, location, down);
		location += 1;
		down += 1;
	};
	a = linkCornerNE(a);

	while (nextLine != finalLine) {
		location = nextLine;
		down = nextLine + l;
		nextLine = down;


	}
		while ();

};
*/
