//
// Created by ryanh on 7/24/2026.
//

#include "../SaveData.h"

#include "Program/Board/rng.h"


//Most of these values are filler
Data::Data() {

    //int levelTotal = 5;
    const std::vector<std::vector<bool>> level;
    levelClear = level;

    currentLocation = 0;
    stamina = 10;
    cash = 100;

    totalSpent = 0;

    foundNewspaper = level;
    const std::vector<std::vector<int>> conversationTracker;
    baseDialogue = conversationTracker;
    premiumItems = conversationTracker.at(1);

    gameClear = false;
    inProgress = false;
    nextLevelLoad = false;
    postLevel = false;
}

int Data::checkBase(const int world, const int level) const
    { return baseDialogue.at(world).at(level); }

bool Data::checkLevel(const int world, const int level) const
    { return baseDialogue.at(world).at(level); }

Gags::Gags() {
    speedrun = false;
    bus = 0;
    poverty = false;
    offlineMercy = 3;
    premiumOverflow = false;
    energy = 0;
    emotion = 0;
    doubt = 0;
    anger = 0;
    delayFakeOrder = 0;
    fakeOrderNumber = 0;
    firstDeath = false;
    fakeErrors = false;


    std::vector<int> tracker;
    std::vector<int> tracker2;

    for (int x = 0; x < 60; x++) {
        tracker.push_back(0);
        if (x < 40) tracker2.push_back(0);
        else tracker2.push_back(1);
    }

    for (int x = 0; x < 10; x++) {
        tracker.push_back(1);
        tracker.push_back(2);
        tracker.push_back(3);
        tracker.push_back(4);
        tracker2.push_back(2);
    }

    fisherShuffle(tracker);
    fisherShuffle(tracker2);

    if (tracker.at(0) == 0)
        { tracker.at(0) = 1; }

    tracker2.at(0) = 2;
    tracker2.at(1) = 1;
    tracker2.at(2) = 0;

    adHits = tracker;
    fairyShopHits = tracker2;
    shopLocation = 0;
    adLocation = 0;




}