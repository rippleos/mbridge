#pragma once

#include "mbridge/bridge_base.h"

#include <string>

namespace moss {
namespace mbridge {

struct ROS2Config : public BridgeConfig {
    std::string node_name{"moss_bridge"};
    std::string namespace_{""};
    bool use_intra_process{false};
};

// ROS2 Bridge - stub implementation
// Full implementation requires rclcpp dependency
class ROS2Bridge : public BridgeBase {
public:
    explicit ROS2Bridge(const ROS2Config& config);
    ~ROS2Bridge() override;

    bool start() override;
    void stop() override;
    bool is_running() const override;

    bool add_topic_mapping(const std::string& moss_topic,
                          const std::string& ros_topic,
                          const std::string& type_name) override;
    bool remove_topic_mapping(const std::string& moss_topic) override;

    void spin_once();
    void spin_some(size_t max_iterations = 100);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace mbridge
}  // namespace moss
