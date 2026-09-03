
#pragma once
#include "Program/Board/Board.h"
#include "Program/Events/Sprites.h"
#include <map>

#ifndef Events
#define Events






class Conditional {

public:
    //I need to work on a way to make this cover all possible conditionals...
    //ID 1: If
    //ID 2: Else
    //ID 3: For
    //ID 4: While
    int type;

    //Trigger is when this conditional starts.
    std::vector<std::string> trigger;

    int ID;
    int redirect;
    int ifRedirect;
    std::vector<int> subConditionals;


    Conditional();
    Conditional(int type, const std::vector<std::string>& trigger);
    Conditional(const std::string& type, const std::vector<std::string>& trigger);
};

bool isConditional(const std::string& t);
std::vector<std::vector<std::string>> separateLines(const std::string& a);
std::vector<std::string> separateWords(const std::string& a);
bool isLoop(const std::string& currentWord);



class Event {

    std::string name;
    int trigger;
    int target;
    int payload;

    int additionalPayload;
    std::string moreInfo;
    int moreTargetData;
    int freeVar;
    std::string freeString;


public:
    Event(int trigger, int target, int payload);

    static void addPayload(int p, Event m);
    static void addInfo(const std::string& i, Event m);
    static void addTargetData(int t, Event m);
    static void safetyCheck(int t, const Event& m);
    static void callFunction(const Event& lv, Board b);
    static void callFunction(const Event& lv);
    static void addCheck(const Event& lv);
    static void addVar(int v, Event m);
    static void addStr(const std::string& s, Event m);

};

class obj {
    std::string name;
    std::string file;
    int x;
    int y;
    bool clickable;


public:
    obj();
    obj(int x, int y, std::string file);
};

class interaction {
    std::vector<Event> chain;

public:
    interaction();

    int obj1;
    int obj2;

};

class InputStream {
    std::vector<std::string> unsortedStrings;
    std::vector<std::vector<std::string>> lines;

public:
    InputStream();
    explicit InputStream(const std::string& s);
    void addCommand(const std::string& command);
    std::string nextWord();
    bool notEnd() const;
    int x;
    int y;

};


class EventHandler {
    int currentBoard;
    std::vector<Board> level;
    std::vector<Event> events;
    std::vector<obj> objects;

    std::vector<interaction> interactions;


    std::vector<obj> unloadedObj;

    InputStream uninitializedCommands;

    void parseFlags(const std::vector<std::string>& s);
    void parseCommands(InputStream commands);
    int formatLoop(InputStream commands, const std::string& startWord);




    public:
    EventHandler();
    void callEvent(std::string event);
    void callEvent(std::string obj, std::string event);
    void nextBoard();
    int generateEvent(std::vector<std::string> commands);


};


#endif //Events