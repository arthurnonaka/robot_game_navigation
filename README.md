unset GTK_PATH

ros2 run ros_gz_bridge parameter_bridge /player_command_topic@std_msgs/msg/String@gz.msgs.StringMsg
ros2 run ros_gz_bridge parameter_bridge /enemy/enemy_command_topic@std_msgs/msg/String@gz.msgs.StringMsg

export GZ_SIM_RESOURCE_PATH=$GZ_SIM_RESOURCE_PATH:/home/nonaka/projects/ros2_ws/src/robot_game_navigation/models