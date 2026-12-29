#include "MappedBuffer.h"

#include <stdexcept>
#include <utility>

MappedBuffer::MappedBuffer(GstBuffer* buffer) : buffer_(buffer) {
    if (buffer_ == nullptr) {
        throw std::runtime_error("Cannot map buffer: buffer is null");
    }

    if (gst_buffer_map(buffer_, &map_, GST_MAP_READ) == 0) {
        throw std::runtime_error("Failed to map buffer for reading");
    }
}

MappedBuffer::MappedBuffer(MappedBuffer&& other) noexcept
    : buffer_(std::exchange(other.buffer_, nullptr)), map_(other.map_) {}

MappedBuffer& MappedBuffer::operator=(MappedBuffer&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    release();
    buffer_ = std::exchange(other.buffer_, nullptr);
    map_ = other.map_;

    return *this;
}

void MappedBuffer::release() {
    if (buffer_ != nullptr) {
        gst_buffer_unmap(buffer_, &map_);
        buffer_ = nullptr;
    }
}

MappedBuffer::~MappedBuffer() { release(); }

const std::uint8_t* MappedBuffer::data() const { return map_.data; }
