from launch import LaunchDescription
from launch.actions import ExecuteProcess


def generate_launch_description():

    micro_ros_agent_process = ExecuteProcess(
        cmd=[
            'ros2', 'run', 'micro_ros_agent', 'micro_ros_agent', 'serial',
            '--dev', '/dev/ttyUSB0'
        ],
        output='screen'
    )

    nodes = [
        micro_ros_agent_process,
    ]

    return LaunchDescription(nodes)