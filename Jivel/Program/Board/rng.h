# pragma once
#include "Board.h"
#ifndef rng
#define rng

//rng is the catch-all for 'math' functions. LOTS of useful things here.
//Whenever I called something FAR too often, I eventually just ripped it out and made it a function here.

int calculateMiddle(int dir, int x, int y);
bool odd(int x);

//Makes a set of numbers, b to a
std::vector<int> getSet(int a);
std::vector<int> getSet(int b, int a);
std::vector<int> getSetWithout(int a, const std::vector<int>& removed);
void orderSetAscend(std::vector<int> set);
void orderSetDescend(std::vector<int> set);

void copy(int a, std::vector<int> list, int copy);


//Gives a number between 0 and a
int random(int a);
//Gives a number between b and a
int random(int b, int a);
//Divide and throw out the decimal place.
int intDivide(int x, int y);
int notNeg(int x);
int notZero(int x);

//Uses size of vector to return rng value
int sz(const std::vector<int>& a);
int sz(const std::vector<Tile>& a);




//Pick a random element of the set and return it
int pickOne(std::vector<int> a);
Tile pickOne(std::vector<Tile> a);

//pickOne, but there's some bias in what gets picked
int biasDistribution(std::vector<int> a, std::vector<int> b, int aBias, int bBias);
Tile biasDistribution(std::vector<Tile> a, std::vector<Tile> b, std::vector<Tile> c, int aBias, int bBias, int cBias);

std::vector<Tile> fisherShuffle(std::vector<Tile> list);
std::vector<int> fisherShuffle(std::vector<int> list);




#endif
