#pragma once

#include "mbridge/types.h"

#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <optional>
#include <functional>
#include <cstdint>

namespace moss {
namespace mbridge {

class TypeConverter {
public:
    using ConvertFunc = std::function<std::vector<uint8_t>(const std::vector<uint8_t>&)>;

    TypeConverter() = default;

    void register_converter(const std::string& moss_type,
                           const std::string& external_type,
                           ConvertFunc to_external,
                           ConvertFunc to_moss);

    std::optional<std::vector<uint8_t>> convert_to_external(
        const std::string& moss_type,
        const std::vector<uint8_t>& moss_data);

    std::optional<std::vector<uint8_t>> convert_to_moss(
        const std::string& external_type,
        const std::vector<uint8_t>& external_data);

    bool has_converter(const std::string& moss_type) const;
    std::string get_external_type(const std::string& moss_type) const;

    void clear();

private:
    struct Converter {
        std::string external_type;
        ConvertFunc to_external;
        ConvertFunc to_moss;
    };

    mutable std::mutex mutex_;
    std::map<std::string, Converter> converters_;
};

class BuiltinConverters {
public:
    static void register_all(TypeConverter& converter);

    static std::vector<uint8_t> identity(const std::vector<uint8_t>& data);

    // String conversion
    static std::vector<uint8_t> ros_string_to_moss(const std::vector<uint8_t>& ros_data);
    static std::vector<uint8_t> moss_string_to_ros(const std::vector<uint8_t>& moss_data);

    // Twist conversion
    static std::vector<uint8_t> ros_twist_to_moss(const std::vector<uint8_t>& ros_data);
    static std::vector<uint8_t> moss_twist_to_ros(const std::vector<uint8_t>& moss_data);
};

}  // namespace mbridge
}  // namespace moss
