#pragma once

#include "mbridge/types.h"

#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <optional>
#include <cstdint>

namespace moss {
namespace mbridge {

struct TopicMapping {
    std::string moss_topic;
    std::string external_topic;
    std::string type_name;
    BridgeDirection direction{BridgeDirection::BIDIRECTIONAL};
    bool active{true};

    uint64_t msg_count_in{0};
    uint64_t msg_count_out{0};
    uint64_t bytes_in{0};
    uint64_t bytes_out{0};
};

class TopicMapper {
public:
    TopicMapper() = default;

    bool add_mapping(const std::string& moss_topic,
                    const std::string& external_topic,
                    const std::string& type_name,
                    BridgeDirection direction = BridgeDirection::BIDIRECTIONAL);

    bool remove_mapping(const std::string& moss_topic);
    bool has_mapping(const std::string& moss_topic) const;

    std::optional<TopicMapping> get_mapping(const std::string& moss_topic) const;
    std::optional<TopicMapping> get_mapping_by_external(const std::string& external_topic) const;

    std::vector<TopicMapping> get_all_mappings() const;
    std::vector<std::string> get_moss_topics() const;
    std::vector<std::string> get_external_topics() const;

    void record_inbound(const std::string& moss_topic, size_t bytes);
    void record_outbound(const std::string& moss_topic, size_t bytes);

    void clear();

private:
    mutable std::mutex mutex_;
    std::map<std::string, TopicMapping> mappings_;
    std::map<std::string, std::string> external_to_moss_;
};

}  // namespace mbridge
}  // namespace moss
