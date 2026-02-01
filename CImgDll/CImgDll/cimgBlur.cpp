#include "pch.h"
#include "cimgBlur.h"

namespace cimgBlur
{
    bool cImageBlur(const cimgImageObject* src, cimgImageObject* dst, const int kernelSize) {
        if (!src || !dst || !src->Data())
            return false;

        if (kernelSize <= 0 || kernelSize % 2 == 0)
            return false;

        const int w = src->Width();
        const int h = src->Height();
        const int ch = src->Channels();

        if (w <= 0 || h <= 0 || ch <= 0)
            return false;

        if (!dst->Data() ||
            dst->Width() != w ||
            dst->Height() != h ||
            dst->Channels() != ch)
        {
            //dst->Create(w, h, ch);
        }

        const int radius = kernelSize / 2;

        cimg_library::CImg<unsigned char> img(w, h, 1, ch);

        const unsigned char* s = src->Data();
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                for (int c = 0; c < ch; ++c)
                    img(x, y, 0, c) =
                    s[(y * w + x) * ch + c];

        cimg_library::CImg<unsigned char> blurred =
            img.get_blur_box(radius, 3);

        unsigned char* d = dst->Data();
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                for (int c = 0; c < ch; ++c)
                    d[(y * w + x) * ch + c] =
                    blurred(x, y, 0, c);

        return true;
    }

}
