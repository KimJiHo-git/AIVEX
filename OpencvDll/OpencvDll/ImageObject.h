#pragma once
class ImageObject
{
public:
    ImageObject() = default;
    ImageObject(const cv::Mat& mat) : mat(mat) {}

    bool IsEmpty() const
    {
        return mat.empty();
    }

    uchar GetGray(int x, int y) const
    {
        return mat.at<uchar>(y, x);
    }

    cv::Vec3b GetBGR(int x, int y) const
    {
        return mat.at<cv::Vec3b>(y, x);
    }

    int Width()  const 
    { 
        return mat.empty() ? 0 : mat.cols; 
    }
    int Height() const 
    { 
        return mat.empty() ? 0 : mat.rows; 
    }

    cv::Mat& Mat()
    {
        return mat;
    }

    const cv::Mat& Mat() const
    {
        return mat;
    }

private:
    cv::Mat mat;
};

