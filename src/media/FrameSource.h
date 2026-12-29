#pragma once

#include <chrono>
#include <optional>

#include "Frame.h"
#include "GstPtr.h"
#include "Pipeline.h"

class FrameSource {
public:
    static constexpr const char* kAppSinkName = "frames";

    explicit FrameSource(const Pipeline& pipeline);

    [[nodiscard]] std::optional<Frame> next(std::chrono::milliseconds timeout) const;
private:
    ElementPtr appsink_;
};
