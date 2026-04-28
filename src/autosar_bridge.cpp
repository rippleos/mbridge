#include "mbridge/autosar_bridge.h"
#include "mbridge/topic_mapper.h"
#include <map>

namespace moss {
namespace mbridge {

struct AutosarBridge::Impl {
    TopicMapper mapper;
    std::map<std::string, std::string> service_instances;
};

AutosarBridge::AutosarBridge(const AutosarConfig& config)
    : BridgeBase(config)
    , impl_(std::make_unique<Impl>()) {}

AutosarBridge::~AutosarBridge() {
    stop();
}

bool AutosarBridge::start() {
    if (running_) return true;
    running_ = true;
    return true;
}

void AutosarBridge::stop() {
    running_ = false;
}

bool AutosarBridge::is_running() const {
    return running_;
}

bool AutosarBridge::add_topic_mapping(const std::string& moss_topic,
                                      const std::string& autosar_topic,
                                      const std::string& type_name) {
    return impl_->mapper.add_mapping(moss_topic, autosar_topic, type_name);
}

bool AutosarBridge::remove_topic_mapping(const std::string& moss_topic) {
    return impl_->mapper.remove_mapping(moss_topic);
}

void AutosarBridge::set_service_instance(const std::string& service_id,
                                         const std::string& instance_id) {
    impl_->service_instances[service_id] = instance_id;
}

}  // namespace mbridge
}  // namespace moss
