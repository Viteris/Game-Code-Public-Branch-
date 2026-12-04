//Merges all Board.cpp files into main.cpp
#include "Board - Items.cpp"
#include "Board - Mechanics.cpp"

//Default board, to be customized by other functions.
Board::Board() {
	oOB = Tile::makeoOB();
	Entrance = 0;
	Exit = 0;
	playerLocation = 0;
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
	if (odd(direction))
		{ b = Board(sh, ln); }
	else
		{ b = Board(ln, sh); }

	b.setExit(ln, sh);
	b.generatePath(b.allTiles.at(b.Entrance));

	//difficulty 0 uses minBombs,
	//difficulty 1+ scales by bombRange
	const int bombs = (difficulty*bombRange) + minBomb;

	//Adds bomb at set range
	int superBombType = 0;
	if(difficulty >= superRange) {
		superBombType = 1;
		if (meanSuperRange >= difficulty)
			{ superBombType = 2; };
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
		{ interact(0,dest.obj); }
	//Out of bounds, return -1.
	if (!dest.inBounds)
		{ return -1; }


	//If the board space is empty, move and return 0.
	playerLocation = dest.index;
	loc.isPlayer = false;
	dest.isPlayer = true;
	//TODO Handle animation?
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



Tile Board::getDir(const int t, const int dir) const {
	return Tile::getDir(allTiles.at(t), dir, allTiles);
}

Tile Board::getDir(const Tile& t, const int dir) const {
	return Tile::getDir(t, dir, allTiles);
}

Tile Board::getTile(const int x) const {
	return allTiles.at(x);
}

void Board::insertObject(const int obj, const int loc, const bool force) const {
	Tile t = allTiles.at(loc);

	if (t.obj != 0 || force)
		{ t.obj = obj; }
};

void Board::insertInteraction(const int obj, const int loc, const bool noBlank) {
	const Tile& t = allTiles.at(loc);
	if (t.obj != 0 || noBlank)
		{ interact(obj, t.obj); }
}

std::vector<int> Board::pathLoop(std::vector<int>& travelled, const std::vector<int>& currentPath, const int current, const int simpleChance) {
	const Tile d = allTiles.at(current);
	if (d.isExit)
		{ return currentPath; }
	std::vector<int> viable;

	//Solid method to mix up path generation
	std::vector<int> temp;
	if (random(99) >= simpleChance) {
		temp.push_back(d.North);
		temp.push_back(d.East);
		temp.push_back(d.South);
		temp.push_back(d.West);
	}
	else
		{ temp = d.getAllDirections(); }
	int sz = size(temp);
	for (int x = 0; x < sz; x++) {
		const int t = temp.at(x);
		if (t != outOfBounds && !contains(travelled, t) )
			{ viable.push_back(t); }
	}
	//randomize direction, so we don't always go the same way until we hit a wall.
	fisherShuffle(viable);
	sz = size(viable);

	//Need to make sure we don't create an accidental recursion.
		//Passing the reference means dead branches list attempted progress. Good optimization.
		//Also, WHY we're about to visit a square doesn't matter. Just that it's on the list.
		//It is impossible to travel to any square adjacent to the previous tile. This should drastically improve path generation.
	for (int x = 0; x < sz; x++)
		{ travelled.push_back(viable.at(x)); }
	for (int x = 0; x < sz; x++) {
		const int t = viable.at(x);
		//copies the list each loop.
		std::vector<int> newPath = currentPath;
		newPath.push_back(t);
		std::vector<int> ret = pathLoop(travelled, newPath, t, simpleChance);
		if (!ret.empty())
			{ return ret; }
	}

	//Failsafe for a dead branch.
	std::vector<int> none;
	return none;
}

void Board::makePath(const int simpleChance) {
	std::vector<int> travelled;
	std::vector<int> path;
	const int a = allTiles.at(Entrance).index;
	travelled.push_back(a);
	path = pathLoop(travelled, path, a, simpleChance);
	const int sz = size(path);
	for (int x = 0; x < sz; x++) {
		Tile t = allTiles.at(path.at(x));
		t.mainPath = true;
		t.canReach = true;
		//Safety redundancy
		t.isBomb = false;
		t.isSuperBomb = false;
	}
	mainPath = path;
}