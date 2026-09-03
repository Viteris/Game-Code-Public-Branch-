//
// Created by ryanh on 6/8/2026.
//


#pragma once
#include <fstream>
#include "Board.h"
#include "rng.h"
#include <iostream>


#ifndef JIVEL_MODFUNCTIONS_H
#define JIVEL_MODFUNCTIONS_H



static void startModManager();
static bool removeReference(const std::string& fileName, const std::string& line);
static void removeLine(const std::string& fileName, const int line);
static void start(const std::string& modName);
static int checkForFunction(std::ifstream& file);
static std::string safeInput(std::string& text);
static void createTitle(std::ifstream& mod);
static void loadSprite(const std::string& fileName);


#endif //JIVEL_MODFUNCTIONS_H