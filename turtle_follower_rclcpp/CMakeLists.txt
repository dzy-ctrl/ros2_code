
cmake_minimum_required(VERSION 3.20)
project(turtle_follow_rclcpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找依赖
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(turtlesim_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)

# 创建可执行程序
add_executable(turtle_follower src/turtle_follower.cpp)

# 配置依赖
target_link_libraries(turtle_follower
  PUBLIC
  rclcpp::rclcpp
  turtlesim_msgs::turtlesim_msgs__rosidl_typesupport_cpp
  geometry_msgs::geometry_msgs__rosidl_typesupport_cpp
)

# 安装可执行程序
install(TARGETS
  turtle_follower
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
