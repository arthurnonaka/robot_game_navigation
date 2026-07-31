from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='robot_game_navigation',
            executable='mobile_robot_navigation_node',
            name='mobile_robot_navigation_node',
            output='screen'
        )
    ])
