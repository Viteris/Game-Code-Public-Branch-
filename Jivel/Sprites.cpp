//
// Created by ryanh on 6/15/2026.
//

#include "Sprites.h"

//Basic class initializer
Sprite::Sprite(const int x, const int y, const std::string& pic, const int ID) {
    xLoc = x;
    yLoc = y;
    imageFile = pic;
    imageID = ID;
}

//Easy method to check for specific images.
bool Sprite::compareName(const std::string& a, const Sprite& b) {
    if (a == b.imageFile) {return true;}
    else return false;
}

