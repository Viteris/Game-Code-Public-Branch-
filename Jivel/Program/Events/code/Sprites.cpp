#include "../Sprites.h"
#include <stdexcept>
//#include <bits/ctype_base.h>
#include "Program/Events/ErrorHandler.h"
#include "Program/Board/rng.h"




ImageData::ImageData() {
    //TODO: Make blank image
    picture = "";
    x = 0;
    y = 0;
}

ImageData::ImageData(const std::string& link) {
    picture = link;
    x = 0;
    y = 0;
}


Animation::Animation(const std::vector<std::string>& allImages) {
    sz = allImages.size();
    images = {};

    for (int x = 0; x < sz; x++) {
        images.push_back(ImageData(allImages[x]));
    }
    currentFrame = 0;
    currentImage = images.at(0);
}

ImageData Animation::nextFrame() {
    if (currentFrame < sz) {
        currentFrame++;
        currentImage = images.at(currentFrame);
        return ImageData(currentImage);
    }
    //else
    return ImageData();

}

ImageData Animation::seekFutureFrame(const int frame) {
    const int n = frame + currentFrame;
    if (n > sz)
        { return ImageData(); }
    return images.at(n);
}


//These are 'generic random images' for the loading screen.
//To choose at random, call the blank input version.
void loadScreen(const int preselectedImages) {
    ImageData pic1;
    switch (preselectedImages) {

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
            throwError("Sprites - loadScreen (preselectedImages version)",
                "No preselected image has ID " + std::to_string(preselectedImages) + ".",
                "Huh, I don't know that one...\nWhen you wanna put your own images in, give me a link to the image!\nYou gave me a number, silly~");
    }
}

//Very easy to use function. Just pick a random image from the default.

void loadScreen() {
    loadScreen(random(loadingScreenImages));
}

//Custom added pictures onto the load screen.
    //...Still don't have code to handle displaying images.
void loadScreen(const ImageData& picture) {
    //TODO
}

void loadScreen(const std::string& picture) {
    const ImageData& ret = ImageData(picture);
    loadScreen(ret);
}

void loadScreen(const ImageData& picture, const int resize) {
    const ImageData& ret = picture.resize(resize);
    loadScreen(ret);
}

void loadScreen(const std::string& picture, const int resize) {
    const ImageData& ret = ImageData(picture).resize(resize);
    loadScreen(ret);
}

void loadScreen(const ImageData& picture, const bool alternate) {
    ImageData alt = picture.copy().flip();
    if (alternate) {
        //TODO: Swap between picture and alt every picture.
        // < > < > < >
        // > < > < > < (maybe? < > < > < >)
    }
    else {
        //TODO: Swap between picture and alt each row.
        // < < < < < <
        // > > > > > > (certain.)
    }
}

void loadScreen(const std::string& picture, const bool alternate) {
    const ImageData& ret = ImageData(picture);
    loadScreen(ret, alternate);
};

void loadScreen(const ImageData& picture, const int resize, const bool alternate) {
    const ImageData& ret = picture.resize(resize);
    loadScreen(ret, alternate);
}

void loadScreen(const std::string& picture, const int resize, const bool alternate) {
    const ImageData& ret = ImageData(picture).resize(resize);
    loadScreen(ret, alternate);
}

void loadScreen(const ImageData picture, const bool alternate, const int resize) {
    const ImageData& ret = picture.resize(resize);
    loadScreen(ret, alternate);
}

void loadScreen(const std::string& picture, const bool alternate, const int resize) {
    const ImageData& ret = ImageData(picture).resize(resize);
    loadScreen(ret, alternate);
};

//Skews every pixel to imitate rotation
//Formula from 'Rotation without rotating'
ImageData skew(const ImageData& picture, const double angle) {
    const int picX = picture.x;
    const int picY = picture.y;
    std::vector<Pixel> ret = Pixel::blankCanvas(picX,picY);
    const double A = std::tan(angle/2) * -1;
    const double B = std::sin(angle);
    const double m1 = 1 + (A*B);
    const double m2 = A + (A*B*A) + A;
    const double m3 = B;
    const double m4 = 1 + (A*B);
    const std::vector<Pixel> data = picture.pixelData();
    const int sz = picX*picY;

    for (int z = 0; z < sz; z++) {
        Pixel p = data[z];
        const int x = (m1*p.x) + (m2*p.y);
        const int y = (m3*p.x) + (m4*p.y);

        const int loc = coords(x,y, picX, picY);
        ret.at(loc) = p;
        ret.at(loc).x = x;
        ret.at(loc).y = y;

    }



    return ImageData::manualConstruct(ret, picX, picY);
}



std::vector<Pixel> Pixel::blankCanvas(const int x, const int y) {
    const Pixel blank = Pixel();
    std::vector<Pixel> ret;
    const int rep = x*y;

    if (rep < 0) {
        throwError("Pixel - emptyBoard",
        "Input x: " + std::to_string(x) + ",\ny: " + std::to_string(y) + ".",
        "...Negative board?\nI know you wanted an empty one, but...\nThere's...there's less empty than that!(newbox)You, you want... ummm...\n(mutter)I don't know what you want");
    }

    for (int z = 0; z < rep; z++)
        { ret.push_back(blank); }

    return ret;

}