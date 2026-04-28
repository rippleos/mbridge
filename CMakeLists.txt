cmake_minimum_required(VERSION 3.14)
option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(MBRIDGE_ENABLE_ROS2 "Enable ROS2 bridge" OFF)
option(MBRIDGE_BUILD_TESTS "Build mbridge tests" OFF)
project(mbridge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_library(mbridge SHARED
    src/mbridge.cpp
    src/bridge_base.cpp
    src/topic_mapper.cpp
    src/type_converter.cpp
    src/ros2_bridge.cpp
    src/autosar_bridge.cpp
)

target_include_directories(mbridge PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(mbridge PUBLIC
    Threads::Threads
)

if(MBRIDGE_ENABLE_ROS2)
    find_package(rclcpp REQUIRED)
    target_link_libraries(mbridge PUBLIC rclcpp::rclcpp)
    target_compile_definitions(mbridge PUBLIC MBRIDGE_ENABLE_ROS2)
endif()

target_compile_options(mbridge PRIVATE -Wall -Wextra -Wpedantic)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS mbridge EXPORT mbridgeTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT mbridgeTargets
    FILE mbridgeTargets.cmake
    NAMESPACE mbridge::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/mbridge
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/mbridgeConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/mbridgeConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/mbridge
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/mbridgeConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/mbridgeConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/mbridgeConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/mbridge
)

if(MBRIDGE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()
