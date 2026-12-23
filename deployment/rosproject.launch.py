from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='image_getter',
            namespace='',
            executable='image_getter_node',
            name='image_getter',
            arguments=['--ros-args','--log-level', 'info' ]
        ),
        Node(
            package='image_processor',
            namespace='',
            executable='image_processor_node',
            name='image_processor',
            arguments=['--ros-args','--log-level', 'info' ]
        ),
        Node(
            package='models',
            namespace='',
            executable='models_node',
            name='models_node',
            arguments=['--ros-args','--log-level', 'info' ],
            output='both'
        ),
        Node(
            package='foxglove_bridge',
            namespace='',
            executable='foxglove_bridge',
            name='foxglove_bridge',
            arguments=['--ros-args','--log-level', 'info' ],
            output='both'
        ),    
    ])