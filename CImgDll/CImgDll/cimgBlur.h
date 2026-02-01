#pragma once
#include "cimgImageObject.h"
namespace cimgBlur
{
	extern "C" __declspec(dllexport) bool cImageBlur(const cimgImageObject * src, cimgImageObject * dst, const int kernelSize);
}