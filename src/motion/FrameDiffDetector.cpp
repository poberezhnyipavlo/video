#include "FrameDiffDetector.h"

#include <opencv2/imgproc.hpp>

#include <utility>

namespace {
constexpr int kPixelThreshold = 25;
constexpr int kMaskValue = 255;
constexpr int kBlurKernelSize = 21;
}  // namespace

double FrameDiffDetector::changedRatio(const cv::Mat& bgr) {
    cv::Mat gray;
    cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);

    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(kBlurKernelSize, kBlurKernelSize), 0);

    if (previous_.empty()) {
        previous_ = std::move(blurred);
        return 0.0;
    }

    cv::Mat diff;
    cv::absdiff(blurred, previous_, diff);

    cv::Mat mask;
    cv::threshold(diff, mask, kPixelThreshold, kMaskValue, cv::THRESH_BINARY);

    const double ratio =
        static_cast<double>(cv::countNonZero(mask)) / static_cast<double>(mask.total());

    previous_ = std::move(blurred);

    return ratio;
}