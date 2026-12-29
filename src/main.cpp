#include <gst/gst.h>

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <opencv2/core.hpp>
#include <string>

#include "media/FrameSource.h"
#include "media/Pipeline.h"
#include "storage/SnapshotStorage.h"
#include "util/FpsCounter.h"

namespace {
constexpr const char* kBasePath = ".data/snapshots";
constexpr int kSnapshotFrame = 30;

std::string makeDescription() {
    return "videotestsrc is-live=true num-buffers=300 "
           "! video/x-raw,width=1280,height=720,framerate=30/1 "
           "! videoconvert ! video/x-raw,format=BGR "
           "! appsink name=" +
           std::string(FrameSource::kAppSinkName) + " max-buffers=1 drop=true sync=false";
}
}  // namespace

int main(int argc, char* argv[]) {
    if (std::setvbuf(stdout, nullptr, _IOLBF, 0) != 0) {
        std::cerr << "Failed to set line buffering for stdout\n";
    }

    gst_init(&argc, &argv);

    std::cout << "GStreamer version: " << gst_version_string() << '\n';
    std::cout << "OpenCV version: " << CV_VERSION << '\n';

    std::cout << '\n';

    const std::string description = makeDescription();
    const SnapshotStorage snapshot_storage{kBasePath};

    int frame_number = 0;

    try {
        Pipeline pipeline = Pipeline::parse(description);
        FpsCounter fps_counter;
        const FrameSource source{pipeline};
        pipeline.play();
        while (true) {
            if (const auto frame = source.next(std::chrono::milliseconds(100))) {
                ++frame_number;
                if (frame_number == kSnapshotFrame) {
                    const auto snapshot_path = snapshot_storage.save(*frame);
                    std::cout << "snapshot: " << snapshot_path << '\n';
                }
                if (const auto fps = fps_counter.tick()) {
                    std::cout << "fps=" << *fps << " size=" << frame->width() << 'x'
                              << frame->height() << " stride=" << frame->stride() << '\n';
                }
            }

            const PipelineEnd end = pipeline.waitForEnd(std::chrono::milliseconds(0));
            if (end == PipelineEnd::kTimeout) {
                continue;
            }
            std::cout << "end: " << toString(end) << '\n';
            if (end == PipelineEnd::kError) {
                return 1;
            }
            break;
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}