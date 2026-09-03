

#pragma once
#include <iostream>
#include "Board.h"

#ifndef Mechanics
#define Mechanics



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
    int targetType;
    int ID;
    std::string sprite;

public:
    Tool(int price, int target, int index, const std::string& image);
};

/* Every single mechanic
* We need to list every possible place to insert new code into.
 * 1. Alter tool / create new tool?
 * 2. Alter tile interaction / add additional interaction
 * 3. Move objects / create new objects
 * 4. Board generation?
 * 5. Remove/Destroy objects, tiles, etc.
 *
 *
 * I'll just start adding in the functionality and alter/add as needed.
 */

class Conditional {
    //I need to work on a way to make this cover all possible conditionals...
    //Might be placeholder for now.
    int type;

    //Trigger is when this conditional starts.
    int trigger;

public:
    Conditional(int type, int target);
};

class Mechanic {

    std::string name;
    int trigger;
    int target;
    int payload;

    int additionalPayload;
    std::string moreInfo;
    int moreTargetData;

public:
    Mechanic(int trigger, int target, int payload);

    static void addPayload(int p, Mechanic m);
    static void addInfo(const std::string& i, Mechanic m);
    static void addTargetData(int t, Mechanic m);
    static bool safetyCheck(int t, const Mechanic& m);
    static auto callFunction(const Mechanic& lv, const Board& b);
    static void addCheck(const Mechanic& lv);



};

//Unique tile mechanics
class ModdedTile {
    int ID;
    std::string sprite;
    Mechanic logic;



    public:


    ModdedTile(std::string image);
};

void handleTool(Tool t);

Tool Toy(1, 1, 0, "TODO");
Tool Minesweeper(2, 2, 1, "TODO");
Tool Pathfinder(2,1,2, "TODO");




#endif //Mechanics