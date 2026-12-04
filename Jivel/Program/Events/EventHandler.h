
#pragma once
#include "Program/Board/Board.h"
#include "Program/Events/Sprites.h"
#include <map>
#include "Program/Events/EventHandler.h"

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


//Helper class for Event Handler
class Event {
public:
    std::string name;
    int ID;

    int target;
    int payload;

    int additionalPayload;
    std::string moreInfo;
    int moreTargetData;
    int freeVar;
    std::string freeString;
    std::vector<int> callEvent;

    Event(int trigger, int target, int payload);

    static void safetyCheck(int t, const Event& m);
    static void callFunction(const Event& lv, Board b);
    static void callFunction(const Event& lv);
    static void addCheck(const Event& lv);

};

class obj {
public:
    std::string name;
    std::string file;
    int x;
    int y;
    bool clickable;
    int priority;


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
    int totalLines;
    int thisLineLength;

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
    std::vector<std::string> nextLevelFlags;
    int currentBoard;
    std::vector<Board> level;
    std::vector<Event> unloadedEvents;
    std::vector<Event> runningEvents;
    std::vector<Event> eventInterrupt;

    //A little confusing, but the main difference is:
        //Static Objects are not expected to change, or change in a predictable way.
            //Player actions should not effect these.
            //Objects about to enter 'player affected' are sent into Uncertain,
            //along with how many frames we drew assuming static.
        //Input Dependant Objects (usually) change based on player input.
            //Redrawn each frame.
            //Can be easily moved into Static or Unloaded.
        //preemptiveTransition is an in-between for objects that have been drawn as static in futureFrames.
            //If one of these needs to be changed, we essentially throw out every single futureFrame.
            //We also let it know how long to keep it in here
                //Int decreases every frame, sent into inputDependant at zero.
    //Unloaded is easy. We're just saving them to put into the scene later.

    std::vector<obj> staticObjects;
    std::vector<obj> inputDependantObjects;
    std::vector<std::tuple<obj,int>> uncertainObjects;
    std::vector<obj> unloadedObj;

    std::vector<interaction> interactions;
    InputStream uninitializedCommands;

    std::string filePath;
    int timeline;
    std::vector<std::tuple<int, ImageData>
    > futureFrames;

    int totalLines;
    void parseFlags(const std::vector<std::string>& flags);
    void parseCommands(InputStream commands);

    int formatLoop(InputStream commands, const std::string& startWord);





    public:
    EventHandler();
    void startEvent(std::string event);
    void startEvent(int event);
    void startEvent(std::string obj, std::string event);
    void startEvent(Event e);
    bool softStartEvent(int event);
    void nextBoard();
    int generateEvent(std::vector<std::string> commands);

    //Checks to make sure there's not already an instance of the event running.

    void interrupt(int event);


};


#endif //Events