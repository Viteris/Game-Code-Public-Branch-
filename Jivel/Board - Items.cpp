//
// Created by ryanh on 5/11/2026.
//

#include "Board.h"
#include <iostream>
#include "rng.h"



	//Recursive function used in generateBombs to get all tiles that aren't mandatory for the exit.
std::vector<Tile> findNotPath(const int index, std::vector<Tile>& c, const std::vector<Tile> &allTiles) {
	const Tile a = allTiles.at(index);
	if (!a.mainPath) { c.push_back(a); };

	//Recursion to duplicate.
	if (Tile::getS(a, allTiles).inBounds) { c = findNotPath(a.South, c, allTiles); }
	if (Tile::getE(a, allTiles).inBounds) { c = findNotPath(a.East, c, allTiles); }
	return c;
};

	//Generates bombs.
		//superBombType is 0 for none, 1 for 'replace normal bomb', 2 for 'place on main path'
void Board::GenerateBombs(const int bombTotal, Board& b, const int superBombType) {

	//This feels wrong... defining a var, using itself to call a function...
	//Should be empty at the start, right? Never checked until finished, so... null pointer shouldn't be an issue?
	std::vector<Tile> notPath = findNotPath(1, notPath, b.allTiles);
	int x = rng::szRng(notPath);

	//Checks if there's more bombs to be generated than available tiles to bomb.
	//If true, just makes all of them bombs.
	if (x <= bombTotal) {
		for (int y = 0; y < x; y++) {
			notPath[y].isBomb = true;
			b.allBombs.push_back(notPath[y]);
		};
	}
	else {
		notPath = rng::fisherShuffle(notPath);
		for (int w = 0; w < bombTotal; w++) {
			notPath[w].isBomb = true;
			b.allBombs.push_back(notPath[w]);
		}
	};

	//Only 2 types currently, but I should probably make more later.
	if (superBombType == 1) {
		const int y = rng::szRng(b.allBombs);
		Tile z = b.allBombs[y];
		z.isSuperBomb = true;
		z.obj = 2;
		b.superBomb = z;
	};

	if (superBombType == 2) {
		bool safetyCheck = true;
		int y = rng::szRng(b.mainPath);
		Tile z = b.mainPath[y];
		//Makes sure this isn't placed on the entrance or exit.
		while (safetyCheck) {
			if (!z.isExit && !z.isEntrance) {safetyCheck = false;}
			else {
				y = rng::szRng(b.mainPath);
				z = b.mainPath[y];
			}
		};
		//Type 2 super bombs trick sensors and are always placed on the main path.
			//Yea... this one's mean...
			//Also memorable. Don't overuse.
		z.isBomb = false;
		z.isSuperBomb = true;
		z.obj = 2;
		b.superBomb = z;

	};
};

std::vector<int> Board::ableToReach(const int index, std::vector<int>& c, const std::vector<Tile> &allTiles) {
	Tile a = allTiles.at(index);
	if (a.inBounds && !a.isBomb && !a.canReach) {
		a.canReach = true;
		c.push_back(a.index);
		ableToReach(a.North, c, allTiles);
		ableToReach(a.NorthEast, c, allTiles);
		ableToReach(a.East, c, allTiles);
		ableToReach(a.SouthEast, c, allTiles);
		ableToReach(a.South, c, allTiles);
		ableToReach(a.SouthWest, c, allTiles);
		ableToReach(a.West, c, allTiles);
		ableToReach(a.NorthWest, c, allTiles);
	}
	//ableToReach doesn't care about the return value during recursion
	return c;
}


//Generates a set amount of Treasure a and Treasure b for Board b
void Board::generateTreasure(const Board& b, const int tA, const int tB) {

	std::vector<int> allSpaces;
	allSpaces = ableToReach(b.Entrance, allSpaces, b.allTiles);
	rng::fisherShuffle(allSpaces);
	const int y = rng::szRng(allSpaces);
	const int z = tA + tB;
	std::vector<int> allTreasures;
	for (int x = 0; x < z; x++) {
		//Leaves possibility open to add more than two types of treasure.
		//Or any other type of object.
			//make the next check tA+tB,
		if (x < tA) { allTreasures.push_back(3); }
		else { allTreasures.push_back(4); }
	}

	//Doesn't matter which you run out of first; treasure or free spaces.
	//Just need to know which one you run out of first.
	int a;
	if (y > z) { a = z; }
	else { a = y; };

	//Chooses random tile & treasure, then removes both from possible selections.
	for (int x = 0; x < a; x++) {
		//rng from remaining total
		int j = rng::random(y);
		//save the random tile chosen, then deletes the original.
		Tile k = b.allTiles.at(allSpaces[j]);
		allSpaces.erase(allSpaces.begin() + j);
		//Same as before, only for chosen objects.
		j = rng::szRng(allTreasures);
		k.obj = allTreasures[j];
		allTreasures.erase(allTreasures.begin() + j);
	};
};
