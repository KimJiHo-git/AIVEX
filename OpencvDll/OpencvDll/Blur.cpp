#include "pch.h"
#include "Blur.h"
#include "opencv2/imgproc.hpp"

namespace cvBlur
{
	bool ImageBlur(const ImageObject* src, ImageObject* dst, const int kernelSize) {
		if (!src) return false;
		if (!dst) return false;

		if (src->Mat().empty())
			return false;

		if (kernelSize <= 0 || kernelSize % 2 == 0)
			return false;

		if (dst->Mat().empty())
			dst->Mat() = src->Mat().clone();

		cv::blur(src->Mat(), dst->Mat(), cv::Size(kernelSize, kernelSize));
		return true;
	}
}