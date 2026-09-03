#include "Board.h"
#include "Mechanics.h"
#include <iostream>


//Let's just list our plans for now.



//Mechanic 1: Toy.
    //Item you can toss in any adjacent square.
        //Reveals bombs.
        //Doesn't trigger superbomb.
        //Doesn't destroy treasure.
bool tossToy(Tile a) {
    if (a.isBomb && !a.isSuperBomb) { //Prevents rest of function if placed on a bomb.
        /*TODO: Destroy toy, reveal bomb.*/
        a.bombReveal = true;
        return false;
    };
    if (a.isSuperBomb) {
        /*TODO: Play hint sound*/
        return true;
    }

    /*TODO: Animation of placement, */
    return true;
}

Tool::Tool(const int price, const int target, const int index, const std::string& image) {
    cost = price;
    targetType = target;
    ID = index;
    sprite = image;
};






//Mechanic 2: Minesweeper.
//Item you can place, says how many bombs are nearby.
//If placed on bomb, destroyed and reveals bomb.
//If placed on superbomb, starts countdown.
//If placed on treasure, destroys treasure.
bool placeMinesweeper(const Tile& a, const std::vector<Tile>& allTiles, const bool& complex) {		//Yes the inputs are just getDangerLevel.
    const int dangerLevel =   Board::calculateDangerLevel(a, allTiles, complex);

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
