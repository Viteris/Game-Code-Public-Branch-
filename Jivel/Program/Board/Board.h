#pragma once
#include <vector>
#include "Tile.h"

#ifndef BOARD

#define BOARD


class Board {


	int Length; //x
	int Height; //y

	//Easy way to call the entrance/exit without having to calculate it each time.
	int Entrance;
	int Exit;
	int playerLocation;
	std::vector<int> allBombs;
	std::vector<int> allTreasure;
	int direction;

	//Saves various lists for the board.
	//Might be useful later; stored just in case.
	std::vector<Tile> allTiles;
	std::vector<int> mainPath;







	//Commands called during Board Generation

	Tile getTile(int x, int y) const;
	Tile getTile(int x) const;
	Tile getDir(int t, int dir) const;
	Tile getDir(const Tile& t, int dir) const;
	void makeTiles(int size);
	void generateTreasure(int tA, int tB, int tC) const;
	std::vector<int> pathLoop(std::vector<int>& travelled, const std::vector<int>& currentPath, int current, int simpleChance);
	void makePath(int simpleChance);
	/* Ancient version of path generation.
	std::vector<int> shortenPath(const Tile &a, const std::vector<int>& tracker, bool complex) const;
	void generatePath(Tile a) const;
	void generateDepth(int index, int depth) const;
	std::vector<Tile> getMoves(int index) const;
	bool exitOverHere(int index) const;
	bool setExit(int ln, int sh);
	bool calculateDepth(const Tile& a) const;
	std::vector<int> findNotPath(int index, std::vector<int>& c) const;
	void handleExitLayer(Tile a) const;
	void expandExit(Tile ex, int side) const;
	static void chooseNextPath(std::vector<Tile> allMoves);
	*/
	void generateBombs(int bombTotal, int superBombType) ;
	int calculateDangerLevel(const Tile& t) const;
	int calculateDangerLevel(int t) const;
	std::vector<int> ableToReach(int index, std::vector<int>& c) const;
	void generateTreasureToo(int tA, int tB, int tC);
	static Board generateBoard(int x, int y, int direction, int bombs, int superBombType,
		int treasure1, int treasure2, int treasure3);






public:

	std::vector<int> mechanics;

	explicit Board(int l, int h);
	explicit Board();
	static Board GeneratePresetBoard(int type, int direction, int difficulty);

	int calculateDangerAcross(int t) const;
	int calculateDangerVertical(int t) const;



	//These are functions used in Events/Mechanics
		//I don't really view them as true Board commands, they're just event commands that need access to Board's private vars.
		//Main difference is that these functions have nothing to do with generating a board, only interacting with a completed board.
	bool placeMinesweeper(int a);
	static bool moveObject(Tile t1, Tile t2);
	void movementHandler(const std::vector<int>& plannedMoves);
	int tryMovePlayer(int dir);
	bool movePlayer(int dir);
	bool interact(int objPlaced, int objTile);
	void interact(Tile a, Tile c);
	void insertObject(int obj, int loc, bool force) const;
	void insertInteraction(int obj, int loc, bool noBlank);
	void safetyCheck(int t) const;
	static Board customBoardShape(int l, int h, const std::vector<bool>& img);
	void bombTrigger(int x, int y, int dir) const;
	Board Inheritance(const Board& b, int t3);
	Board Inheritance(const Board& b);
	std::vector<int> getAllObjects() const;
	void conveyor(const std::vector<int>& conveyorTiles, const std::vector<int>& conveyorDirections);
	int hideDangerLevel(int ID, bool vertical, int loc) const;
	int hideDangerLevel(int ID, int loc) const;
	void generateObjects(const std::vector<int>& objectID, const std::vector<int>& amount);
	Board invert() const;
	Board mirrorX() const;
	Board mirrorY() const;
	Board rotateLeft() const;
	Board rotateRight() const;
	int pathToPlayer(int x, int y) const;







	//Each Board has a dedicated 'Out of Bounds' Tile.
	//To avoid checking null pointers
	Tile oOB;

};





#endif