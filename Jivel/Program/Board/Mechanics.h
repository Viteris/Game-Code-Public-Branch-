



#pragma once
#include <iostream>
#include <Program/Events/EventHandler.h>

#ifndef Mechs
#define Mechs

//Tools saved on the toolbar.
//Something needs to be the lowest function that other functions import.
//Actual code is saved in every other object.
class Tool {

    //Cost to use tool
    int cost;

    //How does this tool target.
    //0: Autoplay. No target selected.
    //1: Adjacent. Able to target Tiles adjacent to current Tile.
    //2. Global. Able to target any Tile.
    //3. Custom?
    int targetingType;
    std::string name;
    std::vector <std::string> sprites;
    std::vector <Event> interact;

public:
    explicit Tool(int Cost, int TargetType, const std::string& Name, const std::vector<std::string>& Sprites, const std::vector <Event>& Interact);
    explicit Tool();
};

void handleTool(Tool t);

Tool Toy;
Tool Minesweeper;
Tool Pathfinder;





#endif