#include "Frame.h"

#include <stdexcept>
#include <utility>

namespace {
constexpr int kBgrBytesPerPixel = 3;
constexpr const char* kCapsFieldWidth = "width";
constexpr const char* kCapsFieldHeight = "height";
}  // namespace

Frame::Frame(SamplePtr sample)
    : sample_(std::move(sample)), mapped_(gst_sample_get_buffer(sample_.get())) {
    const GstCaps* caps = gst_sample_get_caps(sample_.get());
    if (caps == nullptr) {
        throw std::runtime_error("Sample has no caps");
    }
    const GstStructure* structure = gst_caps_get_structure(caps, 0);
    if (structure == nullptr) {
        throw std::runtime_error("Sample caps have no structure");
    }

    if (gst_structure_get_int(structure, kCapsFieldWidth, &width_) == 0 ||
        gst_structure_get_int(structure, kCapsFieldHeight, &height_) == 0) {
        throw std::runtime_error("Sample caps have no width/height");
    }
}

int Frame::height() const { return height_; }

int Frame::width() const { return width_; }

const std::uint8_t* Frame::data() const { return mapped_.data(); }

int Frame::stride() const { return GST_ROUND_UP_4(width_ * kBgrBytesPerPixel); }

cv::Mat Frame::asMat() const {
    return cv::Mat(
        height_,
        width_,
        CV_8UC3,
        const_cast<std::uint8_t*>(data()),// NOLINT(cppcoreguidelines-pro-type-const-cast)
        stride()
    );
}
