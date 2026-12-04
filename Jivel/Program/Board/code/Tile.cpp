#include "../Board.h"
#include <vector>
//Merges all .cpp files into main .cpp
#include "../code/Tile - Link.cpp"





Tile::Tile() {
	//0 on the list is our OoB Tile.
	North = 0;
	NorthEast = 0;
	East = 0;
	SouthEast = 0;
	South = 0;
	SouthWest = 0;
	West = 0;
	NorthWest = 0;

	index = 0;
	obj = 0;
	x = 0;
	y = 0;
	pathReveal = false;
	objReveal = false;
	isEntrance = false;
	isExit = false;
	isPlayer = false;
	isBomb = false;
	isSuperBomb = false;
	freeSwitch = false;
	freeVar = 0;
	inBounds = true;
	wallType = 9;
	mainPath = false;
	canReach = false;

};

//Will replace null pointers later
Tile Tile::makeoOB() {
	auto a = Tile();
	a.inBounds = false;

	return a;
}


//TODO: Remove pointers, update to index
//Unlinks a Tile from every surrounding Tile.
void Tile::unlinkTile(Tile a, std::vector<Tile> allTiles) {

	a.wallType = 0;
	//Not changing x, y, or index number
		//

	Tile c = allTiles.at(a.North);
	a.North = 0;
	c.South = 0;

	c = allTiles.at(a.NorthEast);
	a.NorthEast = 0;
	c.SouthWest = 0;

	c = allTiles.at(a.East);
	a.East = 0;
	c.West = 0;

	c = allTiles.at(a.SouthEast);
	a.SouthEast = 0;
	c.NorthWest = 0;

	c = allTiles.at(a.South);
	a.South = 0;
	c.North = 0;

	c = allTiles.at(a.SouthWest);
	a.SouthWest = 0;
	c.NorthEast = 0;

	c = allTiles.at(a.West);
	a.West = 0;
	c.East = 0;

	c = allTiles.at(a.NorthWest);
	a.SouthEast = 0;
	c.SouthEast = 0;
};

Tile Tile::getN(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.North);}
Tile Tile::getNE(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.NorthEast);}
Tile Tile::getE(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.East);}
Tile Tile::getSE(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.SouthEast);}
Tile Tile::getS(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.South);}
Tile Tile::getSW(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.SouthWest);}
Tile Tile::getW(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.West);}
Tile Tile::getNW(const Tile& a, const std::vector<Tile> &allTiles) {return allTiles.at(a.NorthWest);}

//Not used too much; the Board version requires fewer inputs.
Tile Tile::getTile(const int x, const int y, const int length, const std::vector<Tile> &allTiles) {
	const int loc = y*length + x;
	return allTiles.at(loc);
}

std::vector<int> Tile::getAllDirections(const Tile& a) {
	std::vector<int> allDirections;
	allDirections.push_back(a.North);
	allDirections.push_back(a.NorthEast);
	allDirections.push_back(a.East);
	allDirections.push_back(a.SouthEast);
	allDirections.push_back(a.South);
	allDirections.push_back(a.SouthWest);
	allDirections.push_back(a.West);
	allDirections.push_back(a.NorthWest);
	return allDirections;
}

//Copies every part of a tile, except tile location.
//Links and index rarely need to be copied.
void Tile::copyInfo(const Tile& a) {
	obj = a.obj;
	flags = a.flags;
	isExit = a.isExit;
	isEntrance = a.isEntrance;
	inBounds = a.inBounds;
	isPlayer = a.isPlayer;
	isBomb = a.isBomb;
	isSuperBomb = a.isSuperBomb;
	pathReveal = a.pathReveal;
	objReveal = a.objReveal;
	mainPath = a.mainPath;
	canReach = a.canReach;
	freeSwitch = a.freeSwitch;
	freeVar = a.freeVar;
}

