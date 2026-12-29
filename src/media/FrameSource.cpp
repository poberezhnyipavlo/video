#include "FrameSource.h"

#include <gst/app/gstappsink.h>

#include <utility>

FrameSource::FrameSource(const Pipeline& pipeline) : appsink_(pipeline.element(kAppSinkName)) {}

std::optional<Frame> FrameSource::next(std::chrono::milliseconds timeout) const {
    SamplePtr sample{gst_app_sink_try_pull_sample(
        GST_APP_SINK(appsink_.get()),
        toGstClockTime(timeout)
    )};

    if (sample == nullptr) {
        return std::nullopt;
    }

    return Frame(std::move(sample));
}