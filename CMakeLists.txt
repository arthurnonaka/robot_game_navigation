cmake_minimum_required(VERSION 3.8)
project(robot_game_navigation)

# Garantir boas flags de compilação
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Dependências ROS2 e externas
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_runtime REQUIRED)
find_package(robot_navigation_game_interfaces REQUIRED)
find_package(yaml-cpp REQUIRED)
find_package(ros_gz_interfaces REQUIRED)

# Incluir diretórios de cabeçalhos
include_directories(
  include
)

# Criar o executável principal
add_executable(base_object_node
  src/base_object.cpp
  src/robot.cpp
  src/interface_player.cpp
  src/obstacle.cpp
  src/player_robot.cpp
  src/enemy_robot.cpp
  src/clock.cpp
  src/gazebo_launcher.cpp
  src/game_controller.cpp
  src/config_loader.cpp
  src/enemy_controller.cpp
  src/score_dao.cpp
  src/main.cpp
)

# Declarar dependências ROS2
ament_target_dependencies(base_object_node
  rclcpp
  std_msgs
  rosidl_default_runtime
  ros_gz_interfaces
  robot_navigation_game_interfaces
)

# Vincular biblioteca yaml-cpp (externa)
target_link_libraries(base_object_node yaml-cpp)

# Instalar executável
install(TARGETS
  base_object_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

# Exportar dependências
ament_export_dependencies(
  rclcpp
  std_msgs
  rosidl_default_runtime
  robot_navigation_game_interfaces
  yaml-cpp
)

ament_package()
