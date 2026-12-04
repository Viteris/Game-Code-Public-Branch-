
#pragma once
#include <vector>
#include <string>
#include "Library/CImag/CImg.h"

#ifndef JIVEL_SPRITES_H
#define JIVEL_SPRITES_H

struct Pixel {
    int R;
    int G;
    int B;
    int x;
    int y;

    Pixel();
    Pixel(int R, int G, int B);
    Pixel(int R, int G, int B, int x, int y);

    static std::vector<Pixel> blankCanvas(int x, int y);
};

struct ImageData {
    std::string picture;
    ImageData();
    explicit ImageData(const std::string& link);
    int x;
    int y;

    //Returns a copy of the image, altered in some way.
    ImageData resize(int factor) const;
    ImageData flip() const;
    ImageData rotate(bool right) const;
    ImageData crop(int x1, int y1, int x2, int y2) const;
    ImageData copy() const;
    static ImageData manualConstruct(std::vector<Pixel> pixels, int x, int y);
    static std::vector<Pixel> pixelData();

    //Pretend to 'rip' part of an image, and reveal a different one behind it.
       //Mostly for intro screen animations
    ImageData destroyOverlay(const ImageData& original, const ImageData& rip, const ImageData& behind);

};


class Animation {
    std::vector<ImageData> images;
    ImageData currentImage;
    int sz;
    int currentFrame;

public:
    explicit Animation(const std::vector<std::string>& allImages);
    ImageData nextFrame();
    ImageData seekFutureFrame(int frame);
};

//pre-coded images that will be selected randomly. Makes it easy to adjust the magic number.
constexpr int loadingScreenImages = 5;

//Super-duper overloaded function, mostly to make this the safest function to call.
    //If players only try one function in the entire code, it'll likely be this one.
    //This is a very, 'I know what you meant' way of doing things... maybe I'm pampering them too much.
void loadScreen();
void loadScreen(int preselectedImages);
void loadScreen(const ImageData& picture);
void loadScreen(const std::string& picture);
void loadScreen(const ImageData& picture, int resize);
void loadScreen(const std::string& picture, int resize);
void loadScreen(const ImageData& picture, bool alternate);
void loadScreen(const std::string& picture, bool alternate);
void loadScreen(const ImageData& picture, bool alternate, int resize);
void loadScreen(const std::string& picture, bool alternate, int resize);
void loadScreen(const ImageData& picture, int resize, bool alternate);
void loadScreen(const std::string& picture, int resize, bool alternate);

//I AIN'T CODING ANOTHER OVERLOAD, FORMAT THIS ONE CORRECTLY.
void loadScreenWithFlip(const ImageData& picture, const ImageData& flipPicture);
void loadScreenWithFlip(const ImageData& picture, const ImageData& flipPicture, bool alternate);







#endif //JIVEL_SPRITES_H