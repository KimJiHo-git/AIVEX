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

