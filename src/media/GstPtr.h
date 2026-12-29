#pragma once

#include <gst/gst.h>

#include <chrono>
#include <memory>

struct SampleDeleter {
    void operator()(GstSample* sample) const { gst_sample_unref(sample); }
};

using SamplePtr = std::unique_ptr<GstSample, SampleDeleter>;

struct ElementDeleter {
    void operator()(GstElement* element) const { gst_object_unref(element); }
};

using ElementPtr = std::unique_ptr<GstElement, ElementDeleter>;

struct BusDeleter {
    void operator()(GstBus* bus) const { gst_object_unref(bus); }
};

using BusPtr = std::unique_ptr<GstBus, BusDeleter>;

struct MessageDeleter {
    void operator()(GstMessage* msg) const { gst_message_unref(msg); }
};

using MessagePtr = std::unique_ptr<GstMessage, MessageDeleter>;

struct ErrorDeleter {
    void operator()(GError* error) const { g_error_free(error); }
};

using ErrorPtr = std::unique_ptr<GError, ErrorDeleter>;

struct GCharDeleter {
    void operator()(gchar* debug) const { g_free(debug); }
};

using GCharPtr = std::unique_ptr<gchar, GCharDeleter>;

inline GstClockTime toGstClockTime(std::chrono::milliseconds time) {
    return static_cast<GstClockTime>(std::chrono::nanoseconds(time).count());
}
