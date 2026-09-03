#include "../Sprites.h"
#include <stdexcept>

//Basic class initializer
Sprite::Sprite(const int x, const int y, const ImageData& pic, const int ID) {
    xLoc = x;
    yLoc = y;
    image = copyImage(pic);
    imageID = ID;
}


//
void loadScreen(const int type) {
    Sprite pic1;
    switch (type) {

        case 0:
            //TODO
            break;

        case 1:
            //TODO
            break;

        case 2:
            //TODO
            break;

        default:
            throw std::invalid_argument("Error in loadScreen: wrong number put into function.");
    }

}


Pixel::Pixel() {
    x = 0;
    y = 0;
    R = 0;
    G = 0;
    B = 0;
}

Pixel::Pixel(const int R, const int G, const int B) {
    this->R = R;
    this->G = G;
    this->B = B;
    x = 0;
    y = 0;
}

Pixel::Pixel(const int x, const int y, const int R, const int G, const int B) {
    this->x = x;
    this->y = y;
    this->R = R;
    this->G = G;
    this->B = B;
}

void Pixel::takeColor(const Pixel& sample) {
    this-> R = sample.R;
    this-> G = sample.G;
    this-> B = sample.B;
}

void Pixel::shift(const int addX, const int addY) {
    this-> x += addX;
    this-> y += addY;
}

BasePicture::BasePicture() {
    const auto b = Pixel(0, 0, 0);
    color1 = b;
    color2 = b;
    color3 = b;
    lines = std::vector<std::vector<int>>();

}

BasePicture::BasePicture(const std::vector<Pixel>& allColors, const int vertical) {
    this -> allColors = allColors;

    auto blankLines = std::vector<std::vector<int>>();
    for (int x = 0; x < vertical; x++) {
        blankLines.push_back(std::vector<int>());
    }
    lines = blankLines;
}

void BasePicture::setColor(const int num, const Pixel& color) {
    switch (num) {
        case 1:
            this->color1 = color;
            break;

        case 2:
            this->color2 = color;
            break;

        case 3:
            this->color3 = color;
            break;

        default:
            throw std::invalid_argument("Error in (BasePicture) setColor: ." + std::to_string(num) + " is not a valid number for SimplePicture");
    }
}

void BasePicture::setLine(const int line, const std::vector<int>& data) {
    this ->lines.at(line) = data;
}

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
};

void asteroid::collision(asteroid a, asteroid b) {
    int angleDiff = abs((a.angle - b.angle)) % 360;
    int weightA = a.velocity * a.size;
    int weightB = b.velocity * b.size;

    bool merge = false;
    bool split = false;

}