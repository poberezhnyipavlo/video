#pragma once
#include "IMotionDetector.h"

class FrameDiffDetector : public IMotionDetector {
public:
    [[nodiscard]] double changedRatio(const cv::Mat& bgr) override;
private:
    cv::Mat previous_;
};
