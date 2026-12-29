#pragma once

#include <filesystem>

#include "media/Frame.h"

class SnapshotStorage {
public:
    explicit SnapshotStorage(std::filesystem::path path);

    [[nodiscard]] std::filesystem::path save(const Frame& frame) const;

private:
    [[nodiscard]] std::filesystem::path makePath() const;

    std::filesystem::path directory_;
};
