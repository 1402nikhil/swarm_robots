from launch import LaunchDescription
from launch.actions import ExecuteProcess


def generate_launch_description():

    esp32_micro_ros_agent_process = ExecuteProcess(
        cmd=[
            'ros2', 'run', 'micro_ros_agent', 'micro_ros_agent', 'serial',
            '--dev', '/dev/ttyUSB1'
        ],
        output='screen'
    )

    nodes = [
        esp32_micro_ros_agent_process,
    ]

    return LaunchDescription(nodes)