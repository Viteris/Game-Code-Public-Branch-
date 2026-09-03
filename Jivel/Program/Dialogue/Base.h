//Contains every Base scene (dialogue and event logic)
//Also an attempt at multithreading to load the next level in the background.

#pragma once
#include "../Events/Sprites.h"
#include "../Events/SaveData.h"

void startBase(int world, int level, Data s);
void generateLevel(int world, int level);
void runScene(std::string sceneName);
void checkReady(Data s);




#ifndef JIVEL_BASE_H
#define JIVEL_BASE_H






#endif //JIVEL_BASE_H