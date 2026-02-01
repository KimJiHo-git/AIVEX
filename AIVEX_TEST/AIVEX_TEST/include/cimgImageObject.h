#pragma once
#include <vector>

class cimgImageObject
{
public:
    cimgImageObject() = default;

    bool Create(int w, int h, int ch)
    {
        width = w;
        height = h;
        channels = ch;
        data.resize(width * height * channels);
        return true;
    }

    unsigned char* Data() { return data.data(); }
    const unsigned char* Data() const { return data.data(); }

    int Width() const { return width; }
    int Height() const { return height; }
    int Channels() const { return channels; }

private:
    int width = 0;
    int height = 0;
    int channels = 0;
    std::vector<unsigned char> data;
};

