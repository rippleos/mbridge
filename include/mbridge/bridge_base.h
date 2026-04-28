#pragma once

#include "mbridge/types.h"

#include <string>
#include <chrono>
#include <memory>
#include <atomic>
#include <functional>

namespace moss {
namespace mbridge {

struct BridgeConfig {
    std::string name;
    BridgeDirection direction{BridgeDirection::BIDIRECTIONAL};
    bool auto_start{true};
    uint32_t queue_size{10};
    std::chrono::milliseconds timeout{1000};
};

class BridgeBase {
public:
    explicit BridgeBase(const BridgeConfig& config);
    virtual ~BridgeBase() = default;

    BridgeBase(const BridgeBase&) = delete;
    BridgeBase& operator=(const BridgeBase&) = delete;

    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool is_running() const = 0;

    virtual bool add_topic_mapping(const std::string& moss_topic,
                                   const std::string& external_topic,
                                   const std::string& type_name) = 0;
    virtual bool remove_topic_mapping(const std::string& moss_topic) = 0;

    const std::string& name() const { return config_.name; }
    const BridgeConfig& config() const { return config_; }

protected:
    BridgeConfig config_;
    std::atomic<bool> running_{false};
};

}  // namespace mbridge
}  // namespace moss
