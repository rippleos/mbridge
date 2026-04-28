#pragma once

#include "mbridge/types.h"
#include "mbridge/bridge_base.h"
#include "mbridge/topic_mapper.h"
#include "mbridge/type_converter.h"

#include <memory>
#include <string>
#include <vector>

namespace moss {
namespace mbridge {

struct Config {
    std::string name;
    BridgeType type{BridgeType::ROS2};
    bool auto_start{true};
    uint32_t queue_size{10};
};

class Mbridge {
public:
    explicit Mbridge(const Config& config);
    ~Mbridge();

    Mbridge(const Mbridge&) = delete;
    Mbridge& operator=(const Mbridge&) = delete;

    bool init();
    bool start();
    void stop();

    TopicMapper& topic_mapper() { return *topic_mapper_; }
    TypeConverter& type_converter() { return *type_converter_; }

    bool add_bridge(std::shared_ptr<BridgeBase> bridge);
    bool remove_bridge(const std::string& name);
    std::shared_ptr<BridgeBase> get_bridge(const std::string& name) const;

    std::vector<std::string> get_bridge_names() const;
    size_t bridge_count() const;

    bool is_running() const { return running_; }

private:
    Config config_;
    bool running_{false};

    std::unique_ptr<TopicMapper> topic_mapper_;
    std::unique_ptr<TypeConverter> type_converter_;

    mutable std::mutex mutex_;
    std::map<std::string, std::shared_ptr<BridgeBase>> bridges_;
};

}  // namespace mbridge
}  // namespace moss
