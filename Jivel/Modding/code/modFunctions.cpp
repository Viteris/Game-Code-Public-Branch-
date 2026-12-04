
#include "../modFunctions.h"
#include <string>
#include "../../Program/Events/ErrorHandler.h"

//We're going to make a 'mod programmer' that interprets a text file.
//Lining up the syntax is important; expand as functions expand.

//Step 1: have a master list that determines which text files are called / defines order?
    //Include line to stop reading further until a specific command is called / bool flipped.
    //Make an int version to allow for code jumping?
    //Allows for complex custom worlds and levels
//Step 2: Run down list of commands


//Might as well have these easily edited.
//This way, I don't have to worry about find+replace if I want a new name.
std::string tempFileName = "Wacky-TempFile-DumbNameToNotDeleteUserData.txt";
std::string modMasterName = "ModManager.txt";

//TODO: make mod UI screen
void startModManager() {
    std::ifstream Manager(modMasterName);
    std::string text;
    //The first 3 lines of the text file are discarded as junk data.
    //Allows for file titles and comments at the start.
    for (int x = 0; x < 4; x++) {getline(Manager, text);}
    text = safeInput(text);
    //Picky about spacing; can't have an extra space at the end.
    if (text != "START") {
        //Form a message saying "Mod Manager not detected. Initialize new Mod Manager?"
        Manager.close();
        //Give user option to exit function now.
        /*Code exit condition here.*/

        //If they don't, we wipe the mod manager.
        std::remove(modMasterName.c_str());
        std::ofstream newManager(modMasterName);
        newManager << "START";
        //TODO: Other code involved in mod manager
    }
    else {
        std::ifstream name(text);
        std::string checkStart;
        getline(name, checkStart);
        if (checkStart == "START") {
            //List mods to select
            //When clicked on, run start(text);
        }
    };
    Manager.close();
};

//Starts loading a new mod
void start(const std::string& modName) {
    std::ifstream mod(modName);
    std::string text;
    for (int x = 0; x < 4; x++) {getline(mod, text);}
    if (text != "START") {
        //ERROR: Mod not found.
        mod.close();
        //Deletes mod name from manager if file is invalid
        removeReference(modMasterName, modName);
        return;
    }


}

//Deletes every instance of a specific string.
//Can't act as a word filter, this is VERY specific.
bool removeReference(const std::string& fileName, const std::string& line) {
    std::ifstream file(fileName);
    std::remove (tempFileName.c_str());
    std:: ofstream file2(tempFileName);
    std::string text;
    bool foundLine = false;
    while(getline(file,text)) {
        if (text != line) {
            file2 << text;
            file2 << "\n";
        }
        else {foundLine = true;}
    }
    std::remove (fileName.c_str());
    std::rename (tempFileName.c_str(), fileName.c_str());
    return foundLine;
}

//Basically the same function as removeReference.
void removeLine(const std::string &fileName, const int line) {
    std::ifstream file(fileName);
    std::remove (tempFileName.c_str());
    std::ofstream file2(tempFileName);
    std::string text;
    int x = 0;
    while (file.peek() != EOF) {
        x++;
        getline(file,text);
        if (x != line) {
            file2 << text;
            file2 << "\n";
        }
    }
    std::remove (fileName.c_str());
    std::rename (tempFileName.c_str(), fileName.c_str());
}

//Search the stream for the next function.
int checkForFunction(std::ifstream& file) {
    std::string text;
    int ret = 0;

    while (file.peek() != EOF) {
        getline(file, text);

        if (text == "START") {
            ret = 1;
            return ret;
        }
        if (text == "END") {
            ret = 2;
            return ret;
        }
        if (text == "TITLE START") {
            ret = 3;
            createTitle(file);
            return ret;
        }
    }


    return ret;
}



//
void createScreen(std::ifstream& mod) {
    std::string text;
    getline(mod, text);
    std::string temp;
    //Line 1: Background image.
    while (text != "END TITLE") {
        loadSprite(text);
    }

}

void loadSprite(const std::string& fileName) {
    /*
     * Code to load sprite.
     */
}



//Allows code handling functions to ignore improper spaces and capitalization.
//This stuff can REALLY piss users off, and we don't actually care about any of it being proper.
std::string safeInput(std::fstream file) {
    std::string ret;
    std::string text;
    getline(file, text);
    const auto sz = text.length();
    bool space = false;
    bool textStart = false;
    for (int x = 0; x < sz; x++) {
        char ch = text[x];
        //We skip repeat spaces, and all spaces before the first letter.
        if (ch == ' ' && textStart == true) {
            space = true;
            textStart = false;
        }
        if (ch >= 'A' && ch <= 'Z') {
            ch = tolower(ch);
        }
        if((ch >= 'a' && ch <= 'z') ||
            (ch >= 0 && ch <= 9) ||
            ch == '(' || ch == ')' ||
            ch == '/') {
            if (space) {
                space = false;
                ret = ret + " " + ch;
            }
            else
                { ret = ret + ch; }
            textStart = true;
        }
    }
    return ret;
}




Board Board::customBoardShape(const int l, const int h, const std::vector<bool>& img) {
    const int sz = img.size();
    if (l*h != sz) {
        throwError("modFunctions - customBoardShape",
        ".\nThe sizes provided did not match; length " + std::to_string(l) + " and height " + std::to_string(h) + "\nwere given with a board of size " + std::to_string(sz) + ".",
        "These need to be the same size;\nwe need to know where to map everything."); }
    if (l <= 0 || h <= 0 || sz <= 0) {
        throwError("modFunctions - customBoardShape",
            "\nOne input provided was at or below zero.\nInputs:\nLength " + std::to_string(l) + ",\nHeight " + std::to_string(h) + ",\nand size " + std::to_string(sz) + ".",
            "Well, it didn't trigger the last check...\nSo good job on getting the math right!\nThe sizes are equal, great!");
    }

    Board b = Board(l,h);
    const std::vector<Tile> allTiles = b.allTiles;
    for (int x = 0; x < sz; x++) {
        if (!img[x])
            { Tile::unlinkTile(allTiles.at(x), allTiles); }
    }
    return b;
}
