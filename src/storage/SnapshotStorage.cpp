#include "SnapshotStorage.h"

#include <opencv2/imgcodecs.hpp>

SnapshotStorage::SnapshotStorage(std::filesystem::path path) : directory_(std::move(path)) {
    if (!std::filesystem::exists(directory_)) {
        std::filesystem::create_directories(directory_);
    }
}

std::filesystem::path SnapshotStorage::save(const Frame& frame) const {
    const auto path = makePath();

    const bool is_success = cv::imwrite(path, frame.asMat());
    if (!is_success) {
        throw std::runtime_error("Failed to write to file");
    }

    return path;
}

std::filesystem::path SnapshotStorage::makePath() const {
    const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    const std::string path = std::format("snapshot-{:%Y-%m-%d_%H-%M-%S}Z.png", now);

    return directory_ / std::filesystem::path(path);
}