//
// Created by ryanh on 8/19/2026.
//

#include "../LevelHandler.h"
#include "../rng.h"
#include "Program/Events/ErrorHandler.h"

LevelHandler::LevelHandler() {
    playerBoard = 0;
    levelTotal = 0;
    energy = 0;
    slurry = 0;
}

int LevelHandler::getID(const std::string& obj) const {
    const int objList = size(assignedObjectVals);
    for (int x = 0; x < objList; ++x) {
        if (objects[x] == obj)
            { return assignedObjectVals[x]; }
    }

    throwError("LevelHandler - getID",
        "Attempted to get the ID for object " + obj + ",\nwhich is not loaded.",
        "This means you didn't include the flag to load this object into the level.\n(I certainly hope this error is from a mod that assumed " + obj +" would be in the base functions...)\nWorld specific mechanics are not loaded by default.");
    return 0;


}


bool LevelHandler::notAlreadyLoaded(const std::string& obj) {
    const int sz = obj.size();
    for (int x = 0; x < sz; ++x) {
        if (objects[x] == obj)
            { return false; }
    }
    return true;
}

//Prepare the next level
void LevelHandler::preload() {
    //TODO
}

