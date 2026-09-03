#pragma once

#include <vector>

#ifndef JIVEL_SAVEDATA_H
#define JIVEL_SAVEDATA_H

class Gags {
public:
    bool poverty;
    bool speedrun;
    std::vector<int> adHits;
    std::vector<int> fairyShopHits;
    int adLocation;
    int shopLocation;
    int offlineMercy;
    bool premiumOverflow;
    bool firstDeath;
    bool fakeErrors;
    int kipp5Bucks;


    int emotion;
    int doubt;
    int anger;
    int energy;

    int delayFakeOrder;
    int fakeOrderNumber;

    Gags();
};

class Data {

    //The big, initial values.
    bool gameClear;
    std::vector<std::vector<bool>> levelClear;
    int currentLocation;
    int stamina;
    int cash;
    int totalSpent;
    bool postLevel;


    //Tracking collectables
    std::vector<std::vector<bool>> foundNewspaper;
    //Amount of times you've spoken at this base.
    std::vector<std::vector<int>> baseDialogue;

    Gags trackedGags;

    std::vector<int> premiumItems;

    bool inProgress;
    bool nextLevelLoad;


public:
    Data();
    bool checkLevel(int world, int level) const;
    int checkBase(int world, int level) const;
};




#endif //JIVEL_SAVEDATA_H