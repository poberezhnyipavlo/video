#include <gst/gst.h>
#include <opencv2/core.hpp>

#include <iostream>

int main(int argc, char* argv[]) {
    if (std::setvbuf(stdout, nullptr, _IOLBF, 0) != 0) {
        std::cerr << "Failed to set line buffering for stdout\n";
    }

    gst_init(&argc, &argv);

    std::cout << "GStreamer version: " << gst_version_string() << '\n';
    std::cout << "OpenCV version: " << CV_VERSION << '\n';

    return 0;
}