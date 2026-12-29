#pragma once

#include <gst/gst.h>

#include <cstdint>

class MappedBuffer {
public:
    explicit MappedBuffer(GstBuffer* buffer);
    MappedBuffer(const MappedBuffer&) = delete;
    MappedBuffer& operator=(const MappedBuffer&) = delete;
    MappedBuffer(MappedBuffer&& other) noexcept;
    MappedBuffer& operator=(MappedBuffer&& other) noexcept;

    ~MappedBuffer();

    [[nodiscard]] const std::uint8_t* data() const;
private:
    GstBuffer* buffer_{nullptr};
    GstMapInfo map_ = GST_MAP_INFO_INIT;

    void release();
};
