#include "mbridge/mbridge.h"

namespace moss {
namespace mbridge {

Mbridge::Mbridge(const Config& config)
    : config_(config)
    , topic_mapper_(std::make_unique<TopicMapper>())
    , type_converter_(std::make_unique<TypeConverter>()) {}

Mbridge::~Mbridge() {
    stop();
}

bool Mbridge::init() {
    BuiltinConverters::register_all(*type_converter_);
    return true;
}

bool Mbridge::start() {
    if (running_) return true;

    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& [name, bridge] : bridges_) {
        if (!bridge->start()) {
            return false;
        }
    }

    running_ = true;
    return true;
}

void Mbridge::stop() {
    if (!running_) return;

    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& [name, bridge] : bridges_) {
        bridge->stop();
    }

    running_ = false;
}

bool Mbridge::add_bridge(std::shared_ptr<BridgeBase> bridge) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!bridge) return false;

    const std::string& name = bridge->name();
    if (bridges_.find(name) != bridges_.end()) {
        return false;
    }

    bridges_[name] = bridge;
    return true;
}

bool Mbridge::remove_bridge(const std::string& name) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = bridges_.find(name);
    if (it == bridges_.end()) {
        return false;
    }

    it->second->stop();
    bridges_.erase(it);
    return true;
}

std::shared_ptr<BridgeBase> Mbridge::get_bridge(const std::string& name) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = bridges_.find(name);
    if (it == bridges_.end()) {
        return nullptr;
    }
    return it->second;
}

std::vector<std::string> Mbridge::get_bridge_names() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> names;
    for (const auto& [name, _] : bridges_) {
        names.push_back(name);
    }
    return names;
}

size_t Mbridge::bridge_count() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return bridges_.size();
}

}  // namespace mbridge
}  // namespace moss
