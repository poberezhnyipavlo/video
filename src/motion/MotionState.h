#pragma once

#include <chrono>
#include <cstdint>
#include <optional>

enum class MotionEvent : std::uint8_t {
    kStart,
    kEnd,
};

class MotionState {
public:
    using Clock = std::chrono::steady_clock;

    std::optional<MotionEvent> update(bool has_motion, Clock::time_point now);

private:
    bool active_ = false;
    int consecutive_ = 0;
    Clock::time_point last_motion_;
};
