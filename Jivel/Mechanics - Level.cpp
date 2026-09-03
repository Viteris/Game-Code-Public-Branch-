#include "Mechanics.h"
#include "Board.h"
#include <vector>
#include <string>


//What we need:
    //Be able to alter mechanics / world generation.
    //Run another function when a condition is met.
    //Mix multiple mechanics into one world.
    //Separate into different blocks, based on which mechanics they interact with.


//Extra object type.
    //Needs object ID,
    //ability to be inserted into GenerateTreasure,
    //and to run code of a different section.
void additionalObjects() {

};



//Extra enemy type
//TODO: to change bombs in Board to allow for multiple bomb types.
//Needs bomb ID,
//unique code interactions
void additionalBomb() {

};



//Extra Tile type.
//Not sure where I'm going to put the stuff for this.
//Tile is massive and a little bloated.
void additionalTile() {

};



//Code blocks each mechanic calls.
//Let's include an ID to easily call each function.



//ID 0
//Force move player in a certain direction.
//Return function checks the result.
//0 is safe, 1 means bomb(normal), 2 means wall.
bool Board::movePlayer(const int dir, Board b) {
    const Tile current = b.allTiles.at(b.playerLocation);
    const Tile next = Tile::getDir(current, dir, b.allTiles);
    if (next.obj == 0) {
        b.playerLocation = next.index;
        /*TODO: Move animation*/
    }
    else {
        Board::interact(0, next.obj, b);
    }

    return next.obj;
};

//Really basic 'attempt to move' object.
bool Board:: moveObject(Tile t1, Tile t2) {

    if (t2.obj != 0) {return false;}

    t2.obj = t1.obj;
    t1.obj = 0;
    //TODO: send info to animation handler
    return true;
}



void Board::movementHandler(std::vector<Tile> tiles, const std::vector<int>& plannedMoves) {

    //
    std::vector<int> failedMoves;

    for (int x = 0; x < plannedMoves.size(); x++) {
        Tile t1 = tiles.at(x);
        Tile t2 = tiles.at(x+1);
        if (!moveObject(t1, t2)) {
            failedMoves.push_back(x);
            failedMoves.push_back(x+1);
            failedMoves.push_back(t1.obj);
            t1.obj = 0;
        }
        //TODO: send info to animation handler

        //Kinda annoying to iterate by 2 instead of 1.
        //Leaving an extra x++ in the loop is easier.
        x++;
    }

    //We try ONE more time, now that every object that's going to move has been cleared.
    //Setting the object back at the original location is a good catch in case it fails this time too.
    for (int x = 0; x < failedMoves.size(); x++) {
        Tile t1 = tiles.at(failedMoves.at(x));
        Tile t2 = tiles.at(failedMoves.at(x+1));
        t1.obj = failedMoves.at(x+2);

        !moveObject(t1, t2);
        x++;
        x++;
    }
};


Mechanic::Mechanic(const int trigger, const int target, const int payload) {
    this->trigger = trigger;
    this->target = target;
    this->payload = payload;

    additionalPayload = -1;
    moreInfo = "";
    moreTargetData = -1;
}

void Mechanic::addPayload(const int p, Mechanic m) {
    m.additionalPayload = p;
}

void Mechanic::addInfo(const std::string& i, Mechanic m) {
    m.moreInfo = i;
}

void Mechanic::addTargetData(const int t, Mechanic m) {
    m.moreTargetData = t;
}


bool Mechanic::safetyCheck(const int t, const Mechanic& m) {

    if (t == 0) {
        if (m.additionalPayload != -1) {return true;}
        else {
            throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + + ".\n" + m.name + " needs additionalPayload, and the Red Team took ours! Protect the briefcase!\n...Whoops, wrong game. And mode. What were we doing again?\nOh right, crashing the game. Great job, baka!");
            return false;
        }
    }

    if (t == 1) {
        if (m.moreInfo != "") {return true;}
        else {
            throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + ".\n" + m.name + " needs moreInfo, baka. Maybe stop staring and pay attention!\nDid you forget to addInfo, or did you call the wrong command?");
            return false;
        }
    }

    if (t == 2) {
        if (m.moreTargetData != -1) {return true;}
        else {
            throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + + ".\n" + m.name + " needs moreTargetData, baka. How could you miss, it was right in front of you! ");
            return false;
        }
    }


    throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + ", which has no command.\nDouble check the command list, baka. You're out of bounds, red card!");
}

bool Board::safetyCheck(const int t, const Board& b) {
    if (t == 0) {
        if (b.allTiles.size() != 0) {
            throw std::invalid_argument("Error: Failed safety check in callFunction. Attempted to initialize Tiles for a Board that already had Tiles.\nMake a new Board for this! Or use the command to delete Tiles if you want a custom one.");
            return false;
        }
        return true;
    }


    throw std::invalid_argument("Error: Invalid call in Board Mechanics.\nBoard attempted do a safety check of " + std::to_string(t) + ", which has no command.\nHey, how're you? Don't get discouraged, we all make mistakes! Just keep trying 'till you get it!\nNo one's watching you fail. Except if you shipped it already. You'd have to really mess up to let a Player see this message.");
    return false;
};

//I don't wanna have to put the entire class in every single statement...
void qCheck(const int t, const Mechanic& m) {
    Mechanic::safetyCheck(t, m);
}

//Or use a different shortcut. It's fine to overload the function, I'll just put a second one in.
void qCheck(const int t, const Board& b) {
    Board::safetyCheck(t, b);
}

auto Mechanic::callFunction(const Mechanic& lv, const Board& b) {
    switch (lv.target) {

        //When combined with other function calls, we can completely rewrite a function.
        case 0: //Cancel the current (trigger) function.
            //TODO - add a check to every F***ING FUNCTION
            break;


        case 1: //Initialize tiles for a board.
          //TODO

        case 5: //Add an object to the map (if open)
            qCheck(2, lv);
            Board::insertObject(lv.payload, lv.moreTargetData, b, false);
            break;

        case 6: //Replace an object on map (force)
            qCheck(2, lv);
            Board::insertObject(lv.payload, lv.moreTargetData, b, true);
            break;

        case 7: //interact
            qCheck(2, lv);


        default:
            throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + lv.name + " attempted to call function " + std::to_string(lv.target) + ", which has no command.");
    }
}


void Mechanic::addCheck(const Mechanic& lv) {
    //Places to trigger callFunction!
    //I'll sort by sets of 10, so not every int will have a command.
    switch (lv.trigger) {

        //I'm going to start with what I know, I can sort later.
        //First trigger is for bombs!

        //bomb placement
        case 0:
          //TODO
          break;

        //superBomb placement
        case 1:
            //TODO
            break;

        //Interact with bomb (Zero means player!)
        case 2:
            //TODO
            break;

        //Interact with superBomb (same as before)
        case 3:
            //TODO
            break;

        //Running command dangerLevel (Minesweeper)
        case 4:
            //TODO
            break;

        //Running scanner command (also TODO)
        case 5:
            //TODO
            break;

        case 6:



        default:
            throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + lv.name + " was set to trigger at " + std::to_string(lv.trigger) + ", which is an invalid trigger.\nHey there, welcome to the crash screen. No one's watching, right? Let's just take a moment to chill.\nDon't push too hard, get burnt out and you'll never come back. Better to make slow, mediocre progress.\nTake a break. Or a nap. Your mind optimizes new skills while you sleep, and works on any problems still left unsolved. Just have it on your mind a bunch, and trust your brain! You'll get it eventually!");
    }
}

void Board::insertObject(const int obj, const int loc, const Board& b, const bool force) {
    Tile t = b.allTiles.at(loc);
    if (force || t.obj == 0) {t.obj = obj;}
};
