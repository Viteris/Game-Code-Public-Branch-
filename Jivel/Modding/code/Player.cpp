
#include "../Player.h"


state::state() {
    ID = 0;
    minSpeed = 0;
    maxSpeed = 0;
    speedRateChange = 0;
    landingState = 0;
    slide = false;
    hitbox = false;
}

state::state(const int ID, const bool hitbox, const bool slide) {
    this -> ID = ID;
    this -> hitbox = hitbox;
    this -> slide = slide;
    minSpeed = 0;
    maxSpeed = 0;
    speedRateChange = 0;
    landingState = 0;
};


//Ints for movement inputs
constexpr int topLeftCorner = 1;
constexpr int topCenter = 2;
constexpr int topRightCorner = 3;
constexpr int leftCenter = 4;
constexpr int rightCenter = 5;
constexpr int bottomLeftCorner = 6;
constexpr int bottomCenter = 7;
constexpr int bottomRightCenter = 8;
constexpr int allTop = 9;
constexpr int centerCircle = 10;
constexpr int allBottom = 11;
constexpr int innerTopLeft = 12;
constexpr int innerTopCenter = 13;
constexpr int innerTopRight = 14;
constexpr int innerCenterLeft = 15;
constexpr int innerCenterRight = 16;
constexpr int innerBottomLeft = 17;
constexpr int innerBottomCenter = 18;
constexpr int innerBottomRight = 19;

//Ints for Player Movement State
constexpr int baseID = 1;
constexpr int walkID = 2;
constexpr int mach2ID = 3;
constexpr int mach3ID = 4;
constexpr int mach4ID = 5;
constexpr int baseJumpID = 6;

//constexpr int aerialMach2ID = 7;
//constexpr int aerialMach3ID = 8;
//constexpr int aerialMach4ID = 9;

constexpr int wallRunID = 10;
constexpr int wallSmackID = 11;
constexpr int wallJumpID = 12;

constexpr int superJumpChargeID = 13;
constexpr int superJumpLeanID = 14;
constexpr int superJumpID = 15;
constexpr int shoulderBashID = 16;

constexpr int slamID = 17;
constexpr int diveID = 18;
constexpr int buttBombID = 19;
constexpr int uppercutID = 20;

constexpr int grabID = 21;
constexpr int aerialGrabID = 22;
constexpr int enemyGrabID = 23;
constexpr int spinEnemyGrabID = 24;
constexpr int enemyHeldID = 25;
//constexpr int jumpEnemyHeldID = 26;
constexpr int enemyKickID = 27;
constexpr int jumpEnemyKickID = 28;
constexpr int enemySlamID = 29;
constexpr int pileDriverID = 30;

constexpr int crawlID = 31;
constexpr int slideID = 32;
constexpr int dashSlideID = 33;
constexpr int fastWalkID = 34;
constexpr int longJumpID = 35;
constexpr int fastFallID = 36;
constexpr int highJumpID = 37;
constexpr int takeDamageID = 38;

state base = state();



std::vector<state> loadPTState() {
    std::vector<state> ret;


    return ret;
}


