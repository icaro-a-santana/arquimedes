from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='image_getter',
            namespace='',
            executable='image_getter_node',
            name='image_getter',
            arguments=['--ros-args','--log-level', 'error' ]

        ),
        Node(
            package='foxglove_bridge',
            namespace='',
            executable='foxglove_bridge',
            name='foxglove_bridge',
            arguments=['--ros-args','--log-level', 'error' ],
            output='both'
        ),
    ])