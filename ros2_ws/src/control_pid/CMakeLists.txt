cmake_minimum_required(VERSION 3.8)
project(control_pid)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

include_directories(include)

add_library(pid_lib
  src/pid.cpp
)

add_executable(pid_node src/pid_node.cpp)
target_link_libraries(pid_node pid_lib)
ament_target_dependencies(pid_node rclcpp)

# INSTALL RULES
install(
  TARGETS pid_node pid_lib
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY include/
  DESTINATION include/
)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_pid test/test_pid.cpp)
  target_link_libraries(test_pid pid_lib)
endif()

ament_package()
