#pragma once
#include "Program/Events/Sprites.h"

#ifndef JIVEL_PLATFORMERLOGIC_H
#define JIVEL_PLATFORMERLOGIC_H

struct Hitbox {
    std::string name;
    int ID;
    int x;
    int y;
    int Length;
    int Height;
    bool helper;
    std::vector<int> boundHelper;
    Hitbox();
    Hitbox(std::string name, int x, int y, int Length, int Height, bool helper);
};

class Scene {
    ImageData hitboxMap;
    std::vector<Hitbox> allActors;
    int timeline;
    int currentFrame;
    std::vector<std::tuple<ImageData,int>> rollbackNetcodePrediction;



public:
    Scene();

    void hitstunObjects(std::vector<int> objs, int buffer);
    void lagGame(int buffer);
};

//This class is basically a private class belonging to Bell.
//Like Tile with Board.
struct asteroid {
    int size;
    int fused;
    int x;
    int y;
    int velocity;
    int angle;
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
    int rngSeed() const;

};



#endif //JIVEL_PLATFORMERLOGIC_H