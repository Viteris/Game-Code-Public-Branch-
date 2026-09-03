//Merges all Board.cpp files into main.cpp
#include "Board - Items.cpp"
#include "Board - Path.cpp"

//Default board, to be customized by other functions.
Board::Board() {
	oOB = Tile::makeoOB();
	Entrance = 0;
	Exit = 0;
	playerLocation = 0;
	simple = true;
	Length = 0;
	Height = 0;
	direction = 1;
}

Board::Board(const int l, const int h) {
	if (l < 1 || h < 1) {
		throwError("Board - generic constructor",
			"Length: " + std::to_string(l) + "\nHeight: " + std::to_string(h),
			"I'm going to assume this is your fault.\nWell, the other error messages were supposed to catch this sooner to figure out WHERE this happened...\n(ok, I take some fault too...)");
	};
	oOB = Tile::makeoOB();
	Entrance = 0;
	Exit = 0;
	playerLocation = 0;
	simple = true;
	Length = l;
	Height = h;
	direction = 1;
	makeTiles (l*h);
	Tile::link(allTiles, l, h);
}

Board Board::generateBoard(const int x, const int y, const int direction,
	const int bombs, const int superBombType, const int treasure1, const int treasure2, const int treasure3) {

	if (x <= 0 || y <= 0) {
		throwError("Board - generateBoard",
			"Invalid dimensions.\nTried to generate a board with x = " + std::to_string(x) + ", y = " + std::to_string(y) + ".",
			"0 isn't the right input.\nIf you just want a straight line, that'd be 1, not zero.");
	}
	if (direction < 1 || direction > 4) {
		throwError("Board - generateBoard",
			"Invalid direction.\nAttempted to make a board with direction " + std::to_string(direction) + ",\nwhich is not between 1 and 4.",
			"This function's pretty long;\nYou meant to make that one of the other values, right?\nFrankly, I think it'd be worse if I autocorrected your direction,\nbecause then you'd have no idea why that other value is off.");
	}
	if (bombs < 0 || superBombType < 0 ||
		treasure1 < 0 || treasure2 < 0 || treasure3 < 0) {
		throwError("Board - generateBoard",
			"Put a negative number into the object generation.\nBombs: " + std::to_string(bombs) + ", superBomb Type: " + std::to_string(superBombType) + ",\nTreasure 1: " + std::to_string(treasure1) + ", Treasure 2: " + std::to_string(treasure2) + ", Treasure 3: "  + std::to_string(bombs) + ".",
			"You really shouldn't be playing with negative numbers, they're dangerous.\nI'm guessing this wasn't manual; you input this from another calculation, right?\nUse notNeg to turn negative numbers into zero for safety.\n(or you're just checking out all the error messages)");
	}

	Board b = Board(x,y);
	b.direction = direction;


	if (odd(direction))
		{ b.setExit(x, y); }
	else
		{ b.setExit(y, x); }


	b.generateBombs(bombs, superBombType);

	b.generateTreasure(treasure1, treasure2, treasure3);


	return b;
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
	if (difficulty < 0) {
		throwError("Board - GeneratePresetBoard",
		"Difficulty was negative.",
		"Did you really think the game was that hard?\nWhat would negative difficulty even look like, bombs that gives lives?\nSwapping bombs and treasures?");
	}
	if (type <= 0) {
		throwError("Board - GeneratePresetBoard",
			"Type was zero or negative.",
			"Did ya really wanna see world -1?\nHaven't made anything for that, sorry.");
	}
	if (direction <= 0) {
		throwError("Board - GeneratePresetBoard",
			"Direction was zero or negative.",
			"No, South is not negative North.");
	}
	if (direction > 4) {
		throwError("Board - GeneratePresetBoard",
			"Direction was too high",
			"Please stick to the cardinal directions.\nYou might have a fantasy about what " + std::to_string(direction) + " means.\nPlease don't demand I create your non-Euclidean fantasies.\nThere's custom boards, you don't need a preset one.");
	}

	//Vars that is customized during each section
	//Shortest edge and longest edge
	int sh = 1;
	int ln = 1;
	//Difficulty 0 bombs
	int minBomb = 0;
	//How many bombs are added each difficulty
	int bombRange = 0;
	//How many difficulty steps to add 1 super
	int superRange = 0;
	int meanSuperRange = 0;
	//Treasures based on map size
	int treasureT1 = 0;
	int treasureT2 = 0;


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
/*	case 3:
		ln = 5;
		sh = 5;
		/*minBomb = ;
		bombRange = ;
		superRange = 3;
		meanSuperRange = 5;

		treasureT1 = 8;
		treasureT2 = 3;
		break;



		//Board type 4
		//5x6
	case 4:
		ln = 6;
		sh = 5;
		/*minBomb = ;
		bombRange = ;
		superRange = ;
		treasureT1 = 10;
		treasureT2 = 4;
		break;
*/
	default:
		throwError("Board - GeneratePresetBoard",
			"Invalid board type: " + std::to_string(type),
			"Didn't make that many board types, sorry.");
}
	//Exit is always along sh
	Board b;
	if (odd(direction)) {Board(sh, ln);}
	else {Board(ln, sh);}

	b.setExit(ln, sh);
	b.generatePath(b.allTiles.at(b.Entrance));

	//difficulty 0 uses minBombs,
	//difficulty 1+ scales by bombRange
	const int bombs = (difficulty*bombRange) + minBomb;

	//Adds bomb at set range
	int superBombType = 0;
	if(difficulty >= superRange) {
		superBombType = 1;
		if (meanSuperRange >= difficulty) {superBombType = 2;};
	};

	b.generateBombs(bombs, superBombType);

	b.generateTreasure(treasureT1, treasureT2, 0);


	return b;
};




int Board::tryMovePlayer(const int dir) {
	if (dir > 8 || dir < 0){
		throwError("Board - tryMovePlayer",
			"Direction was out of bounds.\nInput: " + std::to_string(dir),
			"Can't move in that dimension, sorry~");
	}
	Tile loc = allTiles.at(playerLocation);

	Tile dest = Tile::getDir(allTiles.at(playerLocation), dir, allTiles);

	//Object on tile you tried moving to.
	//Superbomb still lets you move onto the space.
	if (dest.obj > 0 && !dest.isSuperBomb)
		{ return dest.obj; }
	//Out of bounds, return -1.
	if (!dest.inBounds)
		{ return -1; }


	//If the board space is empty, move and return 0.
	playerLocation = dest.index;
	loc.isPlayer = false;
	dest.isPlayer = true;
	/*Handle animation?*/
	return 0;
};

void Board::makeTiles(const int size) {
	if (size <= 0){
		throwError("Board - makeTiles",
			"Size was " + std::to_string(size) + ".\n",
			"We need SOME tiles on the board...");
		};
	allTiles.push_back(oOB);
	for (int x = 0; x < size; x++) {
		Tile a = Tile();
		a.index = x+1;
		allTiles.push_back(a);
	};
}

Tile Board::getTile(const int x, const int y) const {

	if (x < 1 || y < 1 || x > Length || y > Height) {
		throwError("Board - getTile",
			"Input an invalid x/y vs Length/Height.\nx: " + std::to_string(x) + " vs " + std::to_string(Length) + "\ny: "+std::to_string(y) + " vs " + std::to_string(Height),
			"I know that's not on the board.\nI don't know why it tried to get that.\nSorry.");
	}

	//0 = x
	//1 = Length + x
	//n = n*Length + x
	const int location = (y * Length) + x;
	return getTile(location);
}

int Board::calculateDangerLevel(const Tile& t) const {

	//Bombs hide the tile's danger level, but reveal the bomb.
	//The unique case Superbomb needs to be checked first.
	if (t.isSuperBomb)
		{ return 9; }
	//return is used so the function ends. If one check passes, no other check should be made.
	//The tile being a bomb means the actual danger level doesn't matter.
	if (t.isBomb)
		{ return 10; }

	int danger = 0;
	//Slowly calculates the danger level, and returns it.
	for (int x = 1; x < 9; x++) {
		const Tile z = Tile::getDir(t, x, allTiles);
		if (z.isBomb)
			{ danger += 1; }
	}
	return danger;
}

int Board::calculateDangerLevel(const int t) const {
	return calculateDangerLevel(getTile(t));
}

int Board::calculateDangerAcross(const int t) const {
	if (t <= 0) {
		throwError("Board - calculateDangerAcross",
			"Input a check to row " + std::to_string(t) + ".",
			"No negative numbers, please.\nIf this was called as zero, I'm not doing the traditional 'zero means first value'.\nThis is made to be usable by people without a college degree in Computer Science.");
	}

	const int sz = szRng(allTiles);
	int loc = t*Length;
	int danger = 0;
	if (loc > sz) {
		throwError("Board - calculateDangerAcross",
			"Tried to check row " + std::to_string(t) + ",\nin a board of size + " + std::to_string(sz) + ",\nwith rows of length " + std::to_string(Length) + ".\nThe calculated starting location is + " + std::to_string(loc) + ".",
			 "See the problem?\nThe last possible row should be " + std::to_string(intDivide(sz, Length)) + ".\nMath can be hard, don't be discouraged by one failure!\nYou can make a functional mod, I know it!\n(...I really hope this is a modding error.)");
	}

	for (int x = 0; x < Length; x++) {
		if (getTile(loc).isBomb)
			{ danger += 1; }
		loc += 1;
	}
	return danger;
}

int Board::calculateDangerVertical(const int t) const {
	if (t <= 0) {
		throwError("Board - calculateDangerVertical",
			"Input a check to column " + std::to_string(t) + ".",
			"Zero isn't 'first value' ok?!\nIf you want to do something to column 1, you call column 1!\n(Or did a negative number slip in? I'm only checking for failure here.)");
	}
	int loc = t;
	int danger = 0;
	if (loc > Length) {
		throwError("Board - calculateDangerAcross",
			"Tried to check column " + std::to_string(loc) + ",\nThe board is only " + std::to_string(Length) + " tiles long.",
			"Even if you wanna cut certain spaces from the board,\nyou still need to leave those unused tiles on the board.\nThe functions that calculate where a 'row' is still need these to function.");
	}

	for (int x = 0; x < Height; x++) {
		if (getTile(loc).isBomb)
			{ danger += 1; }
		loc += Length;
	}

	return danger;
}

Tile Board::getDir(const int t, const int dir) const {
	return Tile::getDir(allTiles.at(t), dir, allTiles);
}

Tile Board::getDir(const Tile& t, const int dir) const {
	return Tile::getDir(t, dir, allTiles);
}

Tile Board::getTile(const int x) const {
	return allTiles.at(x);
}

