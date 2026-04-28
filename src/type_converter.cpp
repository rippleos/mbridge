#include "mbridge/type_converter.h"
#include <cstring>

namespace moss {
namespace mbridge {

void TypeConverter::register_converter(const std::string& moss_type,
                                       const std::string& external_type,
                                       ConvertFunc to_external,
                                       ConvertFunc to_moss) {
    std::lock_guard<std::mutex> lock(mutex_);
    Converter conv;
    conv.external_type = external_type;
    conv.to_external = std::move(to_external);
    conv.to_moss = std::move(to_moss);
    converters_[moss_type] = conv;
}

std::optional<std::vector<uint8_t>> TypeConverter::convert_to_external(
    const std::string& moss_type,
    const std::vector<uint8_t>& moss_data) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = converters_.find(moss_type);
    if (it == converters_.end() || !it->second.to_external) {
        return std::nullopt;
    }
    return it->second.to_external(moss_data);
}

std::optional<std::vector<uint8_t>> TypeConverter::convert_to_moss(
    const std::string& external_type,
    const std::vector<uint8_t>& external_data) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [moss_type, conv] : converters_) {
        if (conv.external_type == external_type && conv.to_moss) {
            return conv.to_moss(external_data);
        }
    }
    return std::nullopt;
}

bool TypeConverter::has_converter(const std::string& moss_type) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return converters_.find(moss_type) != converters_.end();
}

std::string TypeConverter::get_external_type(const std::string& moss_type) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = converters_.find(moss_type);
    if (it == converters_.end()) {
        return "";
    }
    return it->second.external_type;
}

void TypeConverter::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    converters_.clear();
}

std::vector<uint8_t> BuiltinConverters::identity(const std::vector<uint8_t>& data) {
    return data;
}

void BuiltinConverters::register_all(TypeConverter& converter) {
    // String
    converter.register_converter("moss.String", "std_msgs/String",
                                 &ros_string_to_moss, &moss_string_to_ros);

    // Twist
    converter.register_converter("moss.Twist", "geometry_msgs/Twist",
                                 &ros_twist_to_moss, &moss_twist_to_ros);

    // Passthrough for unknown types
    converter.register_converter("moss.Raw", "std_msgs/UInt8MultiArray",
                                 &identity, &identity);
}

std::vector<uint8_t> BuiltinConverters::ros_string_to_moss(const std::vector<uint8_t>& ros_data) {
    // Simplified: pass through with prefix
    std::vector<uint8_t> result = {'M', 'O', 'S', 'S'};
    result.insert(result.end(), ros_data.begin(), ros_data.end());
    return result;
}

std::vector<uint8_t> BuiltinConverters::moss_string_to_ros(const std::vector<uint8_t>& moss_data) {
    // Simplified: remove prefix
    if (moss_data.size() > 4 && moss_data[0] == 'M' && moss_data[1] == 'O') {
        return std::vector<uint8_t>(moss_data.begin() + 4, moss_data.end());
    }
    return moss_data;
}

std::vector<uint8_t> BuiltinConverters::ros_twist_to_moss(const std::vector<uint8_t>& ros_data) {
    // Simplified conversion
    std::vector<uint8_t> result = {'T', 'W', 'I', 'S', 'T'};
    result.insert(result.end(), ros_data.begin(), ros_data.end());
    return result;
}

std::vector<uint8_t> BuiltinConverters::moss_twist_to_ros(const std::vector<uint8_t>& moss_data) {
    if (moss_data.size() > 5) {
        return std::vector<uint8_t>(moss_data.begin() + 5, moss_data.end());
    }
    return moss_data;
}

}  // namespace mbridge
}  // namespace moss
