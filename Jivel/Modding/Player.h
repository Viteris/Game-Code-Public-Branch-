#pragma once
#include "Program/Events/Sprites.h"
#include <tuple>

#ifndef JIVEL_PLAYER_H
#define JIVEL_PLAYER_H

int textToState(std::string text);
std::string stateToText(int state);

struct state {
    int ID;
    //State map returns State based on ID.
    std::vector<int> movement;
    std::vector<int> movementInputLocation;


    //If less, instantly set the speed to the min.
    int minSpeed;
    int maxSpeed;
    int speedRateChange;
    bool hitbox;
    bool slide;
    int landingState;

    state();
    state(int ID, bool hitbox, bool slide);
};

std::vector<state> loadPTStates();
void loadLevelStates(int level, state PTStates);

class Player {

};




#endif //JIVEL_PLAYER_H