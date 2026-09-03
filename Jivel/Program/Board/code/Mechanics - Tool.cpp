#include "../Board.h"
#include "../Mechanics.h"


Tool::Tool(const int Cost, const int TargetType, const std::string& Name,
           const std::vector<std::string>& Sprites, const std::vector<Event>& Interact) {
    cost = Cost;
    targetingType = TargetType;
    name = Name;
    sprites =  Sprites;
    interact = Interact;
};

Tool::Tool() {
    cost = 0;
    targetingType = 0;
    name = "";
    sprites = std::vector<std::string>();
    interact = std::vector<Event>();
}


//Let's just list our plans for now.

//Mechanic 1: Toy.
    //Item you can toss in any adjacent square.
        //Reveals bombs.
        //Doesn't trigger superbomb.
        //Doesn't destroy treasure.
bool tossToy(Tile a) {
    if (a.isBomb && !a.isSuperBomb) { //Prevents rest of function if placed on a bomb.
        /*TODO: Destroy toy, reveal bomb.*/
        return false;
    };
    if (a.isSuperBomb) {
        /*TODO: Play hint sound*/
        return true;
    }

    /*TODO: Animation of placement, */
    return true;
}


//Mechanic 2: Minesweeper.
//Item you can place, says how many bombs are nearby.
//If placed on bomb, destroyed and reveals bomb.
//If placed on superbomb, starts countdown.
//If placed on treasure, destroys treasure.
bool Board::placeMinesweeper(const int a) {
    const int dangerLevel =   calculateDangerLevel(a);

    if (dangerLevel == 9) {
        /*TODO: set superbomb countdown, place and show '9'. */
        return true;
    }
    if (dangerLevel == 10) {
        /*TODO: animation for minesweeper being destroyed, reveal bomb.*/
        return false;
    }
    //Return in previous 'if' checks stops the function when any 'if' is met.

    /*TODO: Animate minesweeper placement, show danger level as number.*/
    return true;
};


//Mechanic 3: Pathfinder
//Show if adjacent tiles are on path to exit.
void findPath(Tile a, const std::vector<Tile>& allTiles, const int layer) {
    if (!a.isRevealed) {
        //TODO: animation handler
        a.isRevealed = true;
    }

    if (layer > 0) {
        findPath(allTiles.at(a.North), allTiles, layer - 1);
        findPath(allTiles.at(a.NorthEast), allTiles, layer - 1);
        findPath(allTiles.at(a.East), allTiles, layer - 1);
        findPath(allTiles.at(a.SouthEast), allTiles, layer - 1);
        findPath(allTiles.at(a.South), allTiles, layer - 1);
        findPath(allTiles.at(a.SouthWest), allTiles, layer - 1);
        findPath(allTiles.at(a.West), allTiles, layer - 1);
        findPath(allTiles.at(a.NorthWest), allTiles, layer - 1);
    }
}



