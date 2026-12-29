#pragma once

#include <gst/gst.h>

#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>

#include "GstPtr.h"

enum class PipelineEnd : std::uint8_t {
    kEos,
    kError,
    kTimeout,
};

class Pipeline {
public:
    static Pipeline parse(const std::string& description);

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    Pipeline(Pipeline&& other) noexcept;
    Pipeline& operator=(Pipeline&& other) noexcept;

    ~Pipeline();

    void play();
    [[nodiscard]] PipelineEnd waitForEnd(std::chrono::milliseconds timeout);
    [[nodiscard]] ElementPtr element(const std::string& name) const;
private:
    explicit Pipeline(GstElement* pipeline);
    void release();

    GstElement* pipeline_{nullptr};
};

[[nodiscard]] std::string_view toString(PipelineEnd end);
