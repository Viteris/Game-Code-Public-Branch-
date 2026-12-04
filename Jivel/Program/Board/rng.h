# pragma once
#include <string>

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
template <typename T>
int size(const std::vector<T>& a);

//Pick a random element of the set and return it
template <typename T>
T pickOne(const std::vector<T>& a);

//pickOne, but there's some bias in what gets picked
template <typename T>
T biasDistribution(const std::vector<std::vector<T>>& a, const std::vector<int>& bias);
template <typename T>
T biasDistribution(const std::vector<T>& a, const std::vector<int>& bias);


std::vector<int> makeList(const std::vector<int>& list, const std::vector<int>& bias);

template <typename T>
std::vector<T> fisherShuffle(std::vector<T> list);

//Odd one where I want an element to loop around
template <typename T>
T getNext(std::vector<T> list, int a);

template <typename T>
bool contains(std::vector<T>, T t);

int strToInt(const std::string& s);

//Copy specific element into a vector
template <typename T>
void copy(T toCopy, std::vector<T> list, int howManyTimes);

int coords(int currentX, int currentY, int boardX, int boardY);
int unsafeCoords(int currentX, int currentY, int boardX, int boardY);



#endif
