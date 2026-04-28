#include "mbridge/topic_mapper.h"

namespace moss {
namespace mbridge {

bool TopicMapper::add_mapping(const std::string& moss_topic,
                              const std::string& external_topic,
                              const std::string& type_name,
                              BridgeDirection direction) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (mappings_.find(moss_topic) != mappings_.end()) {
        return false;
    }

    TopicMapping mapping;
    mapping.moss_topic = moss_topic;
    mapping.external_topic = external_topic;
    mapping.type_name = type_name;
    mapping.direction = direction;

    mappings_[moss_topic] = mapping;
    external_to_moss_[external_topic] = moss_topic;

    return true;
}

bool TopicMapper::remove_mapping(const std::string& moss_topic) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = mappings_.find(moss_topic);
    if (it == mappings_.end()) {
        return false;
    }

    external_to_moss_.erase(it->second.external_topic);
    mappings_.erase(it);

    return true;
}

bool TopicMapper::has_mapping(const std::string& moss_topic) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return mappings_.find(moss_topic) != mappings_.end();
}

std::optional<TopicMapping> TopicMapper::get_mapping(const std::string& moss_topic) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = mappings_.find(moss_topic);
    if (it == mappings_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<TopicMapping> TopicMapper::get_mapping_by_external(const std::string& external_topic) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = external_to_moss_.find(external_topic);
    if (it == external_to_moss_.end()) {
        return std::nullopt;
    }
    return get_mapping(it->second);
}

std::vector<TopicMapping> TopicMapper::get_all_mappings() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<TopicMapping> result;
    for (const auto& [_, mapping] : mappings_) {
        result.push_back(mapping);
    }
    return result;
}

std::vector<std::string> TopicMapper::get_moss_topics() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> topics;
    for (const auto& [topic, _] : mappings_) {
        topics.push_back(topic);
    }
    return topics;
}

std::vector<std::string> TopicMapper::get_external_topics() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<std::string> topics;
    for (const auto& [topic, _] : external_to_moss_) {
        topics.push_back(topic);
    }
    return topics;
}

void TopicMapper::record_inbound(const std::string& moss_topic, size_t bytes) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = mappings_.find(moss_topic);
    if (it != mappings_.end()) {
        it->second.msg_count_in++;
        it->second.bytes_in += bytes;
    }
}

void TopicMapper::record_outbound(const std::string& moss_topic, size_t bytes) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = mappings_.find(moss_topic);
    if (it != mappings_.end()) {
        it->second.msg_count_out++;
        it->second.bytes_out += bytes;
    }
}

void TopicMapper::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    mappings_.clear();
    external_to_moss_.clear();
}

}  // namespace mbridge
}  // namespace moss
