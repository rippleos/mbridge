#pragma once

#include "mbridge/bridge_base.h"

#include <string>

namespace moss {
namespace mbridge {

struct AutosarConfig : public BridgeConfig {
    std::string instance_id;
    std::string ara_com_config;
};

// AUTOSAR Bridge - stub implementation
// Full implementation requires AUTOSAR AP runtime
class AutosarBridge : public BridgeBase {
public:
    explicit AutosarBridge(const AutosarConfig& config);
    ~AutosarBridge() override;

    bool start() override;
    void stop() override;
    bool is_running() const override;

    bool add_topic_mapping(const std::string& moss_topic,
                          const std::string& autosar_topic,
                          const std::string& type_name) override;
    bool remove_topic_mapping(const std::string& moss_topic) override;

    void set_service_instance(const std::string& service_id,
                             const std::string& instance_id);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace mbridge
}  // namespace moss
