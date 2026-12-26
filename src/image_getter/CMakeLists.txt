cmake_minimum_required(VERSION 3.8)
project(image_getter)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED)

#Executables
add_executable(image_getter_node 
src/image_getter_node.cpp
src/image_compressor.cpp 
src/image_driver.cpp
)

target_include_directories(image_getter_node PRIVATE include )
ament_target_dependencies(image_getter_node rclcpp std_msgs sensor_msgs cv_bridge)

target_link_libraries(image_getter_node
  ${OpenCV_LIBS}
)

install(TARGETS
  image_getter_node
  DESTINATION lib/${PROJECT_NAME}
)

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

# # Image compressor testing
# add_executable(test_image_compressor
#   test/test_image_compressor.cpp
#   src/image_compressor.cpp)
# target_include_directories(
#   test_image_compressor PRIVATE
#   include
# )
# target_link_libraries(
#   test_image_compressor 
#   ${OpenCV_LIBS}
#   ${rclcpp_TARGETS}
#   ${cv_bridge_TARGETS}
# )

# # Image Driver testing
# add_executable(test_image_driver
#   test/test_image_driver.cpp
#   src/image_driver.cpp)
# target_include_directories(
#   test_image_driver PRIVATE
#   include
# )
# target_link_libraries(
#   test_image_driver 
#   ${OpenCV_LIBS}
#   ${rclcpp_TARGETS}
#   ${cv_bridge_TARGETS}
# )

ament_package()
