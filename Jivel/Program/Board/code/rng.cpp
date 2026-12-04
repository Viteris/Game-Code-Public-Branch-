#include <iostream>
#include <vector>
#include <cmath>
#include "../rng.h"
#include "Program/Events/ErrorHandler.h"
#include <map>




bool odd(const int x) {
	if (x % 2 > 0) {return true;}
	else {return false;}
};

//Kinda rng related; mostly just throwing math in here.
	//Used when calculating exit placement.
int calculateMiddle(const int dir, const int x, const int y) {
	int math1;
	switch (dir) {

		//Top value
			//Just x
		case dirNorth:
			math1 = x / 2;
			if (odd(x)) {math1+=1;};
			return math1;
			break;

			//Right value
				//Just x*y
		case dirEast:
			math1 = y / 2;
			if (odd(y)) {math1+=1;};
			return x*math1;
			break;

			//Down value
				//Get to second to last line, add x
		case dirSouth:
			math1 = x / 2;
			if (odd(x)) {math1+=1;};
			return x*(y-1)+math1;
			break;

			//Left value
				//Same as case 2,
				//but to get opposite side,
				//we add an extra x, and subtract 1.
		case dirWest:
			math1 = y / 2;
			if (odd(y)) {math1+=1;};
			return (x*math1)+x-1;
			break;

		default:
			throwError("rng - calculateMiddle",
				"Direction was out of bounds.\n" + std::to_string(dir) + " does not correlate to North, East, South or West.",
				"This is supposed to be called using Board's direction...\nThe numbers are a bit weird!\nThere's dirNorth, " + std::to_string(dirNorth) + ", dirNorthEast, " + std::to_string(dirNorthEast) + ", dirEast...");
			return nullptr;
	}
}

template<typename T>
int size(std::vector<T> const& a) {
	return static_cast<int>(a.size());
};

//Pick one of a given set, and remove it from the original.
//Intended to be used with getSet
template <typename T>
T pickOne(std::vector<T> a) {
	const int x = random (size(a));
	const T y = a.at(x);
	a.erase(a.begin()+x);
	return y;
};


template <typename T>
std::vector<T> fisherShuffle(std::vector<T> list) {
	int x = size(list);
	while (x != 1) {
		const int rn = random (x);
		const T temp = list.at(rn);
		list.at(rn) = list.at(x);
		list.at(x) = temp;
		x -= 1;
	}
	return list;
};


//A number between 0 and a.
int random(const int a) {
	return rand() % a;
};

//A number between b and a.
int random(const int b, const int a) {
	return (rand() % (a-b)) + b;
};

int intDivide(const int x, const int y) {
	const int z = x/y;
	return z;
}

int notZero(const int x) {
	if (x <= 0)
		{ return 1; }
	//else
	return x;
}

int notNeg(const int x) {
	if (x <= 0)
		{ return 0; }
	//else
	return x;
}

//Handy method to choose range of RNG elements, while making sure each is unique.
	//Simplified the code sooooo much~
std::vector<int> getSet(const int a) {
	std::vector<int> set;
	set.reserve(a);
	for (int x = 0; x < a; x++)
		{ set.push_back(x); }
	fisherShuffle(set);
	return set;
}

//Variation of getSet that starts after 0.
std::vector<int> getSet(const int b, const int a) {
	std::vector<int> set;
	set.reserve(a-b);
	for (int x = b; x < a; x++) {
		set.push_back(x);
	}
	fisherShuffle(set);
	return set;
}

std::vector<int> getSet(const std::vector<int>& baseSet) {
	const int a = size(baseSet);
	std::vector<int> set;
	set.reserve(a);
	for (int x = 0; x < a; x++) {
		set.push_back(x);
	}
	return set;
}

void orderSetAscend(std::vector<int> set) {
	const int sz1 = size(set);
	for (int x = 0; x < sz1 - 1; x++) {
		const int a = set.at(x);
		for (int y = x+1; y < sz1 - x; y++) {
			const int b = set.at(y);
			if (a > b) {
				const int temp = a;
				set.at(x) = set.at(y);
				set.at(y) = temp;
			}
		}
	}
}

void orderSetDescend(std::vector<int> set) {
	const int sz1 = size(set);
	for (int x = 0; x < sz1 - 1; x++) {
		const int a = set.at(x);
		for (int y = x+1; y < sz1 - x; y++) {
			const int b = set.at(y);
			if (a < b) {
				const int temp = a;
				set.at(x) = set.at(y);
				set.at(y) = temp;
			}
		}
	}
}

std::vector<int> getSetWithout(const int a, const std::vector<int>& removed) {
	int limit = size(removed) - 1;
	orderSetDescend(removed);
	int b = 0;
	if (limit < 0) {
		throwError("rng - getSetWithout",
			"No integers listed to be removed.",
			"If you're calling this without knowing how many elements you're going to remove,\nand it happened to be zero this time, this error is meaningless.\nCode still works... just a bit odd...\nIf it's never supposed to be zero (like when generating objects) you have a problem.\nCheck your code, something is wrong.");
	}
	else
		{ b = removed.at(limit); }

	int current = -1;

	std::vector<int> set;
	for (int x = 0; x < a; x++) {
		if (x != b)
			{ set.push_back(x); }
		else {
			limit -= 1;
			if (limit < 0) {
				current = x + 1;
				break;
			}
			b = removed.at(limit);
		}
	}
	//Mostly pointless optimization to stop comparing ints after hitting every single 'removed' int.
	//It speeds up the functions a little bit...
	if (current != -1) {
		for (int x = current; x < a; x++) {
			set.push_back(x);
		}
	}
	return set;
}


//Copy an element a certain number of times.
	//Used in biasedDistribution,
    //but was copy/pasted enough to warrant a separate function.
template <typename T>
void copy(const T toCopy, std::vector<T> list, const int howManyTimes) {
	int x = 0;
	while (x < howManyTimes) {
		list.push_back(toCopy);
		x+=1;
	}
};


//pickOne, but there's some bias in what gets picked
template <typename T>
T biasDistribution(const std::vector<std::vector<T>>& a, const std::vector<int>& bias) {
	std::vector<T> ret;
	const int sz = size(a);
	const int szTemp = size(bias);
	if (sz != szTemp) {
		throwError("rng - biasDistribution (nested vector version)",
			"Number of elements and bias for each element do not match.\nNumber of elements: " + std::to_string(sz) + ",\nnot equal to second input, which was " + std::to_string(szTemp) + ".",
			"You're already inputting a list of a list here.\nDid you write this section or are you copying it off someone else?");
	}
	for (int x = 0; x < sz; x++) {
		const std::vector<T> b;
		const int sz2 = size(b);
		const int c = bias.at(x);
		for (int y = 0; y < sz2; y++) {
			const T local = b.at(y);
			copy(local, ret, c);
		}
	}
	return pickOne(ret);
}

template <typename T>
T biasDistribution(const std::vector<T>& a, const std::vector<int>& bias) {
	std::vector<T> ret;
	const int sz = size(a);
	const int szTemp = size(bias);
	if (sz != szTemp) {
		T floof = pickOne(a);
		throwError("rng - biasDistribution",
			"Number of elements and bias for each element do not match.\nNumber of elements: " + std::to_string(sz) + ",\nnot equal to second input: " + std::to_string(szTemp) + ".",
			"Aww, too bad. You couldn't use the fancy one.\nHere, I'll be nice. Instead of crashing...\nI'll just pick one right now!");
		return floof;
	}
	for (int x = 0; x < sz; x++) {
		const T b = a.at(x);
		const int c = bias.at(x);
		copy(b, ret, c);
	}
	return pickOne(ret);
}

int coords(const int currentX, const int currentY, const int boardX, const int boardY) {
	if (currentX < 0 || currentY < 0 || boardX < 0 || boardY < 0) {
		throwError("rng - coords",
			"Input negative number.\nCurrent: (" + std::to_string(currentX) + ", " + std::to_string(currentY) + ")\nGrid: (" + std::to_string(boardX) + ", " + std::to_string(boardY) + ")",
			"...This isn't from the rotation matrix, is it?\nDang, I thought I had fix all those!");
	}
	if (currentX > boardX || currentY > boardY) {
		throwError("rng - coords",
			"Tried to access an out-of-bounds location.\nx: " + std::to_string(currentX) + " on board " + std::to_string(boardX) + "\ny: " + std::to_string(currentY) + " on board " + std::to_string(boardY) + ".",
			"Well, it's not negative!\nYaaaaay!");
	}

	return (currentX + (currentY * boardX));
}

//We take EVERYTHING!
//Out of bounds, negatives, it's all OK!
	//(board not included)
int unsafeCoords(int currentX, int currentY, const int boardX, const int boardY) {
	if (boardX < 0 || boardY < 0) {
		throwError("rng - unsafeCoords",
		"Board was negative.\nx: " + std::to_string(currentX) + " on board " + std::to_string(boardX) + "\ny: " + std::to_string(currentY) + " on board " + std::to_string(boardY) + ".",
			"...Look, I know we said 'We take everything'...\nB-but we still need a board!");
	}
	currentX = abs(currentX) % boardX;
	currentY = abs(currentY) % boardY;

	return (currentX + (currentY * boardX));
}

template <typename T>
bool contains(std::vector<T> list, T t) {
	const int sz = size(list);
	for (int x = 0; x < sz; x++) {
		T obj = list.at(x);
		if (obj == t)
			{ return true; }
	}

	return false;
}

template <typename T>
T getNext(std::vector<T> list, int a) {
	const int sz = size(list);
	if (a > sz) {
		a = a % sz;
	}
	return list.at(a);
}

//
template <typename T>
std::vector<T> makeList(const std::vector<T>& list, const std::vector<int>& bias) {
	std::vector<T> ret;
	const int sz = size(list);
	if (sz != size(bias)) {
		throwError("rng - makeList",
			"Size of lists did not match.\nList: " + std::to_string(sz) + "\nbias: " + std::to_string(size(bias)),
			"");
	}
	for (int x = 0; x < sz; x++) {
		const T b = list.at(x);
		const T c = bias.at(x);
		for (int y = 0; y < c; y++) {
			ret.push_back(b);
		}
	}
	fisherShuffle(ret);
	return ret;
}