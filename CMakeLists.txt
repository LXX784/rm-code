cmake_minimum_required(VERSION 3.8)
project(hik_camera_publisher)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED)

add_executable(hik_node src/hik_camera.cpp)
target_include_directories(hik_node PRIVATE
  include
  /opt/MVS/include
)
target_link_directories(hik_node PRIVATE /opt/MVS/lib/64)

target_link_libraries(hik_node
  rclcpp::rclcpp
  sensor_msgs::sensor_msgs__rosidl_typesupport_cpp
  cv_bridge::cv_bridge
  opencv_core
  MvCameraControl
)

install(TARGETS
  hik_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
