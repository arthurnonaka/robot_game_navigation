from launch import LaunchDescription
from launch.actions import ExecuteProcess
from launch.substitutions import LaunchConfiguration

def generate_launch_description():
    sdf_file = LaunchConfiguration('world')

    return LaunchDescription([
        ExecuteProcess(
            cmd=['gz', 'sim', '-r', sdf_file],
            output='screen'
        )
    ])