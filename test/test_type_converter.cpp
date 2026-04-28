#include <gtest/gtest.h>
#include "mbridge/type_converter.h"

using namespace moss::mbridge;

TEST(TypeConverterTest, RegisterConverter) {
    TypeConverter converter;
    converter.register_converter("moss.String", "std_msgs/String",
                                  [](const auto& d) { return d; },
                                  [](const auto& d) { return d; });
    EXPECT_TRUE(converter.has_converter("moss.String"));
}

TEST(TypeConverterTest, ConvertToExternal) {
    TypeConverter converter;
    converter.register_converter("moss.Int", "std_msgs/Int32",
                                  [](const auto& d) {
                                      std::vector<uint8_t> result = {0xFF};
                                      result.insert(result.end(), d.begin(), d.end());
                                      return result;
                                  },
                                  [](const auto& d) { return d; });

    std::vector<uint8_t> data = {1, 2, 3};
    auto result = converter.convert_to_external("moss.Int", data);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 4);
}

TEST(TypeConverterTest, BuiltinConverters) {
    TypeConverter converter;
    BuiltinConverters::register_all(converter);
    EXPECT_TRUE(converter.has_converter("moss.String"));
    EXPECT_TRUE(converter.has_converter("moss.Twist"));
}
