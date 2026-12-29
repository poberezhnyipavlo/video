#pragma once

#include <gst/gst.h>

#include <cstdint>
#include <opencv2/core/mat.hpp>

#include "GstPtr.h"
#include "MappedBuffer.h"

class Frame {
public:
    [[nodiscard]] int width() const;
    [[nodiscard]] int height() const;
    [[nodiscard]] int stride() const;
    [[nodiscard]] const std::uint8_t* data() const;
    [[nodiscard]] cv::Mat asMat() const;

private:
    explicit Frame(SamplePtr sample);
    friend class FrameSource;

    SamplePtr sample_;
    MappedBuffer mapped_;

    int width_{0};
    int height_{0};
};
