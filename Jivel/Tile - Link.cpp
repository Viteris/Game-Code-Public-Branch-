
#include "Tile.h"
#include <iostream>




		/*LINK BOARD
All commands related to Link Board.
There's a lot here.
All building up to the public function Link
		 */


//Link two Tiles by index and pointer
void Tile::linkDir(Tile a, const int dir, Tile c) {
	switch (dir) {
		case 1:
			a.North = c.index;
			c.South = a.index;
		case 2:
			a.NorthEast = c.index;
			c.SouthWest = a.index;
		case 3:
			a.East = c.index;
			c.West = a.index;
		case 4:
			a.SouthEast = c.index;
			c.NorthWest = a.index;
		case 5:
			a.South = c.index;
			c.North = a.index;
		case 6:
			a.SouthWest = c.index;
			c.NorthEast = a.index;
		case 7:
			a.West = c.index;
			c.East = a.index;
		case 8:
			a.NorthWest = c.index;
			c.SouthEast = a.index;

		default: throw std::invalid_argument("Error: linkDir was out of bounds.");
	}
};

//I already had access to the directions, so I thought, 'Why not set both directions at the same time!'
//Which exploded into 'Why not link everything I can based on what the current Tile knows'.
//...Now the entire function is linked almost exclusively by connecting the SouthEast corner to the grid.

//Mostly only used in the first row
void Tile::linkEast(const Tile &a, Tile c) {

	//Tile and East
	linkDir(a, 3, c);
	c.x = a.x + 1;
	c.y = a.y;
}

//Links North, Northeast, South, Southwest
void Tile::linkSouth(const Tile &a, Tile c, const std::vector<Tile> &allTiles) {

	//Tile and South
	linkDir(a, 5, c);
	Tile d = getE(a, allTiles);
	//Tile and SouthWest
	linkDir(d, 6, c);

	c.x = a.x;
	c.y = a.y + 1;
};

//The only linking function called after the first row.
//
 void Tile::linkSouthEast(const Tile &a, Tile c, const std::vector<Tile> &allTiles) {

 	//Tile and Southeast
	linkDir(a, 4, c);
	Tile d = getS(a, allTiles);
 	//South and SouthEast
	linkDir(d, 3, c);
	d = getE(a, allTiles);
 	//East and SouthEast
	linkDir(d, 6, c);

	c.x = a.x + 1;
	c.y = a.y + 1;

 	//We never link East here, because we always assume East was linked by the above branch.
 		//East & SouthEast is linking future Tile a's East.
};

//Easy way to deal with copy/paste for wall generation, and remind which wall type goes to where.
void Tile::cornerNW(const int position, const int down, const std::vector<Tile>& allTiles) {
	Tile a = allTiles.at(position);
	Tile c = allTiles.at(down);
	Tile d = allTiles.at(position + 1);
	//The progenitor of the x/y calculations
	a.x = 1;
	a.y = 1;

	linkEast(a, d);
	linkSouth(a, c, allTiles);
	c = allTiles.at(down + 1);
	linkSouthEast(a, c, allTiles);

	a.wallType = 0;
	a.North = 0;
	a.NorthEast = 0;
	a.SouthWest = 0;
	a.West = 0;
	a.NorthWest = 0;


	//After all this, we've linked right, bottom, and bottom right together.
	//From now on, we can assume every tile knows its NE, N, NW, W, SW, x, and y.
		//(by the time we arrive at it.)
		//(if we keep up the pattern.)
	//So we only need to extend the links to E and SE, and connect those into the linked map.
};

void Tile::wallN(const int position, const int down, const std::vector<Tile>& allTiles) {
	Tile a = allTiles.at(position);
	Tile c = allTiles.at(position + 1);
	//East
	linkDir(a, 3, c);

	//Odd situation where the first loop knows South before East
	Tile d = allTiles.at(down);
	//Northeast
	linkDir(d, 2, c);

	c = allTiles.at(down + 1);
	linkSouthEast(a, c, allTiles);

	a.wallType = 1;
	a.North = 0;
	a.NorthEast = 0;
	a.NorthWest = 0;
};

//Nothing left to initialize, wow...
 void Tile::cornerNE(Tile a) {
	a.wallType = 2;
 	a.North = 0;
 	a.NorthEast = 0;
 	a.East = 0;
 	a.SouthEast = 0;
 	a.NorthWest = 0;
}

 void Tile::wallW(const int position, const int down, const std::vector<Tile>& allTiles) {

 	Tile a = allTiles.at(position);
	//No longer need to link E, only S and SE are left...
	//And S only needs to be done at the start of a row.

	Tile c = allTiles.at(down);
	linkSouth(a, c, allTiles);
	c = allTiles.at(down + 1);
	linkSouthEast(a, c, allTiles);

	a.wallType = 3;
 	a.SouthWest = 0;
 	a.West = 0;
 	a.NorthWest = 0;
 };

void Tile::center(const int position, const int down, const std::vector<Tile>& allTiles) {
	Tile a = allTiles.at(position);
	const Tile c = allTiles.at(down + 1);
	linkSouthEast(a, c, allTiles);
	a.wallType = 4;
};

//Mostly just here for form's sake.
void Tile::wallE(Tile a) {
	a.wallType = 5;
	a.NorthEast = 0;
	a.East = 0;
	a.SouthEast = 0;
};

//Already linked from above loop.
void Tile::cornerSW(Tile a) {
	a.wallType = 6;
	a.SouthEast = 0;
	a.South = 0;
	a.SouthWest = 0;
	a.West = 0;
	a.NorthWest = 0;
};

void Tile::wallS(Tile a) {
	a.wallType = 7;
	a.SouthEast = 0;
	a.South = 0;
	a.SouthWest = 0;
};

void Tile::cornerSE(Tile a) {
	a.wallType = 8;
	a.NorthEast = 0;
	a.East = 0;
	a.SouthEast = 0;
	a.South = 0;
	a.SouthWest = 0;
};

void Tile::link(const std::vector<Tile>& allTiles, const int l, const int h) {

	//Checks for invalid inputs & other problems that would ruin our ability to create the rectangle.
	if (l <= 0 || h <= 0) { throw std::invalid_argument("Error in link: Invalid input."); }


	//Current tile
	int position = 1;
	//Tile below current
	int down = l + 1;
	//Start of new line
	int nextLine = down;

	cornerNW(position, down, allTiles);
	position += 1;
	down += 1;


	//Forms North Wall until it reaches NE corner.
	//On boards with a length of 2, this loop will never be called.
	while (position != l) {
		wallN(position, down, allTiles);
		position += 1;
		down += 1;
	};

	cornerNE(allTiles.at(position));
	position = nextLine;
	down = nextLine+l;
	nextLine = down-1;

	const int finalLine = l*h -l+1;

	//First layer of loop stops when we hit the SW corner.
	while (position != finalLine) {
		//New row that is not the final row
		wallW(position, down, allTiles);  	//First part of loop is West Wall.
		down += 1;
		position += 1;
		while (position != nextLine) {    	//Next nested while loop is for center, until East Wall.
			center(position, down, allTiles);
			position += 1;
			down += 1;
		};
		wallE(allTiles.at(position));   //Last part before the loop.
		nextLine = down;
		down += 1;
		position += 1;
	};
	//Everything has been linked
	//We're just setting wall types and oOB for the final row
	cornerSW(allTiles.at(position));
	//Continues loop until SE corner
	while(position != nextLine) {
		wallS(allTiles.at(position));
		position += 1;
	};
	//final corner
	cornerSE(allTiles.at(position));
};


Tile Tile::getDir(const Tile& a, const int dir, const std::vector<Tile> &allTiles) {
	switch (dir) {
		case 1:
			return allTiles.at(a.North);
		case 2:
			return allTiles.at(a.NorthEast);
		case 3:
			return allTiles.at(a.East);
		case 4:
			return allTiles.at(a.SouthEast);
		case 5:
			return allTiles.at(a.South);
		case 6:
			return allTiles.at(a.SouthWest);
		case 7:
			return allTiles.at(a.West);
		case 8:
			return allTiles.at(a.NorthWest);
		default: throw std::invalid_argument("Error: linkDir was out of bounds.");
	}

};

Tile Tile::getTile(const int x, const int y, const int length, const std::vector<Tile> &allTiles) {
	const int loc = y*length + x;
	return allTiles.at(loc);
}