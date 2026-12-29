#pragma once

#include <gst/gst.h>

#include <memory>

struct SampleDeleter {
    void operator()(GstSample* sample) const { gst_sample_unref(sample); }
};

using SamplePtr = std::unique_ptr<GstSample, SampleDeleter>;

struct ElementDeleter {
    void operator()(GstElement* element) const { gst_object_unref(element); }
};

using ElementPtr = std::unique_ptr<GstElement, ElementDeleter>;