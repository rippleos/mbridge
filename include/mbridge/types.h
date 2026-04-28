#pragma once

#include <cstdint>
#include <string>

namespace moss {
namespace mbridge {

constexpr const char* MBRIDGE_VERSION = "0.1.0";

enum class MbridgeError {
    OK = 0,
    INVALID_CONFIG = 1,
    BRIDGE_START_FAILED = 2,
    TOPIC_MAPPING_FAILED = 3,
    TYPE_CONVERT_FAILED = 4,
    CONNECTION_FAILED = 5,
};

inline const char* mbridge_error_str(MbridgeError err) {
    switch (err) {
        case MbridgeError::OK: return "OK";
        case MbridgeError::INVALID_CONFIG: return "Invalid configuration";
        case MbridgeError::BRIDGE_START_FAILED: return "Bridge start failed";
        case MbridgeError::TOPIC_MAPPING_FAILED: return "Topic mapping failed";
        case MbridgeError::TYPE_CONVERT_FAILED: return "Type conversion failed";
        case MbridgeError::CONNECTION_FAILED: return "Connection failed";
        default: return "Unknown error";
    }
}

enum class BridgeDirection {
    TO_EXTERNAL,
    FROM_EXTERNAL,
    BIDIRECTIONAL
};

enum class BridgeType {
    ROS2,
    AUTOSAR,
    LEGACY,
    CUSTOM
};

}  // namespace mbridge
}  // namespace moss
