//
// Created by ryanh on 5/11/2026.
//

#include "../Board.h"
#include "../rng.h"
#include "Program/Events/ErrorHandler.h"



//Recursive function used to get all tiles that aren't mandatory for the exit.
std::vector<int> Board::findNotPath(const int index, std::vector<int>& c) const {
	if (index < 0)
		{ throwError("findNotPath","Index was negative","There's no magic path in between dimensions inside here, sorry."); }
	const Tile a = allTiles.at(index);
	if (!a.mainPath) { c.push_back(a.index); };

	//Recursion to duplicate.
	if (Tile::getS(a, allTiles).inBounds) { findNotPath(a.South, c); }
	if (Tile::getE(a, allTiles).inBounds) { findNotPath(a.East, c); }
	return c;
};

	//Generates bombs.
		//superBombType is 0 for none, 1 for 'replace normal bomb', 2 for 'place on main path'
void Board::generateBombs(const int bombTotal, const int superBombType) {
	if (bombTotal < 0)
		{ throwError("Board - generateBombs","","Negative bombs?\nI'm all out of antimatter, sorry."); }
	if (superBombType < 0 || superBombType > 3)
		{ throwError("Board - generateBombs", "superBombType was " + std::to_string(superBombType) + ",\nwhich is not a valid Superbomb type", "You might've meant to import a custom setting for this.\nYou called the vanilla function, sorry.");}

	//This feels wrong... defining a var, using itself to call a function...
	//Should be empty at the start, right? Never checked until finished, so... null pointer shouldn't be an issue?
	std::vector<int> notPath = findNotPath(1, notPath);
	const int x = size(notPath);

	//Checks if there's more bombs to be generated than available tiles to bomb.
	//If true, just makes all of them bombs.
	if (x <= bombTotal) {
		for (int y = 0; y < x; y++) {
			Tile a = allTiles.at(notPath[y]);
			a.isBomb = true;
			allBombs.push_back(a.index);
		};
	}
	else {
		notPath = fisherShuffle(notPath);
		for (int w = 0; w < bombTotal; w++) {
			Tile a = allTiles.at(notPath[w]);
			a.isBomb = true;
			allBombs.push_back(a.index);
		}
	};

	//Only 2 types currently, but I should probably make more later.
	if (superBombType == 1 && allBombs.size() > 0) {
		const int y = size(allBombs);
		Tile z = allTiles.at(allBombs[y]);
		z.isSuperBomb = true;
		z.obj = 2;
	};

	/*
	if (superBombType == 2 && mainPath.size() > 2 && allBombs.size() > 0) {
		bool safetyCheck = true;
		int y = szRng(mainPath);
		Tile z = allTiles.at(mainPath[y]);
		//Makes sure this isn't placed on the entrance or exit.
		while (safetyCheck) {
			if (!z.isExit && !z.isEntrance) {safetyCheck = false;}
			else {
				y = szRng(mainPath);
				z = allTiles.at(mainPath[y]);
			}
		};
		//Type 2 super bombs trick sensors and are always placed on the main path.
			//Yea... this one's mean...
			//Also memorable. Don't overuse.
		z.isBomb = false;
		z.isSuperBomb = true;
		z.obj = 2;
	};*/
};

//Mostly replaced by generateDepth, but I'll leave it in to see if I'll use it somewhere else.
std::vector<int> Board::ableToReach(const int index, std::vector<int>& c) const {
	if (index < 0) {
		throwError("Board - ableToReach",
			"Index was negative",
			"So, uh...\nGuess you can't reach that.\nWere you checking just to be sure?");
	}
	Tile a = allTiles.at(index);
	if (a.inBounds && !a.isBomb && !a.canReach) {
		a.canReach = true;
		c.push_back(a.index);
		ableToReach(a.North, c);
		ableToReach(a.NorthEast, c);
		ableToReach(a.East, c);
		ableToReach(a.SouthEast, c);
		ableToReach(a.South, c);
		ableToReach(a.SouthWest, c);
		ableToReach(a.West, c);
		ableToReach(a.NorthWest, c);
	}
	//ableToReach doesn't care about the return value during recursion
	return c;
}

//Improved ableToReach
void Board::generateDepth(const int index, const int depth) const {
	if (index < 0)
		{ throwError("Board - generateDepth","Index was negative.","This is used to place objects a set amount of tiles off the main path.\nSince you probably forgot by now."); }
	Tile a = allTiles.at(index);
	bool doWork = false;
	int adjustedDepth = depth;
	if (!a.freeSwitch
	&& !a.isBomb && !a.isSuperBomb) {
		a.freeSwitch = true;
		doWork = true;
		if (a.mainPath) { adjustedDepth = 0; }
	}

	if (a.freeSwitch && !a.mainPath && a.freeVar > depth
	&& !a.isBomb && !a.isSuperBomb)
		{ doWork = true; }

	if (doWork) {
		a.freeVar = adjustedDepth;
		const std::vector<int> allDirections = Tile::getAllDirections(a);
		for (int x = 0; x < allDirections.size(); x++) {
			Tile b = allTiles.at(allDirections[x]);
			generateDepth(b.index, adjustedDepth+1);
		}
	}
}


//Generates treasure set at random
void Board::generateTreasure(const int tA, const int tB, const int tC) const {
	if (tA < 0 || tB < 0)
		{ throwError("Board - generateTreasure","Negative input\nTreasure A: " + std::to_string(tA) + "\nTreasure B: " + std::to_string(tB) + "\nTreasure C: " + std::to_string(tC),"That doesn't...\nNot really how you expected that to work."); }

	std::vector<int> allSpaces;
	allSpaces = ableToReach(Entrance, allSpaces);
	fisherShuffle(allSpaces);
	const int y = size(allSpaces);
	const int z = tA + tB + tC;
	std::vector<int> allTreasures;
	for (int x = 0; x < z; x++) {
		if (x < tA) { allTreasures.push_back(3); }
		else if (x < tA + tB) { allTreasures.push_back(4); }
		else { allTreasures.push_back(5); }
	}

	//Doesn't matter which you run out of first; treasure or free spaces.
	//Just need to know which one you run out of first.
	int a;
	if (y > z) { a = z; }
	else { a = y; };

	//Chooses random tile & treasure, then removes both from possible selections.
	for (int x = 0; x < a; x++) {
		//rng from remaining total
		int j = random(y);
		//save the random tile chosen, then deletes the original.
		Tile k = allTiles.at(allSpaces[j]);
		allSpaces.erase(allSpaces.begin() + j);
		//Same as before, only for chosen objects.
		j = size(allTreasures);
		k.obj = allTreasures[j];
		allTreasures.erase(allTreasures.begin() + j);
	};
};

//Generates treasure, but higher tier treasure is placed further away from the main path.
void Board::generateTreasureToo(int tA, int tB, int tC) {
	if (tA < 0 || tB < 0 || tC < 0)
		{ throwError("Board - generateTreasureToo", "One of the treasure's was negative.\nTreasure A: " + std::to_string(tA) + "\nTreasure B: " + std::to_string(tB) + "\nTreasure C: "+ std::to_string(tC),"Soooo...\n(not very good news, huh?)"); }

	std::vector<int> t1;
	std::vector<int> t2;
	std::vector<int> t3;
	int allSpaces = allTiles.size();

	generateDepth(Entrance, 0);

	for (int x = 0; x < allSpaces; x++) {
		Tile a = allTiles.at(x);
		if (!a.isBomb && !a.isSuperBomb
			&& a.freeVar > 0 && !a.mainPath) {
			if (a.freeVar == 1) { t1.push_back(a.index); }
			if (a.freeVar == 2) { t2.push_back(a.index); }
			if (a.freeVar >= 3) { t3.push_back(a.index); }
		}
	}

	fisherShuffle(t1);
	fisherShuffle(t2);
	fisherShuffle(t3);
	allSpaces = t1.size();


	for (int x = 0; tA != 0 && x < allSpaces; x++) {
		allTiles.at(t1[x]).obj = 1;
		tA -= 1;
	}

	allSpaces = t2.size();

	for (int x = 0; tB != 0 && x < allSpaces; x++) {
		allTiles.at(t2[x]).obj = 2;
		tB -= 1;
	}

	const int allObj = tA + tB + tC;
	allSpaces = t3.size();


	for (int x = 0; x < allObj && x < allSpaces; x++) {
		Tile b = allTiles.at(t2[x]);
		if (tC > 0) {
			b.obj = 3;
			tC -= 1;
		}
		else if (tB > 0) {
			b.obj = 2;
			tB -= 1;
		}
		else if (tA > 0) {
			b.obj = 1;
			tA -= 1;
		}
	}
}