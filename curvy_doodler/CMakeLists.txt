cmake_minimum_required(VERSION 3.20)
project(curvy_doodler)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_target_dependencies REQUIRED)

find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(shape_msgs REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(assimp REQUIRED)

# Create C++ executable
add_executable(draw_node # target
 src/draw_node.cpp # files use for this target
 )

target_link_libraries(draw_node PUBLIC
  rclcpp::rclcpp
  ${geometry_msgs_TARGETS}
  ${shape_msgs_TARGETS}
  ament_index_cpp::ament_index_cpp
  assimp::assimp
)

# Install executable
install(
  TARGETS draw_node
  DESTINATION lib/${PROJECT_NAME}
)

install(
  DIRECTORY launch config meshes
  DESTINATION share/${PROJECT_NAME}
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

ament_package()
