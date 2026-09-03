#include "Program/Events/EventHandler.h"
#include "Program/Board/Mechanics.h"
#include "Program/Board/rng.h"
#include "Program/Events/ErrorHandler.h"



//Modified generateObjects to handle variable object ID.
void Board::generateObjects(const std::vector<int>& objectID, const std::vector<int>& amount) {
    const int sz1 = sz(objectID);
    if (sz1 != sz(amount)) {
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
    const int sz2 = sz(loc);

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
    simple = b.simple;

    int a = sz(b.allTiles);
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
    a = sz(freeSpot);
    const int c1 = sz(revealedBombs);
    const int c2 = sz(bombTypes);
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
    const int sz1 = sz(conveyorTiles);
    if (sz1 != sz(conveyorDirections)) {
        throwError("Mechanics - conveyor",
            "Number of conveyor titles declared does not match declared direction\nConveyor Tiles size: " + std::to_string(sz1) + "\nConveyor Directions size: " + std::to_string(sz(conveyorDirections)),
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
    const int sz1 = sz(flags);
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







