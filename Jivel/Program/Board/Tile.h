#pragma once

#include <vector>
#ifndef TILE
#define TILE


class Tile {
	static void cornerNW(int position, int down, const std::vector<Tile>& allTiles);
	static void wallN(int position, int down, const std::vector<Tile>& allTiles);
	static void cornerNE(Tile a);
	static void wallW(int position, int down, const std::vector<Tile>& allTiles);
	static void center(int position, int down, const std::vector<Tile>& allTiles);
	static void wallE(Tile a);
	static void cornerSW(Tile a);
	static void wallS(Tile a);
	static void cornerSE(Tile a);

	static void linkEast(const Tile &a, Tile c);
	static void linkSouth(const Tile &a, Tile c, const std::vector<Tile> &allTiles);
	static void linkSouthEast(const Tile &a, Tile c, const std::vector<Tile> &allTiles);

public:
	static void link(const std::vector<Tile>& allTiles, int l, int h);
	static void unlinkTile(Tile a, std::vector<Tile> allTiles);



	    //Defined in Board
	static Tile getN(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getNE(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getE(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getSE(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getS(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getSW(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getW(const Tile& a, const std::vector<Tile> &allTiles);
	static Tile getNW(const Tile& a, const std::vector<Tile> &allTiles);
    static Tile getDir(const Tile& a, int dir, const std::vector<Tile> &allTiles);
    static void linkDir(Tile a, int dir, Tile c);

	explicit Tile();
	static Tile makeoOB();
	static std::vector<int> getAllDirections();


	//vars saved as part of the class
    int index;
    //every linked tile and index number.
	int North;
	int NorthEast;
	int East;
	int SouthEast;
	int South;
	int SouthWest;
	int West;
	int NorthWest;

    //object on tile
    //0 is blank, 1 is bomb, 2 is superbomb, 3-4 is treasure
		//Future gimmicks might add more, not something to code in here.
    int obj;

	//New addition. Let's there be more than one object.
	int hiddenObj;

    //x,y on the board.
    int x;
    int y;

    //Basic bools with self-explanatory titles.
    bool isExit;
    bool isEntrance;
    bool inBounds;
    bool isPlayer;
    bool isBomb;
    bool isSuperBomb;
	bool freeSwitch;
	int freeVar;
	std::vector<int> flags;

	//Planned to be flipped by Pathfinder
	bool pathReveal;

    //saved for now, might be important later.
    int wallType;
    bool mainPath;
    bool canReach;

	bool checkFlag(int ID) const;
	void copyInfo(const Tile& a);
};

constexpr int dirNorth = 1;
constexpr int dirNorthEast = 2;
constexpr int dirEast = 3;
constexpr int dirSouthEast = 4;
constexpr int dirSouth = 5;
constexpr int dirSouthWest = 6;
constexpr int dirWest = 7;
constexpr int dirNorthWest = 8;
constexpr int outOfBounds = 0;


#endif //TILE