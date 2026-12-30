#pragma once

#include <opencv2/core/mat.hpp>

class IMotionDetector {
public:
    [[nodiscard]] virtual double changedRatio(const cv::Mat& bgr) = 0;

    virtual ~IMotionDetector() = default;

protected:
    IMotionDetector(IMotionDetector&) = default;
    IMotionDetector(IMotionDetector&&) = default;
    IMotionDetector& operator=(const IMotionDetector&) = default;
    IMotionDetector& operator=(IMotionDetector&&) = default;
    IMotionDetector() = default;
};