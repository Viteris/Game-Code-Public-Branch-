#pragma once
#include "Board.h"
#include "Program/Events/EventHandler.h"

#ifndef JIVEL_LEVELHANDLER_H
#define JIVEL_LEVELHANDLER_H



class LevelHandler {

    int playerBoard;
    int levelTotal;
    int energy;
    int slurry;
    std::vector<Board> allBoards;
    std::vector<std::string> objects;
    std::vector<int> assignedObjectVals;
    std::vector<std::string> flags;

    bool notAlreadyLoaded(const std::string& obj);






public:
    LevelHandler();
    void preload ();
    int getID(const std::string& obj) const;
    void addNewFlag(std::string name);




    //Flag specific functions.
    void inheritBoard(Board b);
    void goBackHome();
};




#endif //JIVEL_LEVELHANDLER_H