#include "Pipeline.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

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

    ErrorPtr error{raw_error};
    Pipeline pipeline{element};
    if (error) {
        throw std::runtime_error("Failed to parse pipeline: " + std::string(error->message));
    }

    return pipeline;
}

void Pipeline::play() {
    const GstStateChangeReturn ret = gst_element_set_state(pipeline_, GST_STATE_PLAYING);

    if (ret == GST_STATE_CHANGE_FAILURE) {
        throw std::runtime_error("Failed to set pipeline to PLAYING");
    }
}

PipelineEnd Pipeline::waitForEnd(std::chrono::milliseconds timeout) {
    BusPtr bus{gst_element_get_bus(pipeline_)};

    MessagePtr msg{gst_bus_timed_pop_filtered(
        bus.get(),
        toGstClockTime(timeout),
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

    ErrorPtr error{raw_error};
    GCharPtr debug{raw_debug};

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
