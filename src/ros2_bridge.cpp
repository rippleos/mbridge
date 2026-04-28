#include "mbridge/ros2_bridge.h"
#include "mbridge/topic_mapper.h"

namespace moss {
namespace mbridge {

struct ROS2Bridge::Impl {
    TopicMapper mapper;
};

ROS2Bridge::ROS2Bridge(const ROS2Config& config)
    : BridgeBase(config)
    , impl_(std::make_unique<Impl>()) {}

ROS2Bridge::~ROS2Bridge() {
    stop();
}

bool ROS2Bridge::start() {
    if (running_) return true;
    running_ = true;
    return true;
}

void ROS2Bridge::stop() {
    running_ = false;
}

bool ROS2Bridge::is_running() const {
    return running_;
}

bool ROS2Bridge::add_topic_mapping(const std::string& moss_topic,
                                   const std::string& ros_topic,
                                   const std::string& type_name) {
    return impl_->mapper.add_mapping(moss_topic, ros_topic, type_name);
}

bool ROS2Bridge::remove_topic_mapping(const std::string& moss_topic) {
    return impl_->mapper.remove_mapping(moss_topic);
}

void ROS2Bridge::spin_once() {
    // Stub - requires rclcpp
}

void ROS2Bridge::spin_some(size_t max_iterations) {
    (void)max_iterations;
    // Stub - requires rclcpp
}

}  // namespace mbridge
}  // namespace moss
