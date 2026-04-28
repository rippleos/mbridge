cmake_minimum_required(VERSION 3.14)

find_package(GTest REQUIRED)

add_executable(mbridge_tests
    test_topic_mapper.cpp
    test_type_converter.cpp
    test_mbridge.cpp
)

target_link_libraries(mbridge_tests PRIVATE
    mbridge
    GTest::gtest
    GTest::gtest_main
)

target_include_directories(mbridge_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

add_test(NAME mbridge_tests COMMAND mbridge_tests)
