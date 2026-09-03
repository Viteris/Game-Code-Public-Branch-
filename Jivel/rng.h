# pragma once
#include "Tile.h"
#ifndef rng
#define

class rng {
public:
    static int calculateMiddle(int dir, int x, int y);
    static bool odd(int x);

    //Makes a set of numbers, b to a
    static std::vector<int> getSet(int a);
    static std::vector<int> getSet(int b, int a);

    static void copy(int a, std::vector<int> list, int copy);
    static void copy(const Tile& a, std::vector<Tile> list, int copy);


    //Gives a number between 0 and a
    static int random(int a);
    //Gives a number between b and a
    static int random(int b, int a);

    //Uses size of vector to return rng value
    static int szRng(const std::vector<int>& a);
    static int szRng(std::vector<Tile>& a);




    //Pick a random element of the set and return it
    static int pickOne(std::vector<int> a);
    static Tile pickOne(std::vector<Tile> a);

    //pickOne, but there's some bias in what gets picked
    static int biasDistribution(std::vector<int> a, std::vector<int> b, int aBias, int bBias);
    static Tile biasDistribution(std::vector<Tile> a, std::vector<Tile> b, std::vector<Tile> c, int aBias, int bBias, int cBias);

    static std::vector<Tile> fisherShuffle(std::vector<Tile> list);
    static std::vector<int> fisherShuffle(std::vector<int> list);
};





#endif
