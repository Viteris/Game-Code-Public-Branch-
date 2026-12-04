#include "Program/Events/EventHandler.h"
#include "Program/Board/rng.h"
#include "Program/Events/ErrorHandler.h"
#include "../Board.h"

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

	const int sz = size(allTiles);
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

//Modified generateObjects to handle variable object ID.
void Board::generateObjects(const std::vector<int>& objectID, const std::vector<int>& amount) {
    const int sz1 = size(objectID);
    if (sz1 != size(amount)) {
        throwError("Mechanics - generateObjects",
            "Object ID and 'amount of each object to generate' do not match",
            "Did you misunderstand the function?\nOr was something else supposed to generate these numbers for you?\nIt might've just done this out of order?");
    }

    //Making sure we don't place objects in the void, entrance, or exit.
    std::vector<int> removed;
    removed.push_back(0);
    removed.push_back(Entrance);
    removed.push_back(Exit);

    const std::vector<int> loc = getSetWithout(1, removed);
    const int sz2 = size(loc);

    //Checking where loop will eventually end (in the next loop).
    //Making sure we don't go out of bounds.
    int loop = 0;
    for (int x = 0; x < sz1; x++) {
        loop += amount.at(x);
    }
    if (sz2 < loop) {
        throwError("Mechanics - generateObjects",
            "Attempted to generate more objects than spaces exist on the board.\nTotal attempted object generation:　" + std::to_string(loop) + "\nSpaces on board: " + std::to_string(sz2),
            "I think you might be overusing the 'object' identification.\nRemember, objects can't stack!\nSee if a few of these can be changed into Tile flags.\n(In general, use flags. Objects are basically a very specific flag)");
    }

    loop = 0;

    fisherShuffle(loc);
    for (int x = 0; x < sz1; x++) {
        const int ID = objectID.at(x);
        const int objs = amount.at(x);
        for (int y = 0; y < objs; y++) {
            allTiles.at(loc.at(loop)).obj = ID;
            loop++;
        }
    }
}

void Board::bombTrigger(const int x, const int y, const int dir) const {
    //TODO: Send info to SceneHandler

}

//Inherit properties from a previous Board, but change the path through the level.
//Also has an option to add a 'perma unlock' collectable.
Board Board::Inheritance(const Board& b, int t3) {
    Length = b.Length;
    Height = b.Height;
    Entrance = b.Entrance;
    Exit = b.Exit;
    direction = b.direction;

    int a = size(b.allTiles);
    makeTiles(a);



    std::vector<int> bombTypes;
    std::vector<int> revealedBombs;
    int super = 0;
    bool superReveal = false;
    for (int x = 0; x < a; x++) {
        const Tile t = b.allTiles.at(b.allTreasure.at(x));
        Tile t2 = allTiles.at(t.index);

        if (t.pathReveal)
        { t2.pathReveal = true; }


        if (t.isSuperBomb) {
            super = t.obj;
            if (t.objReveal)
            { superReveal = true; }
        }
        else if (t.isBomb) {
            if (t.objReveal)
            { revealedBombs.push_back(t.obj); }
            else
            { bombTypes.push_back(t.obj); }
        }
        else if (t.obj != 0) {
            t2.obj = t.obj;
            t2.objReveal = t.objReveal;
            allTreasure.push_back(x);
        }
    }

    generatePath(allTiles.at(Entrance));
    std::vector<int> freeSpot;

    for (int x = 0; x < a; x++) {
        Tile t = allTiles.at(x);
        if (!t.mainPath && t.obj == 0)
        { freeSpot.push_back(x); }
    }

    fisherShuffle(freeSpot);
    a = size(freeSpot);
    const int c1 = size(revealedBombs);
    const int c2 = size(bombTypes);
    int limit = c1+c2+t3;
    int displace = t3;
    if (super != 0) {
        limit += 1;
        displace += 1;
    }

    //I don't know what to do if there's less free spaces than bombs...
    if (a > limit)
        { a = limit; }
    //else {}

    const int displace2 = displace + c1;

    for (int x = 0; x < a; x++) {
        Tile t = allTiles.at(freeSpot.at(x));
        if (x < displace) {
            if (x < t3)
                { t.obj = 3; }
            else {
                t.isSuperBomb = true;
                t.obj = super;
                if (superReveal)
                    { t.objReveal = true; }
            }
        }


        else if (x < displace2) {
            t.obj = revealedBombs.at(x-displace);
            t.objReveal = true;
            allBombs.push_back(x-displace);
        }
        else {
            t.obj = bombTypes.at(x-displace2);
            t.isBomb = true;
            allBombs.push_back(x-displace2);
        }
    }



    return *this;
}

Board Board::Inheritance(const Board& b) {
    return Inheritance(b, 0);
}

//This copies the objects at invocation.
//Allows the vector to be edited to plan future moves.
std::vector<int> Board::getAllObjects() const {
    std::vector<int> allObjects;
    int sz = allTiles.size();
    for (int x = 0; x < sz; x++) {
        allObjects.push_back(allTiles.at(x).obj);
    }
    return allObjects;
}

void Board::conveyor(const std::vector<int>& conveyorTiles, const std::vector<int>& conveyorDirections) {
    const int sz1 = size(conveyorTiles);
    if (sz1 != size(conveyorDirections)) {
        throwError("Mechanics - conveyor",
            "Number of conveyor titles declared does not match declared direction\nConveyor Tiles size: " + std::to_string(sz1) + "\nConveyor Directions size: " + std::to_string(size(conveyorDirections)),
            "Yes, you do need to declare which direction these go.\nThere is no default/undeclared direction.");
    }
    std::vector<int> allObjects = getAllObjects();
    for (int x = 0; x < sz1; x++) {
        Tile t1 = allTiles.at(x);
        Tile t2 = getDir(t1, conveyorDirections.at(x));
        allObjects.at(t1.index) = 0;
    }

    for (int x = 0; x < sz1; x++) {
        Tile t1 = allTiles.at(x);
        Tile t2 = Tile::getDir(t1, conveyorDirections.at(x),allTiles);
        if (allObjects.at(t2.index) == 0) {
            t2.obj = t1.obj;;
            allObjects.at(t2.index) = allObjects.at(t1.index);
            //TODO: Update MovementHandler
        }
        else
            { interact(t1.obj,allObjects.at(t2.index)); }
    }
}

bool Tile::checkFlag(const int ID) const {
    const int sz1 = size(flags);
    for (int z = 0; z < sz1; z++) {
        if (flags.at(z) == ID)
            { return true; }
    }
    return false;
}

//Variation of 'checkDangerLevel' that hides designated tiles
int Board::hideDangerLevel(const int ID, const bool vertical, const int loc) const {
    if (loc <= 0) {
        throwError("Mechanics - hideDangerLevel",
            "Attempted to check a row below or at zero.",
            "Look, row 1 starts at number 1.\nEveryone who hasn't taken college programming would think it starts at 1.\nAlso, 0 is used as the 'null' Out of Bounds Tile.");
    }
    int danger = 0;



    if (vertical) {
        const int loop = Height;
        int current = loc;
        for (int x = 0; x < loop; x++) {
            const Tile t = allTiles.at(current);
            if (t.isBomb && !t.checkFlag(ID))
                { danger += 1; }
            current += Length;
        }
    }
    else {
        const int loop = Length;
        int current = Length * loc;
        for (int x = 0; x < loop; x++) {
            const Tile t = allTiles.at(current);
            if (t.isBomb && !t.checkFlag(ID))
                { danger += 1; }
            current += 1;
        }
    }
    return danger;
}

//Variation for minesweeper
int Board::hideDangerLevel(const int ID, const int loc) const {
    int danger = 0;

    const Tile t = allTiles.at(loc);

    for (int x = 1; x <= 8; x++) {
        Tile t2 = getDir(t, x);
        if (t2.isBomb && !t2.checkFlag(ID))
            { danger += 1; }
    }
    return danger;
}

//These functions return an 'altered' board, without changing the underlying board.
Board Board::invert() const {
    Board b(Length, Height);
    b.allTiles.at(0) = allTiles.at(0);
    for (int y = 1; y < Height; y++) {
        const int y2 = Height - y + 1;
        for (int x = 0; x < Length; x++) {
            const int x2 = Length - x + 1;
            b.getTile(x2, y2).copyInfo(getTile(x, y));
        }
    }
    return b;
};

Board Board::mirrorX() const {
    Board b(Length, Height);
    b.allTiles.at(0) = allTiles.at(0);
    for (int y = 1; y < Height; y++) {
        for (int x = 0; x < Length; x++) {
            const int x2 = Length - x + 1;
            b.getTile(x2, y).copyInfo(getTile(x, y));
        }
    }
    return b;
};

Board Board::mirrorY() const {
    Board b(Length, Height);
    b.allTiles.at(0) = allTiles.at(0);
    for (int y = 1; y < Height; y++) {
        const int y2 = Height - y + 1;
        for (int x = 0; x < Length; x++) {
            b.getTile(x, y2).copyInfo(getTile(x, y));
        }
    }
    return b;
};

//This one is such a pain to visualize...
// x1, y1, maps to xend, y1
// x2, y1 maps to xend, y2
// x1, y2 maps to xend-1, y1

//1 2 3     7 4 1
//4 5 6     8 5 2
//7 8 9     9 6 3


Board Board::rotateRight() const {
    Board b(Height, Length);
    b.allTiles.at(0) = allTiles.at(0);
    for (int y = 1; y < Height; y++) {
        for (int x = 1; x < Length; x++) {
            const int y2 = Length - x + 1;
            b.getTile(y2, x).copyInfo(getTile(x, y));
        }
    }
    return b;
};


Board Board::rotateLeft() const {
    Board b(Height, Length);
    b.allTiles.at(0) = allTiles.at(0);
    for (int y = 1; y < Height; y++) {
        for (int x = 1; x < Length; x++) {
            const int x2 = Height - x + 1;
            b.getTile(y, x2).copyInfo(getTile(x, y));
        }
    }
    return b;
};

//Very basic pathfinding.
//Does not check tiles it approaches. Does not move object.
//Only gives a direction. That bring you towards the player.
int Board::pathToPlayer(const int x, const int y) const {
    const Tile dest = allTiles.at(playerLocation);
    const int targetX = dest.x;
    const int targetY = dest.y;

    const int distX = targetX - x;
    const int distY = targetY - y;

    const int checkX = abs(distX);
    const int checkY = abs(distY);

    if (checkX == 0 && checkY == 0) {
        throwError("Board - pathToPlayer",
            "Already at destination",
            "You're trying to pathfind to a tile you're already on?");
    }

    if (checkX == checkY) {
        if (x < 0) {
            if (y < 0)
                { return dirNorthWest; }

            return dirSouthWest;
        }


        if (y < 0)
            { return dirNorthEast; }

        return dirSouthEast;
    }

    if (checkX < checkY) {
        if (y < 0)
            { return dirNorth; }

        return dirSouth;
    }

    if (x < 0)
        { return dirWest; }
    return dirEast;
}


