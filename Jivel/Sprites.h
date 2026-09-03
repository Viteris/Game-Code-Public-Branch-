
#pragma once
#include <vector>
#include <string>
#ifndef JIVEL_SPRITES_H
#define JIVEL_SPRITES_H

//Images to be loaded onto the screen.
//Handler will be its own class. Might make a handler for each Board too.
class Sprite {
    int xLoc;
    int yLoc;
    std::string imageFile;

public:
    //Image ID is here to categorize multiple versions of the same image.
    int imageID;

    Sprite(int x, int y, const std::string& pic, int ID);
    static bool compareName(const std::string& a, const Sprite& b);

};

class SpriteHandler {
    std::vector<Sprite> unloadedSprites;
    std::vector<Sprite> backgroundLayer;
    std::vector<Sprite> mainLayer;
    std::vector<Sprite> HUDLayer;


public:
    //Not having a shorthand for vectors is annoying.
    SpriteHandler(std::vector<Sprite> unloaded,
        std::vector<Sprite> layer1,
        std::vector<Sprite> layer2,
        std::vector<Sprite> layer3);

    static void unloadSprite(SpriteHandler main, int layer, std::string image, int id);
};


#endif //JIVEL_SPRITES_H