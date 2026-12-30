#include "MotionState.h"

namespace {
constexpr int kStartFrames = 3;
constexpr std::chrono::seconds kEndAfter{3};
}  // namespace

std::optional<MotionEvent> MotionState::update(bool has_motion, Clock::time_point now) {
    if (has_motion) {
        last_motion_ = now;
        ++consecutive_;

        if (!active_ && consecutive_ >= kStartFrames) {
            active_ = true;
            return MotionEvent::kStart;
        }
    } else {
        consecutive_ = 0;

        if (active_ && now - last_motion_ >= kEndAfter) {
            active_ = false;
            return MotionEvent::kEnd;
        }
    }

    return std::nullopt;
}
