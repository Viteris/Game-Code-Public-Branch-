#include <iostream>
#include <vector>
#include <cmath>
#include "../rng.h"
#include "Program/Events/ErrorHandler.h"




//All the commands related to RNG.
	//I WANT to put this into another file to call...
	//But that, FOR SOME REASON, breaks C++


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
		case 1:
			math1 = x / 2;
			if (odd(x)) {math1+=1;};
			return math1;
			break;

			//Right value
				//Just x*y
		case 2:
			math1 = y / 2;
			if (odd(y)) {math1+=1;};
			return x*math1;
			break;

			//Down value
				//Get to second to last line, add x
		case 3:
			math1 = x / 2;
			if (odd(x)) {math1+=1;};
			return x*(y-1)+math1;
			break;

			//Left value
				//Same as case 2,
				//but to get opposite side,
				//we add an extra x, and subtract 1.
		case 4:
			math1 = y / 2;
			if (odd(y)) {math1+=1;};
			return (x*math1)+x-1;
			break;

		default:
			throw std::invalid_argument("Error in rng::calculateMiddle: Direction was out of bounds.");
	}
}


//A number between 0 and a.
int random(const int a) {
	return rand() % a;
};

//A number between b and a.
int random(const int b, const int a) {
	return (rand() % (a-b)) + b;
};

//Gets the size to be used in other rng functions
	//Tile&Int aren't important, we only care about the size of the vector.
int szRng(const std::vector<int>& a) {
	return static_cast<int>(a.size());
};
int szRng(const std::vector<Tile>& a) {
	return static_cast<int>(a.size());
};

int intDivide(const int x, const int y) {
	const int z = x/y;
	return z;
}

int notNeg(const int x) {
	if (x <= 0)
		{ return 1; }
	else
		{ return x; }
}

int notZero(const int x) {
	if (x <= 0)
		{ return 0; }
	else
		{ return x; }
}

//Handy method to choose range of RNG elements, while making sure each is unique.
	//Simplified the code sooooo much~
std::vector<int> getSet(const int a) {
	std::vector<int> set;
	set.reserve(a);
for (int x = 0; x < a; x++) {
		set.push_back(x);
	}
	return set;
}

//Variation of getSet that starts after 0.
std::vector<int> getSet(const int b, const int a) {
	std::vector<int> set;
	set.reserve(a-b);
	for (int x = b; x < a; x++) {
		set.push_back(x);
	}
	return set;
}

std::vector<int> getSet(const std::vector<int>& baseSet) {
	const int a = szRng(baseSet);
	std::vector<int> set;
	set.reserve(a);
	for (int x = 0; x < a; x++) {
		set.push_back(x);
	}
	return set;
}

void orderSetAscend(std::vector<int> set) {
	const int sz1 = sz(set);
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
	const int sz1 = sz(set);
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
	int limit = sz(removed) - 1;
	orderSetDescend(removed);
	int b = 0;
	if (limit < 0) {
		throwError("rng - getSetWithout",
			"No integers listed to be removed.",
			"If you're calling this without knowing how many elements you're going to remove, and it happened to be zero this time, this error is meaningless.\nCode still works... just a bit odd...\nIf it's never supposed to be zero (like when generating objects) you have a problem.\nCheck your code, something is wrong.");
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
void copy(const int a, std::vector<int> list, const int copy) {
	int x = 0;
	while (x < copy) {
		list.push_back(a);
		x+=1;
	}
};

void copy(const Tile& a, std::vector<Tile> list, const int copy) {
	int x = 0;
	while (x < copy) {
		list.push_back(a);
		x+=1;
	}
};


//Pick one of a given set, and remove it from the original.
	//Intended to be used with getSet
int pickOne(std::vector<int> a) {
	const int x = random (szRng(a));
	const int y = a.at(x);
	a.erase(a.begin()+x);
	return y;
};
Tile pickOne(std::vector<Tile> a) {
	const int y = szRng(a);
	const int x = random (y);
	const Tile z = a.at(x);
	a.erase(a.begin()+x);
	return z;
};

std::vector<int> fisherShuffle(std::vector<int> list) {
	int x = szRng(list);
	while (x != 1) {
		const int rn = random (x);
		const int temp = list.at(rn);
		list.at(rn) = list.at(x);
		list.at(x) = temp;
		x -= 1;
	}
	return list;
};

//pickOne, but there's some bias in what gets picked
int biasDistribution(std::vector<int> a, std::vector<int> b, const int aBias, const int bBias) {
	std::vector<int> biased;

	//Pushes every element of "a" a number of times equal to the bias.
	int y = szRng(a);
	for (int x = 0; x < y; x++ ) {
		int z = a.at(x);
		copy(z,biased,aBias);
	}

	//Copy&Paste of above, but swapping a with b.
	y = szRng(b);
	for (int x = 0; x < y; x++ ) {
		int z = b.at(x);
		copy(z,biased,bBias);
	}
	//No need to recreate pickOne;
	//our list is in the right format to send as-is.
	return pickOne(biased);
};


//Very long copy/paste of above function, only changing int for Tile in a few places.
Tile biasDistribution(std::vector<Tile> a, std::vector<Tile> b, std::vector<Tile> c, const int aBias, const int bBias, const int cBias) {
	std::vector<Tile> biased;

	//Pushes every element of "a" a number of times equal to the bias.
	int y = szRng(a);
	for (int x = 0; x < y; x++ ) {
		Tile z = a.at(x);
		copy(z,biased,aBias);
	}

	y = szRng(b);
	for (int x = 0; x < y; x++ ) {
		Tile z = b.at(x);
		copy(z,biased,bBias);
	}

	y = szRng(c);
	for (int x = 0; x < y; x++ ) {
		Tile z = c.at(x);
		copy(z,biased,cBias);
	}
	return pickOne(biased);
};






