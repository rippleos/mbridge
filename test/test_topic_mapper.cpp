#include <gtest/gtest.h>
#include "mbridge/topic_mapper.h"

using namespace moss::mbridge;

TEST(TopicMapperTest, AddMapping) {
    TopicMapper mapper;
    EXPECT_TRUE(mapper.add_mapping("/moss/topic", "/ros/topic", "std_msgs/String"));
    EXPECT_TRUE(mapper.has_mapping("/moss/topic"));
}

TEST(TopicMapperTest, RemoveMapping) {
    TopicMapper mapper;
    mapper.add_mapping("/moss/topic", "/ros/topic", "std_msgs/String");
    EXPECT_TRUE(mapper.remove_mapping("/moss/topic"));
    EXPECT_FALSE(mapper.has_mapping("/moss/topic"));
}

TEST(TopicMapperTest, GetMapping) {
    TopicMapper mapper;
    mapper.add_mapping("/moss/topic", "/ros/topic", "std_msgs/String");
    auto mapping = mapper.get_mapping("/moss/topic");
    EXPECT_TRUE(mapping.has_value());
    EXPECT_EQ(mapping->moss_topic, "/moss/topic");
}

TEST(TopicMapperTest, GetAllMappings) {
    TopicMapper mapper;
    mapper.add_mapping("/moss/a", "/ros/a", "type_a");
    mapper.add_mapping("/moss/b", "/ros/b", "type_b");
    auto mappings = mapper.get_all_mappings();
    EXPECT_EQ(mappings.size(), 2);
}
