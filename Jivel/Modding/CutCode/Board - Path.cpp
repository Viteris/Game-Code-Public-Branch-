
#include "../../Program/Board/Board.h"
#include "../../Program/Board/rng.h"
#include "Program/Events/ErrorHandler.h"





//I redid path generation from scratch now that I have more experience with the codebase.
//Easier than trying to retool these old functions from when I first started...

/*
//Another part of exit.
//Trims the fat from the generated path.

//TODO: These don't currently work! (I think?)

std::vector<int> Board::shortenPath(const Tile &a, const std::vector<int>& tracker, const bool complex) const {

	const int depth = size(tracker);
	int recordPath = size(realPath);

	//Quick checks to close pointless branches.

	//If the depth's already past the record, it closes the branch.
	if (depth > pathSize
		&& pathSize != 0)
			{ return tracker; };

	//If the paths ever overlap at the same depth (ignoring 0) there's no point in continuing.
	if (realPath[depth] == a.index
		&& depth > 0)
			{ return tracker; };


	//Makes a new vector instead of modifying the original,
			//which might have lead to it being edited by multiple branches.
	std::vector<int> newTracker;
	int y = size(tracker);
	bool unique = false;
	//Only run for loop if we're on the main path.
	if (a.mainPath) {
		unique = true;

		//Cuts the loop if there's a duplicate or the list is done.
		for (int x = 0; x <= y; x++) {
			Tile z = allTiles.at(tracker[x]);
			//Stops an infinite loop of the program going back and forth to find the shortest path.
			if ( !z.inBounds || z.index == a.index ) {
				unique = false;
				break;
			}
			else
			{ newTracker.push_back(z.index); }
		};
	}
	//If unique broke the loop, this part is skipped. No more recursion on this branch.
	if (unique) {
		newTracker.push_back(a.index);
		if (a.isExit
			&& depth < recordPath) {
				recordPath = depth;
				realPath = newTracker;
			}
		else {

			//TODO make RNG.cpp for functions like this
			std::vector<Tile> validMoves;
			//Gives a slight bias towards North and East when there's more than 1 optimal path.

			//if (Tile::getN(a).genSwitch1 && Tile::getN(a).inBounds) { shortenPath(Tile::getN(a), newTracker, complex, depth + 1); };
			//if (a.NE.genSwitch1 && a.NE.inBounds && complex) { shortenPath(Tile::getNE(a), newTracker, complex, depth + 1); };
			//if (Tile::getE(a).genSwitch1 && Tile::getE(a).inBounds) { shortenPath(Tile::getE(a), newTracker, complex, depth + 1); };
			//if (Tile::getSE(a).genSwitch1 && Tile::getSE(a).inBounds && complex) { shortenPath(a.SE, newTracker, complex, depth + 1); };
			//if (a.S.genSwitch1 && a.S.inBounds) { shortenPath(a.S, newTracker, complex, depth + 1); };
			//if (a.SW.genSwitch1 && a.SW.inBounds && complex) { shortenPath(a.SW, newTracker, complex, depth + 1); };
			//if (a.W.genSwitch1 && a.W.inBounds) { shortenPath(a.W, newTracker, complex, depth + 1); };
			//if (Tile::getNW(a).genSwitch1 && Tile::getNW(a).inBounds && complex) { return shortenPath(Tile::getNW(a), newTracker, complex, depth + 1); };


			return shortenPath(a, newTracker, complex);
		}
	}




	//The original will only trigger after every direction is checked.
	//Every branch doesn't care what is returned, only the original sends it back.
	return realPath;
}


//Recursive function to ensure each stage is beatable.
//Player isn't forced to take main path.

void Board::handleExitLayer(Tile a) const {
	a.mainPath = true;
	const std::vector<Tile> &t = allTiles;
	if (a.isExit) {
		std::vector<int> blankStarter;
		//resetPathGen(p1);
		//TODO
	}
	else {
		//need to re-initialize vars now that the exit layer is separated from the main code.
		Tile s1; Tile s2;

		switch (direction) {
			case dirNorth:
				s1 = Tile::getW(a, t); s2 = Tile::getE(a, t);
				break;

			case dirEast:
				s1 = Tile::getN(a, t); s2 = Tile::getS(a, t);
				break;

			case dirSouth:
				s1 = Tile::getE(a, t); s2 = Tile::getW(a, t);
				break;

			case dirWest:
				s1 = Tile::getS(a, t); s2 = Tile::getN(a, t);
				break;

			default:
				throwError("Board - handleExitLayer",
					"Direction out of bounds",
					"Aww, you were so close to the exit too!\nHow'd you mess up?");
		}

		//checking s2 skips needing to run exitOverHere every single step
		if (s2.mainPath || exitOverHere(s1.index))
			{ handleExitLayer(s1); }
		else
			{ handleExitLayer(s2); };
	};
};

//Currently never called

void Board::chooseNextPath(std::vector<Tile> allMoves) {
	Tile rng = rng::pickOne(allMoves);

	int sz = rng::szRng(allMoves);

	//If there's no legal moves, case 0 is always used.
	if (!allMoves.empty()) {
		int x = rand() % sz;
		rng = allMoves[x];
	}


	//0 is straight ahead, 1 and 2 are sides. 7 is reverse.
	//3 and 4 are diagonals towards exit, 5 and 6 are diagonals away from entrance.
	switch (rng) {
	case 0:

		generatePath(s0, direction, b, simple);

	case 1:
		generatePath(s1, direction, b, simple);

	case 2:
		generatePath(s2, direction, b, simple);

	case 3:
		currentDepth += 1;
		generatePath(s3, direction, b, simple);

	case 4:
		currentDepth += 1;
		generatePath(s4, direction, b, simple);

	case 5:
		currentDepth -= 1;
		generateComplexPath(s5, direction, b, simple);

	case 6:
		currentDepth -= 1;
		generateComplexPath(s6, direction, b, simple);

	case 7:
		currentDepth -= 1;
		generateComplexPath(s7, direction, b, simple);
	};
};



//Gets valid moves
std::vector<Tile> Board::getMoves(const int index) const {
	Tile a = allTiles.at(index);
	Tile s0; Tile s1; Tile s2; Tile s3; Tile s4; Tile s5; Tile s6; Tile s7;

	//Might seem excessive now, but makes it easier to get a heat map later.
	Tile n = Tile::getN(a, allTiles);
	Tile ne = Tile::getNE(a, allTiles);
	Tile e = Tile::getE(a, allTiles);
	Tile se = Tile::getSE(a, allTiles);
	Tile s = Tile::getS(a, allTiles);
	Tile sw = Tile::getSW(a, allTiles);
	Tile w = Tile::getW(a, allTiles);
	Tile nw = Tile::getNW(a, allTiles);

	switch (direction) {

	case dirNorth:
		s0 = n;
		s1 = w;
		s2 = e;
		s3 = nw;
		s4 = ne;
		s5 = sw;
		s6 = se;
		s7 = s;
			break;
	case dirEast:
		s0 = e;
		s1 = n;
		s2 = s;
		s3 = ne;
		s4 = se;
		s5 = nw;
		s6 = sw;
		s7 = w;
			break;
	case dirSouth:
		s0 = s;
		s1 = e;
		s2 = w;
		s3 = se;
		s4 = sw;
		s5 = ne;
		s6 = nw;
		s7 = n;
			break;
	case dirWest:
		s0 = w;
		s1 = s;
		s2 = n;
		s3 = sw;
		s4 = nw;
		s5 = se;
		s6 = ne;
		s7 = e;
			break;

	default:
		throwError("Board - getMoves",
			"Direction was out of bounds.\nEntered " + std::to_string(direction) + ",\nwhich does not correlate to North, South, East, or West.",
			"Man, still getting the moves, huh?\nDid you at least get to move before this?\nProbably not, with an invalid direction and all.");

	}

	//.inBounds only checks for oOB, and is a function we already need to call.
	//Swapping direction vars to oOB is a clean way to eliminate directions

	//Eliminates diagonals on simple maps.
	if (simple) {
		s3 = oOB;
		s4 = oOB;
		s5 = oOB;
		s6 = oOB;
	}

	//Makes sure we don't backtrack.
	if (s0.freeSwitch)
		{ s0 = oOB; };
	if (s1.freeSwitch)
		{ s1 = oOB; };
	if (s2.freeSwitch)
		{ s2 = oOB; };
	if (s3.freeSwitch)
		{ s3 = oOB; };
	if (s4.freeSwitch)
		{ s4 = oOB; };
	if (s5.freeSwitch)
		{ s5 = oOB; };
	if (s6.freeSwitch)
		{ s6 = oOB; };
	if (s7.freeSwitch)
		{ s7 = oOB; };

	std::vector <Tile> allMoves;
	if (s0.inBounds)
		{ allMoves.push_back(s0); };
	if (s1.inBounds)
		{ allMoves.push_back(s1); };
	if (s2.inBounds)
		{ allMoves.push_back(s2); };
	if (s3.inBounds)
		{ allMoves.push_back(s3); };
	if (s4.inBounds)
		{ allMoves.push_back(s4); };
	if (s5.inBounds)
		{ allMoves.push_back(s5); };
	if (s6.inBounds)
		{ allMoves.push_back(s6); };
	if (s7.inBounds)
		{ allMoves.push_back(s7); };

	return allMoves;

};

bool Board::calculateDepth(const Tile& a) const {
	switch (direction) {

		case dirNorth:
			if (a.y == 0)
				{ return true; }
			return false;

		case dirEast:
			if (a.x == Length)
				{ return true; }
			return false;

		case dirSouth:
			if (a.y == Height)
				{ return true; }
			return false;

		case dirWest:
			if (a.x == 0)
				{ return true; }
			return false;

		default:
			throwError("Board - calculateDepth",
				"Direction was out of bounds.\nEntered " + std::to_string(direction) + ".",
				"Trying to figure out how far the exit is here...\nNo clue what direction you were going.");
			return false;
	}
}




void Board::generatePath(Tile a) const {


	a.mainPath = true;

	const bool depth = calculateDepth(a);



	//Exit function
	if (depth) { handleExitLayer(a); }
	//Main function
	else {
		const std::vector<Tile> allMoves = getMoves(a.index);
		const Tile c = pickOne(allMoves);
		generatePath(c);
	}


}




//Used in generatePath
	//didn't want to have to remake variable each time, since function wanted to see them globally

//Part of exit.
//Checking if the exit is on the top path
//No need to check opposite directions.
//If it isn't on top path, then it must be bottom.
bool Board::exitOverHere(const int index) const {
	const Tile a = allTiles.at(index);
	if (a.isExit)
		{ return true; }
	//This prevents pointless recursion when heading towards s2,
	//which would otherwise last until hitting out of bounds.
	if ( a.mainPath || !a.inBounds)
		{ return false; }

		switch (direction) {
			case dirNorth:
				return exitOverHere(a.West);

			case dirEast:
				return exitOverHere(a.North);

			case dirSouth:
				return exitOverHere(a.East);

			case dirWest:
				return exitOverHere(a.South);

			default:
				throwError("Board - exitOverHere",
					"Direction out of bounds.",
					"How the heck did you get to the exit layer with an invalid direction?!\nHow did you get past handleExitLayer to trigger it in THIS function?!");
				return false;
		}


};

//Made this a bool so the IDE would stop screaming at me.
//Making a custom 'Error' meant I needed to force close the default branch, and I don't want to import exit() just for that.
void Board::setExit() {
	int dirExit;
	int dirEntrance;


	switch (direction) {
		case dirNorth:
			dirExit = dirNorth;
			dirEntrance = dirSouth;
			break;
		case dirEast:
			dirExit = dirEast;
			dirEntrance = dirWest;
			break;

		case dirSouth:
			dirExit = dirSouth;
			dirEntrance = dirNorth;
			break;
		case dirWest:
			dirExit = dirWest;
			dirEntrance = dirEast;
			break;

		default:
			throwError("Board - setExit",
				"Invalid direction, " + std::to_string(direction) + ".",
				"These aren't even magic numbers, you just say the direction!");
			return nullptr;

	}

	//Code that finds where to set main exit/entrance
	int tmp = calculateMiddle(dirExit, Length, Height);
	Tile ex = allTiles.at(tmp);

	tmp = calculateMiddle(dirEntrance, Length, Height);
	Tile en = allTiles.at(tmp);

	ex.isExit = true;
	Exit = ex.index;
	en.isEntrance = true;
	Entrance = en.index;
};




//Exit is 2x1 on even, 3x1 on odd
//1-Tile exits felt a little clunky
void Board::expandExit(Tile ex, const int side) const {

	//Unique branch case for 1 tile wide maps.
	if (side == 1) {
		exit(0);
	}

	Tile n1;
	Tile n2;

	if (odd(direction)) {
		//Odd means the sides are E/W
		n1 = allTiles.at(ex.West);
		n2 = allTiles.at(ex.East);
	}
	else {
		//Even means the sides are N/S
		n1 = allTiles.at(ex.South);
		n2 = allTiles.at(ex.North);
	}

	if (side == 2) {
		//2 is a unique case where we want the opposite direction
		n2.isExit = true;
		exit(0);
	}

	if (!odd(side)) {
		//Even sides are 2x1
		n1.isExit = true;
	}
	else {
		//Odd sides are 3x1
		n1.isExit = true;
		n2.isExit = true;
	}

};

*/

