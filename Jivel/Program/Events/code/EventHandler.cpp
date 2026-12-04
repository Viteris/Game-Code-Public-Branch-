#include "../EventHandler.h"
#include "Program/Board/Mechanics.h"
#include "../../Board/Board.h"
#include <vector>
#include <string>
#include <map>
#include "../ErrorHandler.h"
#include "Program/Board/rng.h"


//What we need:
    //Be able to alter mechanics / world generation.
    //Run another function when a condition is met.
    //Mix multiple mechanics into one world.
    //Separate into different blocks, based on which mechanics they interact with.




Conditional::Conditional() {
    type = 0;
    redirect = -1;
    ifRedirect = -1;
    ID = -1;
}

Conditional::Conditional(const int type, const std::vector<std::string>& trigger) {
    this -> type = type;
    this -> trigger = trigger;
    redirect = -1;
    ifRedirect = -1;
    ID = -1;
}

Conditional::Conditional(const std::string& type, const std::vector<std::string>& trigger) {
    if (type == "IF")
        { this -> type = 1; }
    else if (type == "ELSE")
        { this -> type = 2; }
    else if (type == "FOR")
        { this -> type = 3; }
    else if (type == "WHILE")
        { this -> type = 4; }
    else {
        throwError("Conditional - Generate by string",
            "No conditional found",
            "Probably should've run 'isConditional' first.\nWait, all the methods that call this should...\nHow did you get here?!");
    }
    this -> trigger = trigger;
    redirect = -1;
    ifRedirect = -1;
    ID = -1;
}






//Force move player in a certain direction.
//Return function checks the result.
//0 is safe, 1 means bomb(normal), 2 means wall.
bool Board::movePlayer(const int dir) {
    const Tile current = allTiles.at(playerLocation);
    const Tile next = Tile::getDir(current, dir, allTiles);
    if (next.obj == 0) {
        playerLocation = next.index;
        /*TODO: Move animation*/
    }
    else
        { interact(0, next.obj); }

    return next.obj;
};

//Really basic 'attempt to move' object.
bool Board::moveObject(Tile t1, Tile t2) {

    if (t2.obj != 0) {return false;}

    t2.obj = t1.obj;
    t1.obj = 0;
    //TODO: send info to animation handler
    return true;
}

void EventHandler::parseFlags(const std::vector<std::string>& flags) {
    const int sz = size(flags);
    for (int x = 0; x < sz; ++x) {
        //TODO: Make flags. All of them.
    }
}

void EventHandler::parseCommands(InputStream commands) {
    std::string currentWord = commands.nextWord();

    while (currentWord != "END") {

        if (isLoop(currentWord)) {
            int a = formatLoop(commands, currentWord);
            //TODO: do something with "EVENT", std::to_string(a);

        }

        if (currentWord == "CALL") {

        }

        currentWord = commands.nextWord();
    }
}

//formatLoop does not care about line spacing, but converting the entire document would be a pain.
int EventHandler::formatLoop(InputStream commands, const std::string& startWord) {
    if (!isLoop(startWord))
    {
        throwError("LevelHandler - formatLoop",
            "Invalid command line " + std::to_string(commands.x) + ": " + startWord,
            "The only loops are if, else, while, and for.\nThis isn't even checking correct syntax,\nyou didn't even input a loop here.");
    }
    const std::string startX = std::to_string(commands.x);
    const std::string startY = std::to_string(commands.y);
    std::vector<std::vector<std::string>> nested;
    std::string currentWord = startWord;
    std::string endPhrase = "END" + startWord;
    std::vector<std::string> newCommand;
    newCommand.push_back(startWord);
    currentWord = commands.nextWord();

    while ((currentWord != endPhrase || nested.size() != 0) && commands.notEnd()) {
        if (currentWord == endPhrase) {
            const int a = generateEvent(newCommand);
            newCommand.clear();
            newCommand = nested.back();
            nested.pop_back();
            newCommand.push_back("EVENT");
            newCommand.push_back(std::to_string(a));
            endPhrase = "END" + newCommand.at(0);
        }
        else if (isLoop(currentWord))
            {
            nested.push_back(newCommand);
            newCommand.clear();
            newCommand.push_back(currentWord);
            endPhrase = "END" + currentWord;
        }
        else
            { newCommand.push_back(currentWord); }

        currentWord = commands.nextWord();
    }
    if (nested.size() != 0) {
        throwError("LevelHandler - formatLoop",
            "Nested loop missing end of loop phrase.\nOriginal loop: " +startWord + " - Line " + startX +
            ", Word " + startY + ".\nNested layer " + std::to_string(nested.size()) + ", missing " + endPhrase + ".",
            "Well... at least you know where to put it.\nYou probably just need to put it on the end of that layer.\nI don't know where that is. That's the problem.");
    }

    if (currentWord != endPhrase) {
        throwError("LevelHandler - formatLoop",
            "End of loop not found; missing " + endPhrase + " .\nOrigin: Line " + startX + ", Word " + startY + ".",
            "You gotta close the loops!\nHey, at least you know where the loop started.\nWhere should it end?");
    }

    if (newCommand.size() < 2) {
        throwError("LevelHandler - formatLoop",
            "...\nLine " + startX + ": " + startWord + " " + endPhrase + ".",
            "Look, you need to put something INSIDE the loop.\nYou probably put the code after the loop.\n...or you're just recording every error message.\nHi \" + getStreamingPlatform(user) + \".\"");
    }

    newCommand.push_back(endPhrase);
    return generateEvent(newCommand);
}


void Board::movementHandler(const std::vector<int>& plannedMoves) {

    std::vector<int> storedObjects;
    int sz = allTiles.size();
    for (int x = 0; x < sz; x++) {
        storedObjects.push_back(allTiles.at(x).obj);
    }
    sz = plannedMoves.size();
    for (int x = 0; x < sz; x+=2) {
        storedObjects.at(plannedMoves.at(x)) = 0;
    }
    for (int x = 0; x < sz; x+=2) {
        const int x1 = plannedMoves.at(x);
        const int x2 = plannedMoves.at(x+1);
        Tile t1 = allTiles.at(x1);
        Tile t2 = allTiles.at(x2);
        if (storedObjects.at(x2) == 0) {
            t1.obj = 0;
            t2.obj = storedObjects.at(x1);
            //TODO: Send info to animation handler
        }
        else {
            interact(t1.obj, t2.obj);
            //Or maybe x1 and x2... haven't coded interact yet.
        }
    }
};


Event::Event(const int trigger, const int target, const int payload) {
    this->target = target;
    this->payload = payload;

    additionalPayload = -1;
    moreInfo = "";
    moreTargetData = -1;
    freeVar = 0;
    freeString = "";
    ID = 0;

}
//Can attempt to unload an event that isn't running without throwing an error.
//Allows for interrupt to be a safety check
void EventHandler::interrupt(const int event) {
    int sz = eventInterrupt.size();
    int a = -1;
    for (int x = 0; x < sz; x++) {
        const Event& e = eventInterrupt.at(x);
        if (e.ID == event) {
            a = x;
            break;
        }
    }
    if (a == -1) {
        throwError("EventHandler - interrupt",
            "Interrupt event not found.",
            "Guess you didn't load it in this scene.\n        What's an interrupt?\nI don't know! You're supposed to define it!");
    }
    else {
        sz = runningEvents.size();
        for (int x = 0; x < sz; x++) {
            const Event& e = runningEvents.at(x);
            if (e.ID == event) {
                //TODO: figure out what info needs to be passed in here.
                startEvent(e);
            }
        }
    }


}

bool EventHandler::softStartEvent(const int event) {
    bool ret = false;
    int sz = size(runningEvents);
    for (int x = 0; x < sz; x++) {
        const Event& n = runningEvents.at(x);
        if (n.ID == event)
            { return ret; }
    }

    sz = unloadedEvents.size();

    for (int x = 0; x < sz; x++) {
        const Event& n = unloadedEvents.at(x);
        if (n.ID == event) {
            ret = true;
            startEvent(n);
            break;
        }
    }

    if (!ret)
        { throwError("EventHandler - softStartEvent",
            "Event not loaded in scene.\nUnable to run event.",
            "Huh, wonder why it's not loaded...\nWell, I have no clue what I'm supposed to do here!\n...Nothing! Yea, I'll do nothing."); }


    return ret;
}




void Event::safetyCheck(const int t, const Event& m) {

    if (t == 0 && m.additionalPayload == -1) {
        throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + + ".\n" + m.name + " needs additionalPayload, and the Red Team took ours! Protect the briefcase!\n...Whoops, wrong game. And mode. What were we doing again?\nOh right, crashing the game. Great job, baka!");
    }

    if (t == 1 && m.moreInfo == "") {
        throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + ".\n" + m.name + " needs moreInfo, baka. Maybe stop staring and pay attention!\nDid you forget to addInfo, or did you call the wrong command?");
    }

    if (t == 2 && m.moreTargetData == -1) {
        throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + + ".\n" + m.name + " needs moreTargetData, baka. How could you miss, it was right in front of you! ");
    }


    if (t < 0 || t > 36) {
        throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + m.name + " attempted to call function " + std::to_string(m.target) + ", which has no command.\nDouble check the command list, baka. You're out of bounds, red card!");
    }
}

void Board::safetyCheck(const int t) const {
    if (t < 0 || t > 36) {
        throwError("EventHandler - safetyCheck (Board)",
            "Board attempted do a safety check of " + std::to_string(t) + ", which has no command.",
            "\nHey, how're you?\nDon't get discouraged, we all make mistakes! Just keep trying 'till you get it!(newbox)No one's watching you fail. Except if you shipped it already.\nYou'd have to really mess up to let a Player see this message.");
    }
    if (allTiles.size() != 0) {
        throwError("EventHandler - safetyCheck (Board)",
            "Error: Failed safety check in callFunction. Attempted to initialize Tiles for a Board that already had Tiles.",
            "Make a new Board for this! Or use the command to delete Tiles if you want a custom one.");
    }
};

//I don't wanna have to put the entire class in every single statement...
void qCheck(const int t, const Event& m) {
    Event::safetyCheck(t, m);
}

void Event::addCheck(const Event& lv) {
    switch (lv.target) {

        //When combined with other function calls, we can completely rewrite a function.
        case 0: //Cancel the current (trigger) function.
            //TODO - add a check to every F***ING FUNCTION
            break;

        case 1: //Cancel all checks before this one
            //TODO
            break;

        case 2: //Cancel all checks after this one
            //TODO
            break;

        case 3: //Cancel EVERYTHING else.
            //TODO
            break;



        default:
            throw std::invalid_argument("Error: Invalid call in Level Mechanics.\n" + lv.name + " attempted to call function " + std::to_string(lv.target) + ", which has no command.");
    }
}

void Event::callFunction(const Event& lv, Board b) {

}

void Event::callFunction(const Event& lv) {
    //Index of (almost) every command in the program.
    switch (lv.payload) {

        //I'm going to start with what I know, I can sort later.
        //First trigger is for bombs!

        //Placing an object (Bomb, treasure, etc.)
        case 0:
          //TODO
          break;

        //Object interaction (take damage on bomb, gain energy from treasure, etc.)
        case 1:
            //TODO
            break;

        //Using item (Minesweeper, Scanner, etc.)
        case 2:
            //TODO
            break;

        //Checking Tile for (object)
        case 3:
            //TODO
            break;

        //Checking Tile's danger level
        case 4:
            //TODO
            break;

        //Checking vertical or horizontal danger level
        case 5:
            //TODO
            break;

        //Find reachable locations
        case 6:
            //TODO
            break;

        //Find all Tiles without (specific / any object) on them
        case 7:
            //TODO
            break;

        //Initial bomb placement
        case 8:
            //TODO
            break;

        //Initial treasure placement
        case 9:
            //TODO
            break;

        //Move an object
        case 10:
            //TODO
            break;

        //Timer
        case 11:
            //TODO
            break;

        //Move
        case 12:
            //TODO
            break;

        //Initial Board generation
        case 13:
            //TODO
            break;

        //Initial Tile generation
        case 14:
            //TODO
            break;

        //Make blank board
        case 15:
            //TODO
            break;

        //Get Tile
        case 16:
            //TODO
            break;

        //Make new Tile
        case 17:
            //TODO
            break;

        //Unlink Tile
        case 18:
            //TODO
            break;

        //Get Direction (Tile
        case 19:
            //TODO
            break;

        //Link Direction (Tile)
        case 20:
            //TODO
            break;

        //Move to next board
        case 21:
            //TODO
            break;

        //Generate level
        case 22:
            //TODO
            break;

        //End level
        case 23:
            //TODO
            break;

        //Load item (Unlocks for a level)
        case 24:
          //TODO
            break;

        //Add energy
        case 25:
            //TODO
            break;

        //Remove energy
        case 26:
            //TODO
            break;

        //Add sprite to screen
        case 27:
            //TODO
            break;

        //Animate exiting sprite
        case 28:
            //TODO
            break;

        //Remove sprite
        case 29:
            //TODO
            break;

        //Play music/sound
        case 30:
            //TODO
            break;

        //Stop music/sound
        case 31:
            //TODO
            break;

        //Make textbox
        case 32:
            //Text parser allows for commands to be called inside textbox
            //TODO
            break;

        //Create scene (mostly for textbox)
        case 33:
            //TODO
            break;

        //Create menu
        case 34:
            //TODO
            break;

        //Menu textbox (Runs code when selected)
        case 35:
            //TODO
            break;

        //Unlock (very vague/general category, but usually for menu.)
        case 36:
            //TODO
            break;

        default:
            throwError("EventHandler - callFunction",
                lv.name + " was set to call event " + std::to_string(lv.payload) + ", which is an invalid trigger.",
                "\nHey there, welcome to the crash screen.\nNo one's watching, right? Let's just take a moment to chill.\nDon't push too hard, get burnt out and you'll never come back.\nBetter to make slow, mediocre progress.\nTake a break. Or a nap.\nYour mind optimizes new skills while you sleep,\nand works on any problems still left unsolved.\nJust have it on your mind a bunch, and trust your brain!\nYou'll get it eventually!");
    }
}

InputStream::InputStream(const std::string& s) {
    x = 0;
    y = 0;
    addCommand(s);
}

void InputStream::addCommand(const std::string& command) {
    if (lines.size() == 0) {
        x = 0;
        y = 0;
        lines = separateLines(command);
    }
    else
        { unsortedStrings.push_back(command); }
}

std::string InputStream::nextWord() {
    if (x > totalLines) {
        throwError("InputStream - nextWord",
                "Index out of bounds.\nThe last line of command did not end the program.",
                "It should generate end commands automatically...\nAnd throw the error in whatever's calling nextWord.\nLet's figure out the source command!\nNull pointer, go!");
        return nullptr;
    }
    const std::vector<std::string>& line = lines.at(x);

    std::string ret = line.at(y);
    if (y >= thisLineLength) {
        x++;
        y = 0;
        thisLineLength = line.at(x).size();
    }
    else
        { y++; }

    return ret;
}

bool InputStream::notEnd() const {
    if (x >= lines.size() && y >= lines.at(x).size())
        { return false; }
    //else
    return true;
}



std::vector<std::vector<std::string>> separateLines(const std::string& a) {
    std::vector<std::vector<std::string>> ret;
    const auto sz = a.length();
    std::vector<std::string> currentLine;
    std::string currentWord = "";
    for (int x = 0; x < sz; x++) {
        char ch = a[x];
        //We skip repeat spaces, and all spaces before the first letter.
        if (ch == ' ') {
            if (currentWord.size() != 0) {
                currentLine.push_back(currentWord);
                currentWord = "";
            }
        }
        else {
            //All the potential
            if (ch >= 'A' && ch <= 'Z')
                { ch = tolower(ch); }
            if ((ch >= 'a' && ch <= 'z') ||
            (ch >= 0 && ch <= 9) ||
            ch == '(' || ch == ')' || ch == '/')
                { currentWord += ch; }

            if (ch == '\n') {
                currentLine.push_back(currentWord);
                ret.push_back(currentLine);
                currentLine.clear();
                currentWord = "";
            }
        }
    }


    return ret;
}

std::vector<std::string> separateWords(const std::string& a) {
    std::vector<std::string> ret;
    const auto sz = a.length();
    std::string currentWord = "";
    for (int x = 0; x < sz; x++) {
        char ch = a[x];
        if (ch == ' ' && currentWord.size() != 0) {
            ret.push_back(currentWord);
        }
        else {
            if (ch >= 'a' && ch <= 'z')
            { ch = tolower(ch); }
            if(ch >= 'A' && ch <= 'Z') {
                { currentWord += ch; }
            }
        }
    }
    return ret;
}

bool isLoop(const std::string& currentWord) {
    if (currentWord == "if" ||
    currentWord == "else" ||
    currentWord == "elseif" ||
    currentWord == "while" ||
    currentWord == "for")
        { return true; }
    //else
    return false;
}



bool comparesBool(const std::string& currentWord) {
    if (currentWord == "equals" ||
        currentWord == "and" ||
        currentWord == "or" ||
        currentWord == "not" ||
        currentWord == "else" ||
        currentWord == "nor" ||
        currentWord == "nand")
        { return true; }
    //else
    return false;
}




