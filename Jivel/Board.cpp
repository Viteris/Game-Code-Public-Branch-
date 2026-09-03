#include <iostream>
#include "Board.h"
#include "Tile.h"
#include "rng.h"

//Files that contain sub-programs to run main code
	//generatePath
    //generateItems

//Default board, to be customized by other functions.
Board::Board() {
	oOB = Tile::makeoOB();
	Entrance = 0;
	Exit = 0;
	playerLocation = 0;
	superBomb = oOB;
	superBombReveal = false;
	simple = true;
	Length = 0;
	Height = 0;
}

Board::Board(const int l, const int h) {
	if (l < 1) { throw std::invalid_argument("Error: invalid length during board initialization."); };
	if (h < 1) { throw std::invalid_argument("Error: invalid height during board initialization."); };
	//Until initialized, out of bounds is the default.
	oOB = Tile::makeoOB();
	Entrance = 0;
	Exit = 0;
	playerLocation = 0;
	superBomb = oOB;
	superBombReveal = false;
	simple = true;
	Length = l;
	Height = h;
	allTiles = makeTiles(l*h, oOB);
}

//There's more tile interactions in main mechanics;
	//Seemed too clunky to include them all here.
	//Player interaction is a universal constant.
bool interactTilePlayer(Tile a) { //Handles code to step on tile. Placeholder for now (TODO)


	if (a.isSuperBomb) {
		/*TODO: start superbomb countdown.*/
		return false; //return is used to end the function here.
	};

	if (a.isBomb) {
		/*TODO: Take damage, reveal bomb, don't move into square.*/
		return false;
	}
	/*TODO: Move player into square. Reveal square. Collect treasure on square.*/


return true;
}


int Board::tryMovePlayer(int dir, Board b) {
	Tile loc = b.allTiles.at(b.playerLocation);
	Tile dest = Tile::getDir(loc, dir, b.allTiles);

	//Object on tile you tried moving to.
	//Superbomb still lets you move onto the space.
	if (dest.obj > 0 && !dest.isSuperBomb) {return dest.obj;}
	//Out of bounds, return -1.
	if (!dest.inBounds) {return -1;}


	//If the board space is empty, move and return 0.
	b.playerLocation = dest.index;
	/*Handle animation?*/
	return 0;
};

Tile Board::getTile(int x, int y, Board b) {
	if (x < 0 || y < 0) { throw std::invalid_argument("Error in getTile: Input a negative number."); }
	if (x > b.Length) { throw std::invalid_argument("Error in getTile: x was larger than board length."); }
	if (y > b.Height) { throw std::invalid_argument("Error in getTile: y was larger than board height."); }

	//0 = x
	//1 = Length + x
	//n = n*Length + x
	int location = (y * b.Length) + x;
	return b.allTiles.at(location);
}



int Board::calculateDangerLevel(Tile a, const std::vector<Tile>& allTiles, bool complex) {

	//Bombs hide the tile's danger level, but reveal the bomb.
		//The unique case Superbomb needs to be checked first.
	if (a.isSuperBomb) { return 9; }
	//return is used so the function ends. If one check passes, no other check should be made.
		//The tile being a bomb means the actual danger level doesn't matter.
	if (a.isBomb) { return 10; }

	int danger = 0;
	//Slowly calculates the danger level, and returns it.
	if (Tile::getN(a, allTiles).isBomb) { danger += 1; };
	if (complex && Tile::getNE(a, allTiles).isBomb) { danger += 1; };
	if (Tile::getE(a, allTiles).isBomb) { danger += 1; };
	if (complex && Tile::getSE(a, allTiles).isBomb) { danger += 1; };
	if (Tile::getS(a, allTiles).isBomb) { danger += 1; };
	if (complex && Tile::getSW(a, allTiles).isBomb) { danger += 1; };
	if (Tile::getW(a, allTiles).isBomb) { danger += 1; };
	if (complex && Tile::getNW(a, allTiles).isBomb) { danger += 1; };

	return danger;
}



//Handles invalid inputs for GenerateBoard
void handleErrors(int type, int direction, int difficulty) {
	if (difficulty < 0) { throw std::invalid_argument("Error: Difficulty was negative."); }
	if (type <= 0) { throw std::invalid_argument("Error: Type was zero or negative."); }
	if (direction <= 0) { throw std::invalid_argument("Error: Direction was zero or negative."); }
	if (direction > 8) { throw std::invalid_argument("Error: Invalid direction."); }
}


//Generate a game board.
//Type is Board Size
	// 1 is the smallest board.
//Direction is the direction you walk, where the exit is placed.
	// 1 = North, 2 = East, 3 = South, 4 = West     (or up, right, down, left.)
//Difficulty is how many bombs and treasures get placed.
	// 0 is the lowest difficulty, and the highest is based on the map.
Board Board::GeneratePresetBoard(const int type, const int direction, const int difficulty) {

	//Throw error for invalid input
	handleErrors(type, direction, difficulty);

	//Vars that is customized during each section
	//Shortest edge and longest edge
	int sh;
	int ln;
	//Difficulty 0 bombs
	int minBomb;
	//How many bombs are added each difficulty
	int bombRange;
	//How many difficulty steps to add 1 super
	int superRange;
	int meanSuperRange;
	//Treasures based on map size
	int treasureT1;
	int treasureT2;


switch (type) {
	//board type 1
	//4x3
	case 1:
		ln = 4;
		sh = 3;
		minBomb = 1;
		bombRange = 1;
		superRange = 3;
		meanSuperRange = 5;
		treasureT1 = 4;
		treasureT2 = 1;
		break;


		//Board type 2
		//5x4
	case 2:
		ln = 5;
		sh = 4;
		minBomb = 2;
		bombRange = 2;
		superRange = 2;
		meanSuperRange = 5;
		treasureT1 = 6;
		treasureT2 = 2;
		break;


		//Board type 3
		//5x5
	case 3:
		ln = 5;
		sh = 5;
		/*minBomb = ;
		bombRange = ;
		superRange = 3;
		meanSuperRange = 5;

		treasureT1 = 8;
		treasureT1 = 3;
		break;



		//Board type 4
		//5x6
	case 4:
		ln = 6;
		sh = 5;
		/*minBomb = ;
		bombRange = ;
		superRange = ;*/
		treasureT1 = 10;
		treasureT1 = 4;
		break;

	default:
		throw std::invalid_argument("Error in GeneratePresetBoard: Invalid board type.");
}
	//Exit is always along sh
	Board b;
	if (rng::odd(direction)) {Board(sh, ln);}
	else {Board(ln, sh);}

	setExit(direction, ln, sh, b);
	generatePath(b.allTiles.at(b.Entrance), direction, b);

	//difficulty 0 uses minBombs,
	//difficulty 1+ scales by bombRange
	int bombs = (difficulty*bombRange) + minBomb;

	//Adds bomb at set range
	int superBombType = 0;
	if(difficulty >= superRange) {
		superBombType = 1;
		//Only runs check for type 2 when type 1 passes
		if (meanSuperRange >= difficulty) {superBombType = 2;};
	};

	GenerateBombs(bombs, b, superBombType);

	generateTreasure(b, treasureT1, treasureT2);


	return b;
};











std::vector<Tile> Board::makeTiles(const int size, const Tile& oOB) {
	if (size <= 0) { throw std::invalid_argument("Error in makeTiles: Input a negative number."); };
	std::vector<Tile> allTiles;
	allTiles.push_back(oOB);
	for (int x = 0; x < size; x++) {
		Tile a = Tile();
		a.index = x+1;
		allTiles.push_back(a);
	}
	return allTiles;;
}





