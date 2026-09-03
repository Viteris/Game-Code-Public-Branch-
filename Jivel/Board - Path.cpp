//
// Created by ryanh on 5/11/2026.
//

#include "Board.h"
#include <iostream>
#include "rng.h"





//Global vars saved outside the recursion of shortenPath.
//Needed some way for each branch to check the record
int recordPath = 99;
int recordDepth = 99;
int exitDepth = 0;
std::vector<Tile> realPath;


//Another part of exit.
//Trims the fat from the generated path.
std::vector<Tile> shortenPath(const Tile &a, std::vector<Tile> tracker, const bool complex, const int depth) {


	//Quick checks to close pointless branches.

	//If the depth's already past the record, it closes the branch.
	if ( depth > recordDepth ) { exit(0); };

	//If the paths ever overlap at the same depth (ignoring 0) there's no point in continuing.
	if (realPath[depth].index == a.index && depth > 0) { exit(0); };


	//Makes a new vector instead of modifying the original,
			//which might have lead to it being edited by multiple branches.
	std::vector<Tile> newTracker;
	int y = rng::szRng(tracker);
	int x = 0;
	bool unique = false;
	//Only run for loop if we're on the main path.
	if (a.mainPath) { unique = true; }
	//Cuts the loop if there's a duplicate or the list is done.
	for (x = 0; x <= y; x++) {
		Tile z = tracker[x];
		//Stops an infinite loop of the program going back and forth to find the shortest path.
		if (!unique || !z.inBounds || z.index == a.index ) { unique = false; break; }
		else { newTracker.push_back(z); }
	};
	//If unique broke the loop, this part is skipped. No more recursion on this branch.
	if (unique) {
		newTracker.push_back(a);
		if (a.isExit && depth < recordPath) { recordPath = depth; realPath = newTracker; }
		else {

			//TODO make RNG.cpp for functions like this
			std::vector<Tile> validMoves;
			//Gives a slight bias towards North and East when there's more than 1 optimal path.
			/*
			if (Tile::getN(a).genSwitch1 && Tile::getN(a).inBounds) { shortenPath(Tile::getN(a), newTracker, complex, depth + 1); };
			if (a.NE.genSwitch1 && a.NE.inBounds && complex) { shortenPath(Tile::getNE(a), newTracker, complex, depth + 1); };
			if (Tile::getE(a).genSwitch1 && Tile::getE(a).inBounds) { shortenPath(Tile::getE(a), newTracker, complex, depth + 1); };
			if (Tile::getSE(a).genSwitch1 && Tile::getSE(a).inBounds && complex) { shortenPath(a.SE, newTracker, complex, depth + 1); };
			if (a.S.genSwitch1 && a.S.inBounds) { shortenPath(a.S, newTracker, complex, depth + 1); };
			if (a.SW.genSwitch1 && a.SW.inBounds && complex) { shortenPath(a.SW, newTracker, complex, depth + 1); };
			if (a.W.genSwitch1 && a.W.inBounds) { shortenPath(a.W, newTracker, complex, depth + 1); };
			if (Tile::getNW(a).genSwitch1 && Tile::getNW(a).inBounds && complex) { return shortenPath(Tile::getNW(a), newTracker, complex, depth + 1); };
*/

			return shortenPath(a, newTracker, complex, depth+1);
		}
	}




	//The original will only trigger after every direction is checked.
	//Every branch doesn't care what is returned, only the original sends it back.
	return realPath;
}


//Recursive function to ensure each stage is beatable.
//Player isn't forced to take main path.

void Board::handleExitLayer(Board& b, int dir, Tile a) {
	a.mainPath = true;
	const std::vector<Tile> &t = b.allTiles;
	if (a.isExit) {
		std::vector<Tile> blankStarter;
		b.mainPath = shortenPath(t.at(b.Entrance), blankStarter, b.simple, 0);
		//resetPathGen(p1);
	}
	else {
		//need to re-initialize vars now that the exit layer is separated from the main code.
		Tile s1; Tile s2;

		switch (dir) {
			case 1:
				s1 = Tile::getW(a, t); s2 = Tile::getE(a, t);
				break;
			case 2:
				s1 = Tile::getN(a, t); s2 = Tile::getS(a, t);
				break;
			case 3:
				s1 = Tile::getE(a, t); s2 = Tile::getW(a, t);
				break;
			case 4:
				s1 = Tile::getS(a, t); s2 = Tile::getN(a, t);
				break;

			default:
				throw std::invalid_argument("Error in Board::handleExitLayer: direction out of bounds");
		}

		//checking s2 skips needing to run exitOverHere every single step
		if (s2.mainPath || exitOverHere(s1, dir, b.allTiles)) { handleExitLayer(b, dir, s1); }
		else { handleExitLayer(b, dir, s2); };


	};
};

/*Currently never called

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

*/

//Gets valid moves
std::vector<Tile> Board::getMoves(Tile a, int direction, Board& b) {
	Tile s0; Tile s1; Tile s2; Tile s3; Tile s4; Tile s5; Tile s6; Tile s7;

	switch (direction) {

		//Might seem excessive now, but makes it easier to get a heat map later.
	case 1:
		s0 = Tile::getN(a, b.allTiles);
		s1 = Tile::getW(a, b.allTiles);
		s2 = Tile::getE(a, b.allTiles);
		s3 = Tile::getNW(a, b.allTiles);
		s4 = Tile::getNE(a, b.allTiles);
		s5 = Tile::getSW(a, b.allTiles);
		s6 = Tile::getSE(a, b.allTiles);
		s7 = Tile::getS(a, b.allTiles);
			break;
	case 2:
		s0 = Tile::getE(a, b.allTiles);
		s1 = Tile::getN(a, b.allTiles);
		s2 = Tile::getS(a, b.allTiles);
		s3 = Tile::getNE(a, b.allTiles);
		s4 = Tile::getSE(a, b.allTiles);
		s5 = Tile::getNW(a, b.allTiles);
		s6 = Tile::getSW(a, b.allTiles);
		s7 = Tile::getW(a, b.allTiles);
			break;
	case 3:
		s0 = Tile::getS(a, b.allTiles);
		s1 = Tile::getE(a, b.allTiles);
		s2 = Tile::getW(a, b.allTiles);
		s3 = Tile::getSE(a, b.allTiles);
		s4 = Tile::getSW(a, b.allTiles);
		s5 = Tile::getNE(a, b.allTiles);
		s6 = Tile::getNW(a, b.allTiles);
		s7 = Tile::getN(a, b.allTiles);
			break;
	case 4:
		s0 = Tile::getW(a, b.allTiles);
		s1 = Tile::getS(a, b.allTiles);
		s2 = Tile::getN(a, b.allTiles);
		s3 = Tile::getSW(a, b.allTiles);
		s4 = Tile::getNW(a, b.allTiles);
		s5 = Tile::getSE(a, b.allTiles);
		s6 = Tile::getNE(a, b.allTiles);
		s7 = Tile::getE(a, b.allTiles);
			break;

	default:
		throw std::invalid_argument("Error: Direction was out of bounds.");

	}

	//.inBounds only checks for oOB, and is a function we already need to call.
	//Swapping direction vars to oOB is a clean way to eliminate directions

	//Eliminates diagonals on simple maps.
	if (b.simple) {
		s3 = b.oOB;
		s4 = b.oOB;
		s5 = b.oOB;
		s6 = b.oOB;
	}

	//Makes sure we don't backtrack.
	if (s0.isRevealed) { s0 = b.oOB; };
	if (s1.isRevealed) { s1 = b.oOB; };
	if (s2.isRevealed) { s2 = b.oOB; };
	if (s3.isRevealed) { s3 = b.oOB; };
	if (s4.isRevealed) { s4 = b.oOB; };
	if (s5.isRevealed) { s5 = b.oOB; };
	if (s6.isRevealed) { s6 = b.oOB; };
	if (s7.isRevealed) { s7 = b.oOB; };

	std::vector <Tile> allMoves;
	if (s0.inBounds) { allMoves.push_back(s0); };
	if (s1.inBounds) { allMoves.push_back(s1); };
	if (s2.inBounds) { allMoves.push_back(s2); };
	if (s3.inBounds) { allMoves.push_back(s3); };
	if (s4.inBounds) { allMoves.push_back(s4); };
	if (s5.inBounds) { allMoves.push_back(s5); };
	if (s6.inBounds) { allMoves.push_back(s6); };
	if (s7.inBounds) { allMoves.push_back(s7); };

	return allMoves;

};


void Board::generatePath(Tile a, const int direction, Board& b) {

	//Edits:
		//Added case for impossible path, so system sometimes needs to push through to next layer.
		//Prevents main path adding the same element twice.
		//Moved 'track main path' to function at end, which shortens it too.
		//Mashed simple and complex together
		//Added ability to move in opposite direction.
				//s7 is dangerous... so likely to make the path 'snake game over'
		//Changed dir to a switch function, to avoid repetitive 'if' statements.


	a.mainPath = true;
	//Initialized to be defined based on direction.

	int depth;

	switch (direction) {

		case 1:
			depth = a.y;
			break;

		case 2:
			depth = a.x;
			break;

		case 3:
			depth = b.Height - a.y;
			break;

		case 4:
			depth = b.Length - a.x;
			break;

		default:
			throw std::invalid_argument("Error in generatePath: Direction was out of bounds.");
	}
	//Exit function
	if (depth == exitDepth) {handleExitLayer(b, direction, a);}
	//Main function
	else {std::vector<Tile> allMoves = getMoves(a, direction, b);}


}




//Used in generatePath
	//didn't want to have to remake variable each time, since function wanted to see them globally

//Part of exit.
//Checking if the exit is on the top path
//No need to check opposite directions.
//If it isn't on top path, then it must be bottom.
bool Board::exitOverHere(Tile a, const int dir, const std::vector<Tile> &allTiles) {
	if (a.isExit) { return true; }
	//This prevents pointless recursion when heading towards s2,
	//which would otherwise last until hitting out of bounds.
	if ( a.mainPath || !a.inBounds) { return false; }
	else {
		switch (dir) {
			case 1:
				return exitOverHere(allTiles.at(a.West), dir, allTiles);
				break;

			case 2:
				return exitOverHere(allTiles.at(a.North), dir, allTiles);
				break;

			case 3:
				return exitOverHere(allTiles.at(a.East), dir, allTiles);
				break;

			case 4:
				return exitOverHere(allTiles.at(a.South), dir, allTiles);
				break;

			default:
				throw std::invalid_argument("Error in exitOverHere: direction out of bounds");
		}

	};
};


void Board::setExit(const int direction, const int ln, const int sh, Board& b) {
	int dirExit;
	int dirEntrance;

	//global 'const' var used in later calculations
	exitDepth = ln;

	switch (direction) {
		case 1:
			dirExit = 1;
			dirEntrance = 3;
			break;
		case 2:
			dirExit = 2;
			dirEntrance = 4;
			break;

		case 3:
			dirExit = 3;
			dirEntrance = 1;
			break;
		case 4:
			dirExit = 4;
			dirEntrance = 2;
			break;

		default:
			throw std::invalid_argument("Error in setBoardVars: Invalid direction.");
	}

	//Code that finds where to set main exit/entrance
	int tmp = rng::calculateMiddle(dirExit, b.Length, b.Height);
	Tile ex = b.allTiles.at(tmp);

	tmp = rng::calculateMiddle(dirEntrance, b.Length, b.Height);
	Tile en = b.allTiles.at(tmp);

	ex.isExit = true;
	b.Exit = ex.index;
	en.isEntrance = true;
	b.Entrance = en.index;

	expandExit(ex,dirExit, sh, b.allTiles);
};




//Exit is 2x1 on even, 3x1 on odd
//1-Tile exits felt a little clunky
void Board::expandExit(Tile ex, const int dirExit, const int side, const std::vector<Tile> &allTiles) {

	//Unique branch case for 1 tile wide maps.
	if (side == 1) {
		exit(0);
	}

	Tile n1;
	Tile n2;

	if (rng::odd(dirExit)) {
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

	if (!rng::odd(side)) {
		//Even sides are 2x1
		n1.isExit = true;
	}
	else {
		//Odd sides are 3x1
		n1.isExit = true;
		n2.isExit = true;
	}

};

