#include <gst/gst.h>

#include <iostream>
#include <opencv2/core.hpp>

#include "media/Pipeline.h"

int main(int argc, char* argv[]) {
    if (std::setvbuf(stdout, nullptr, _IOLBF, 0) != 0) {
        std::cerr << "Failed to set line buffering for stdout\n";
    }

    gst_init(&argc, &argv);

    std::cout << "GStreamer version: " << gst_version_string() << '\n';
    std::cout << "OpenCV version: " << CV_VERSION << '\n';

    std::cout << '\n';

    try {
        Pipeline pipeline = Pipeline::parse("videotestsrc num-buffers=100 ! fakesink");
        pipeline.play();
        PipelineEnd const end = pipeline.waitForEnd(std::chrono::seconds(10));
        std::cout << "end: " << toString(end) << '\n';
    } catch (std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}