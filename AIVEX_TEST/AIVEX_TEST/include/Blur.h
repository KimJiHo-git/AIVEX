#pragma once
#include "ImageObject.h"

//#ifdef CREATEDLL_EXPORTS
//#define DECLSPEC __declspec(dllexport)
//#else
//#define DECLSPEC __declspec(dllimport)
//#endif
namespace cvBlur
{
	extern "C" __declspec(dllexport) bool ImageBlur(const ImageObject * src, ImageObject * dst, const int kernelSize);
}