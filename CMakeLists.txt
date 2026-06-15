cmake_minimum_required(VERSION 3.8)
project(hz_subscriber)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(sensor_msgs REQUIRED)

add_library(hz_dummy_component SHARED
  src/hz_dummy_subscriber.cpp
)

target_compile_features(hz_dummy_component PUBLIC cxx_std_17)

target_include_directories(hz_dummy_component
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)

ament_target_dependencies(hz_dummy_component
  rclcpp
  rclcpp_components
  sensor_msgs
)

rclcpp_components_register_nodes(hz_dummy_component "hz_subscriber::HzDummySubscriber")

install(TARGETS
  hz_dummy_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

ament_package()
