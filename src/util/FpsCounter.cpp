#include "FpsCounter.h"

namespace {
constexpr std::chrono::seconds kWindow{1};
}  // namespace

std::optional<double> FpsCounter::tick() {
    ++frames_;
    const auto now = std::chrono::steady_clock::now();
    const std::chrono::duration<double> elapsed = now - window_start_;

    if (elapsed < kWindow) {
        return std::nullopt;
    }

    const double fps = frames_ / elapsed.count();

    frames_ = 0;
    window_start_ = now;

    return fps;
}
