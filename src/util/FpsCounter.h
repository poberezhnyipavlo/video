#pragma once

#include <chrono>
#include <optional>

class FpsCounter {
public:
    [[nodiscard]] std::optional<double> tick();

private:
    std::chrono::steady_clock::time_point window_start_{std::chrono::steady_clock::now()};
    int frames_{0};
};
