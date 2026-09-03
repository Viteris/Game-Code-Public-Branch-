#include <iostream>
#include <vector>
#include "Tile.h"
#include <cmath>
#include "rng.h"




//All the commands related to RNG.
	//I WANT to put this into another file to call...
	//But that, FOR SOME REASON, breaks C++


bool rng::odd(const int x) {
	if (x % 2 > 0) {return true;}
	else {return false;}
};

//Kinda rng related; mostly just throwing math in here.
//Used when calculating exit placement.
int rng::calculateMiddle(const int dir, const int x, const int y) {
	int math1;
	switch (dir) {

		//Top value
			//Just x
		case 1:
			math1 = x / 2;
			if (rng::odd(x)) {math1+=1;};
			return math1;
			break;

			//Right value
				//Just x*y
		case 2:
			math1 = y / 2;
			if (rng::odd(y)) {math1+=1;};
			return x*math1;
			break;

			//Down value
				//Get to second to last line, add x
		case 3:
			math1 = x / 2;
			if (rng::odd(x)) {math1+=1;};
			return x*(y-1)+math1;
			break;

			//Left value
				//Same as case 2,
				//but to get opposite side,
				//we add an extra x, and subtract 1.
		case 4:
			math1 = y / 2;
			if (rng::odd(y)) {math1+=1;};
			return (x*math1)+x-1;
			break;

		default:
			throw std::invalid_argument("Error in rng::calculateMiddle: Direction was out of bounds.");
	}
}


//A number between 0 and a.
int rng::random(const int a) {
	return rand() % a;
};

//A number between b and a.
int rng::random(const int b, const int a) {
	const int temp = a-b;
	return (rand() % temp) + b;
};

//Gets the size to be used in other rng functions
	//Tile&Int aren't important, we only care about the size of the vector.
int rng::szRng(const std::vector<int>& a) {
	int y = static_cast<int>(a.size());
	return y;
};
int rng::szRng(std::vector<Tile>& a) {
	int y = static_cast<int>(a.size());
	return y;
};

//Handy method to choose range of RNG elements, while making sure each is unique.
	//Simplified the code sooooo much~
std::vector<int> rng::getSet(int a) {
	std::vector<int> rng;
	rng.reserve(a);
for (int x = 0; x < a; x++) {
		rng.push_back(x);
	}
	return rng;
}

//Variation of getSet that starts after 0.
std::vector<int> rng::getSet(int b, int a) {
	std::vector<int> rng;
	rng.reserve(a-b);
	for (int x = b; x < a; x++) {
		rng.push_back(x);
	}
	return rng;
}


//Copy an element a certain number of times.
	//Used in biasedDistribution,
    //but was copy/pasted enough to warrant a separate function.
void rng::copy(const int a, std::vector<int> list, const int copy) {
	int x = 0;
	while (x < copy) {
		list.push_back(a);
		x+=1;
	}
};

void rng::copy(const Tile& a, std::vector<Tile> list, const int copy) {
	int x = 0;
	while (x < copy) {
		list.push_back(a);
		x+=1;
	}
};


//Pick one of a given set, and remove it from the original.
	//Intended to be used with getSet
int rng::pickOne(std::vector<int> a) {
	const int y = rng::szRng(a);
	const int x = rng::random (y);
	const int z = a.at(x);
	a.erase(a.begin()+x);
	return z;
};
Tile rng::pickOne(std::vector<Tile> a) {
	const int y = rng::szRng(a);
	const int x = rng::random (y);
	const Tile z = a.at(x);
	a.erase(a.begin()+x);
	return z;
};

std::vector<int> rng::fisherShuffle(std::vector<int> list) {
	int x = rng::szRng(list);
	int rn;
	int temp;
	while (x != 1) {
		rn = rng::random (x);
		temp = list.at(rn);
		list.at(rn) = list.at(x);
		list.at(x) = temp;
		x -= 1;
	}
	return list;
};

std::vector<Tile> rng::fisherShuffle(std::vector<Tile> list) {
	int x = rng::szRng(list);
	int rn;
	Tile temp;
	while (x != 1) {
		rn = rng::random (x);
		temp = list.at(rn);
		list.at(rn) = list.at(x);
		list.at(x) = temp;
		x -= 1;
	}
	return list;
};

//pickOne, but there's some bias in what gets picked
int rng::biasDistribution(std::vector<int> a, std::vector<int> b, const int aBias, const int bBias) {
	std::vector<int> biased;

	//Pushes every element of "a" a number of times equal to the bias.
	int y = rng::szRng(a);
	for (int x = 0; x < y; x++ ) {
		int z = a.at(x);
		rng::copy(z,biased,aBias);
	}

	//Copy&Paste of above, but swapping a with b.
	y = rng::szRng(b);
	for (int x = 0; x < y; x++ ) {
		int z = b.at(x);
		rng::copy(z,biased,bBias);
	}
	//No need to recreate pickOne;
	//our list is in the right format to send as-is.
	return pickOne(biased);
};


//Very long copy/paste of above function, only changing int for Tile in a few places.
Tile rng::biasDistribution(std::vector<Tile> a, std::vector<Tile> b, std::vector<Tile> c, const int aBias, const int bBias, const int cBias) {
	std::vector<Tile> biased;

	//Pushes every element of "a" a number of times equal to the bias.
	int y = rng::szRng(a);
	for (int x = 0; x < y; x++ ) {
		Tile z = a.at(x);
		rng::copy(z,biased,aBias);
	}

	y = rng::szRng(b);
	for (int x = 0; x < y; x++ ) {
		Tile z = b.at(x);
		rng::copy(z,biased,bBias);
	}

	y = rng::szRng(c);
	for (int x = 0; x < y; x++ ) {
		Tile z = c.at(x);
		rng::copy(z,biased,cBias);
	}
	return pickOne(biased);
};






