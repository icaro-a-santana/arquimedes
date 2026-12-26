from launch import LaunchDescription
from launch_ros.actions import Node
import os

def generate_launch_description():
    venv_site = os.path.expanduser(
        "~/Desktop/ros2project/venv/yolo/lib/python3.10/site-packages")
    python_path = venv_site + os.pathsep + os.environ.get("PYTHONPATH", "")

    launch_dir = os.path.dirname(os.path.realpath(__file__))
    config =  os.path.abspath(os.path.join(launch_dir, 'config', 'parameters.yaml'))

    return LaunchDescription([
        Node(
            package='image_getter',
            namespace='',
            executable='image_getter_node',
            name='image_getter_node',
            arguments=['--ros-args','--log-level', 'info' ],
            parameters=[config]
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
            output='both',
            additional_env={"PYTHONPATH": python_path}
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