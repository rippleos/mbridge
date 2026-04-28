#include <gtest/gtest.h>
#include "mbridge/mbridge.h"
#include "mbridge/ros2_bridge.h"
#include "mbridge/autosar_bridge.h"

using namespace moss::mbridge;

TEST(MbridgeTest, Create) {
    Config config;
    config.name = "test_bridge";
    Mbridge bridge(config);
    EXPECT_FALSE(bridge.is_running());
}

TEST(MbridgeTest, Init) {
    Config config;
    config.name = "test_bridge";
    Mbridge bridge(config);
    EXPECT_TRUE(bridge.init());
}

TEST(MbridgeTest, StartStop) {
    Config config;
    config.name = "test_bridge";
    Mbridge bridge(config);
    bridge.init();
    EXPECT_TRUE(bridge.start());
    EXPECT_TRUE(bridge.is_running());
    bridge.stop();
    EXPECT_FALSE(bridge.is_running());
}

TEST(MbridgeTest, AddBridge) {
    Config config;
    config.name = "test_bridge";
    Mbridge bridge(config);
    bridge.init();

    ROS2Config ros2_config;
    ros2_config.name = "ros2_bridge";
    auto ros2_bridge = std::make_shared<ROS2Bridge>(ros2_config);

    EXPECT_TRUE(bridge.add_bridge(ros2_bridge));
    EXPECT_EQ(bridge.bridge_count(), 1);
}

TEST(ROS2BridgeTest, Create) {
    ROS2Config config;
    config.name = "ros2_bridge";
    ROS2Bridge bridge(config);
    EXPECT_FALSE(bridge.is_running());
}

TEST(ROS2BridgeTest, StartStop) {
    ROS2Config config;
    config.name = "ros2_bridge";
    ROS2Bridge bridge(config);
    EXPECT_TRUE(bridge.start());
    EXPECT_TRUE(bridge.is_running());
    bridge.stop();
    EXPECT_FALSE(bridge.is_running());
}

TEST(ROS2BridgeTest, AddTopicMapping) {
    ROS2Config config;
    config.name = "ros2_bridge";
    ROS2Bridge bridge(config);
    EXPECT_TRUE(bridge.add_topic_mapping("/moss/cmd_vel", "/cmd_vel", "geometry_msgs/Twist"));
}

TEST(AutosarBridgeTest, Create) {
    AutosarConfig config;
    config.name = "autosar_bridge";
    AutosarBridge bridge(config);
    EXPECT_FALSE(bridge.is_running());
}

TEST(AutosarBridgeTest, StartStop) {
    AutosarConfig config;
    config.name = "autosar_bridge";
    AutosarBridge bridge(config);
    EXPECT_TRUE(bridge.start());
    EXPECT_TRUE(bridge.is_running());
    bridge.stop();
    EXPECT_FALSE(bridge.is_running());
}
