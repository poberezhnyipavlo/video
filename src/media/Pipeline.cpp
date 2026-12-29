#include "Pipeline.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

namespace {

struct BusDeleter {
    void operator()(GstBus* bus) const { gst_object_unref(bus); }
};

struct MessageDeleter {
    void operator()(GstMessage* msg) const { gst_message_unref(msg); }
};

struct ErrorDeleter {
    void operator()(GError* error) const { g_error_free(error); }
};

struct DebugDeleter {
    void operator()(gchar* debug) const { g_free(debug); }
};

}  // namespace

Pipeline::Pipeline(GstElement* pipeline) : pipeline_(pipeline) {}

Pipeline::Pipeline(Pipeline&& other) noexcept
    : pipeline_(std::exchange(other.pipeline_, nullptr)) {}

Pipeline& Pipeline::operator=(Pipeline&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    release();

    pipeline_ = std::exchange(other.pipeline_, nullptr);

    return *this;
}

Pipeline::~Pipeline() { release(); }

Pipeline Pipeline::parse(const std::string& description) {
    GError* raw_error = nullptr;
    GstElement* element = gst_parse_launch(description.c_str(), &raw_error);

    std::unique_ptr<GError, ErrorDeleter> error{raw_error};
    Pipeline pipeline{element};
    if (error) {
        throw std::runtime_error(error->message);
    }

    return pipeline;
}

void Pipeline::play() {
    const GstStateChangeReturn ret = gst_element_set_state(pipeline_, GST_STATE_PLAYING);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        throw std::runtime_error("error during playing");
    }

    std::cout << "playing...\n";
}

PipelineEnd Pipeline::waitForEnd(std::chrono::milliseconds timeout) {
    std::unique_ptr<GstBus, BusDeleter> bus{gst_element_get_bus(pipeline_)};

    std::unique_ptr<GstMessage, MessageDeleter> msg{gst_bus_timed_pop_filtered(
        bus.get(),
        std::chrono::nanoseconds(timeout).count(),
        static_cast<GstMessageType>(GST_MESSAGE_ERROR | GST_MESSAGE_EOS)
    )};

    if (!msg) {
        return PipelineEnd::kTimeout;
    }

    if (GST_MESSAGE_TYPE(msg.get()) == GST_MESSAGE_EOS) {
        return PipelineEnd::kEos;
    }

    GError* raw_error = nullptr;
    gchar* raw_debug = nullptr;

    gst_message_parse_error(msg.get(), &raw_error, &raw_debug);

    std::unique_ptr<GError, ErrorDeleter> error{raw_error};
    std::unique_ptr<gchar, DebugDeleter> debug{raw_debug};

    std::cerr << "message: " << error->message
              << " debug: " << (debug.get() ? debug.get() : "unknown") << '\n';

    return PipelineEnd::kError;
}

void Pipeline::release() {
    if (pipeline_ == nullptr) {
        return;
    }
    gst_element_set_state(pipeline_, GST_STATE_NULL);
    gst_object_unref(pipeline_);
    pipeline_ = nullptr;
}

std::string_view toString(PipelineEnd end) {
    switch (end) {
        case PipelineEnd::kEos:
            return "Eos";
        case PipelineEnd::kTimeout:
            return "Timeout";
        case PipelineEnd::kError:
            return "Error";
    }

    return "Unknown";
}

ElementPtr Pipeline::element(const std::string& name) const {
    GstElement* raw_element = gst_bin_get_by_name(GST_BIN(pipeline_), name.c_str());

    if (raw_element == nullptr) {
        throw std::runtime_error("Pipeline has no element named '" + name + "'");
    }

    return ElementPtr(raw_element);
}
