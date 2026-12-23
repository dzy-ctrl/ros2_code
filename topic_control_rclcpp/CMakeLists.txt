cmake_minimum_required(VERSION 3.20)
project(topic_control_rclcpp)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(std_msgs REQUIRED)
find_package(topic_control_interfaces REQUIRED)

add_executable(message_counter src/message_counter.cpp)

target_compile_features(message_counter PUBLIC cxx_std_17)

target_include_directories(message_counter PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_link_libraries(message_counter
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  ${std_msgs_TARGETS}
  ${topic_control_interfaces_TARGETS}
)

install(TARGETS message_counter DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY include/ DESTINATION include)

install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})

ament_package()