

#include "../physicsLogic.h"

#include <pthread.h>

#include "Program/Events/ErrorHandler.h"

//MASSIVE TODO: Multiplayer/Server







asteroid::asteroid() {
    size = 1;
    fused = 1;
    x = 0;
    y = 0;
    velocity = 1;
    angle = 90;
}

Bell::Bell() {
    asteroid();
    asteroids = std::vector<asteroid>();
    asteroids.push_back(asteroid());
    galaxyBell = false;
    galaxyRibbon = false;
    galaxyFace = false;
    bellType = 0;
    rotation = 0;
    frame = 0;
};

void asteroid::collision(asteroid a, asteroid b) {
    const int angleDiff = abs((a.angle - b.angle)) % 360;
    const int impact = abs((a.velocity * a.size) - (b.velocity * b.size)) * angleDiff;

    bool merge = false;
    bool split = false;


}

//Very silly function to get random numbers
int Bell::rngSeed() const {
    std::string s = "";
    const int sz = asteroids.size();
    for (int x = 0; x < sz; x++) {
        const asteroid a = asteroids[x];
        s = std::to_string(a.velocity) + std::to_string(a.x) + std::to_string(a.y) + s;
    }
    //A power of 2 that's a few bits below the max. (and -1)
    const int rngSeed = stoi(s) % 268435455;
    return rngSeed;
}






