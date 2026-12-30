#include <gst/gst.h>

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <opencv2/core.hpp>
#include <string>

#include "media/FrameSource.h"
#include "media/Pipeline.h"
#include "motion/FrameDiffDetector.h"
#include "motion/MotionState.h"
#include "storage/SnapshotStorage.h"
#include "util/FpsCounter.h"

namespace {
constexpr const char* kBasePath = ".data/snapshots";
constexpr double kMotionRatioThreshold = 0.01;

std::string makeDescription() {
    return "souphttpsrc location=http://192.168.0.24:81/stream is-live=true "
           "! multipartdemux ! jpegdec "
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

    try {
        FrameDiffDetector detector;
        MotionState motion_state;
        Pipeline pipeline = Pipeline::parse(description);
        FpsCounter fps_counter;
        const FrameSource source{pipeline};
        pipeline.play();
        while (true) {
            if (const auto frame = source.next(std::chrono::milliseconds(100))) {
                const auto ratio = detector.changedRatio(frame->asMat());
                const auto motion_event = motion_state.update(
                    ratio > kMotionRatioThreshold,
                    MotionState::Clock::now()
                );

                if (motion_event) {
                    if (*motion_event == MotionEvent::kStart) {
                        std::cout << "motion start ratio = " << ratio << '\n';
                        (void)snapshot_storage.save(*frame);
                    } else {
                        std::cout << "motion end\n";
                    }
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