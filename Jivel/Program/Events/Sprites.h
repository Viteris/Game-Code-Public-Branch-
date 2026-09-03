
#pragma once
#include <vector>
#include <string>

#ifndef JIVEL_SPRITES_H
#define JIVEL_SPRITES_H

class Pixel {
public:
    Pixel();
    Pixel(int R, int G, int B);
    Pixel(int x, int y, int R, int G, int B);
    int x;
    int y;
    int R;
    int G;
    int B;

    void takeColor(const Pixel& sample);
    void shift(int addX, int addY);
};

class BasePicture {

    std::vector<Pixel> allColors;
    //0 is for empty space, rest are allColors.at(x-1);
    std::vector<std::vector<int>> lines;

public:
    BasePicture();
    BasePicture(const std::vector<Pixel>& allColors, int vertical);
    void setColor(int num, const Pixel& color);
    void setLine(int line, const std::vector<int>& data);
};

class ImageData {
    std::vector<Pixel> pixels;
public:
    ImageData();
    ImageData copy();

};

ImageData copyImage(ImageData image);


//Images to be loaded onto the screen.
//Handler will be its own class. Might make a handler for each Board too.
class Sprite {
    int xLoc;
    int yLoc;
    ImageData image;

    bool complexPicture;
    std::vector<BasePicture> assembledSprite;

public:
    //Image ID is here to categorize multiple versions of the same image.
    int imageID;

    Sprite();
    Sprite(int x, int y, const ImageData& pic, int ID);
};

class Animation {
    std::string name;
    int frameCount;
    bool loop;
    bool moves;
    bool rotates;
    int currentRotation;
    std::vector<int> xMove;
    std::vector<int> yMove;
    std::vector<int> rotate;
    std::vector<Sprite> sprites;
    int frame;

    void move();
    void rotation();

public:
    Animation();
    Animation(std::string name, int frameCount, bool loop);
    Animation (std::string name, int frameCount, bool loop, std::vector<int> xMove, std::vector<int> yMove);
    Animation (std::string name, int frameCount, bool loop, std::vector<int> xMove, std::vector<int> yMove, std::vector<int> rotate);

    void forceMove(int x, int y);
    void nextFrame();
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
    static void addSprite(SpriteHandler main, int layer, std::string image, int id);
};




class asteroid {
    int size;
    int fused;
    int x;
    int y;
    int velocity;
    int angle;

public:
    asteroid();
    asteroid(int size, int fused, int x, int y, int velocity, int angle);
    static void collision(asteroid a, asteroid b);
    void update() const;


};

class Bell {
    int bellType;
    std::vector<Animation> nextLevelAnimations;
    int frame;
    int rotation;

    std::vector<asteroid> asteroids;
    bool galaxyBell;
    bool galaxyRibbon;
    bool galaxyFace;

public:
    Bell();
    Bell(int bellType);

};


void loadScreen(int type);


#endif //JIVEL_SPRITES_H