#pragma once
#include <vector>
#include "Tile.h"

#ifndef BOARD

#define BOARD

class Board;
//Secondary class for Board
//we want most of the vars to be public to be called and edited by Board commands



//Primary Class
class Board {

	int Length; //x
	int Height; //y

	//Easy way to call the entrance/exit without having to calculate it each time.
	int Entrance;
	int Exit;
	int playerLocation;

	//Saves various lists for the board.
	//Might be useful later; stored just in case.
	std::vector<Tile> allTiles;
	std::vector<Tile> mainPath;
	std::vector<Tile> allBombs;
	std::vector<Tile> allTreasure;
	Tile superBomb;
	bool superBombReveal;


	//Simple board disables diagonals.
	//Stick to 4 moves in early game.
	bool simple;

	//Each Board has a dedicated 'Out of Bounds' Tile.
		//To avoid checking null pointers
	Tile oOB;


	//Commands called during Board Generation

	static void generateTreasure(const Board& b, int tA, int tB);
	static void generatePath(Tile a, int direction, Board& b);
	static void GenerateBombs(int bombTotal, Board& b, int superBombType);
	static std::vector<int> ableToReach(int index, std::vector<int>& c, const std::vector<Tile> &allTiles);
	static bool exitOverHere(Tile a, int dir, const std::vector<Tile> &allTiles);
	static void handleExitLayer(Board& b, int dir, Tile a);
	//static void chooseNextPath(std::vector<Tile> allMoves);
	static std::vector<Tile> getMoves(Tile a, int direction, Board& b);
	static void expandExit(Tile ex, int dirExit, int side, const std::vector<Tile> &allTiles);
	static void setExit(int direction, int ln, int sh, Board& b);




public:

	std::vector<int> mechanics;

	Board(int l, int h);
	Board();


	static Board GeneratePresetBoard(int type, int direction, int difficulty);


	//Makes tiles for the board, and sets their index numbers
	static std::vector<Tile> makeTiles(int size, const Tile& oOB);





	//Retrieves a tile based on x,y coords,
	//Assumes allTiles is ordered like LinkBoard.
	static Tile getTile(int x, int y, Board b);


	//Countdown on superbomb.
	//TODO
//	static void startCountdown(Board b);


	//Handles code to reveal tile.
	//TODO
//	static void revealTile(Tile a, int state);

	//Used by minesweeper
	static int calculateDangerLevel(Tile a, const std::vector<Tile>& allTiles, bool complex);


	//These are used in Mechanics
	static int tryMovePlayer(int dir, Board b);
	static bool movePlayer(int dir, Board b);
	static void interact(int objPlaced, int objTile, Board b);
	static void interact(Tile a, Tile c, Board b);
	static void insertObject(int obj, int loc, const Board& b, bool force);
	static bool safetyCheck(int t, const Board& b);
};



#endif