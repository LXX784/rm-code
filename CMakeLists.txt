cmake_minimum_required(VERSION 3.8)
project(length_mean_node)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()
add_executable(array_publisher src/array_publisher.cpp)
ament_target_dependencies(array_publisher rclcpp example_interfaces)
install(TARGETS array_publisher DESTINATION lib/${PROJECT_NAME})
add_executable(array_subscriber src/array_subscriber.cpp)
ament_target_dependencies(array_subscriber rclcpp example_interfaces)
target_link_libraries(array_subscriber mean_length_lib)
install(TARGETS array_subscriber DESTINATION lib/${PROJECT_NAME})
add_library(mean_length_lib src/mean_length.cpp)
target_include_directories(mean_length_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(mean_length_lib PUBLIC include)
ament_target_dependencies(mean_length_lib)
add_executable(test_length_mean test/test_length_mean.cpp)
target_link_libraries(test_length_mean mean_length_lib)
install(TARGETS test_length_mean DESTINATION lib/${PROJECT_NAME})
ament_package()
