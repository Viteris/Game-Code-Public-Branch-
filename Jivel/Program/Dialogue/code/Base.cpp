#include "Program/Dialogue/code/Base - Scenes.cpp"
#include <thread>
#include "Program/Events/SaveData.h"
#include <chrono>

void startBase(const int world, const int level, Data s) {
    s.bus = 0;
    s.nextLevelLoad = false;
    s.inProgress = false;

    std::thread preload(generateLevel, world, level);
    std::thread popup(checkReady, s);

};

using namespace std::chrono_literals;

void checkReady(const Data& s) {

    while (!s.nextLevelLoad && !s.inProgress) {
        std::this_thread::sleep_for(1s);
    }

    if (s.nextLevelLoad && !s.inProgress) {
        //TODO: Popup sprite in corner of screen
    }

};


