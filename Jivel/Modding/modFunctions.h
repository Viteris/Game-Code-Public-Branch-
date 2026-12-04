#pragma once
#include <fstream>
#include <iostream>
#include "../Program/Board/Board.h"
#include "../Program/Board/rng.h"


#ifndef JIVEL_MODFUNCTIONS_H
#define JIVEL_MODFUNCTIONS_H



static void startModManager();
static bool removeReference(const std::string& fileName, const std::string& line);
static void removeLine(const std::string& fileName, int line);
static void start(const std::string& modName);
static int checkForFunction(const std::ifstream& file);
static std::string safeInput(const std::string& text);
static void createTitle(const std::ifstream& mod);
static void loadSprite(const std::string& fileName);


#endif //JIVEL_MODFUNCTIONS_H