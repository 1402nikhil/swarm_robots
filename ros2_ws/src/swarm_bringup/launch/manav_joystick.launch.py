import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    manav_joy_params = os.path.join(get_package_share_directory('swarm_bringup'),'config','manav_joystick.yaml')

    joy_manav = Node(
        package='joy',
        executable='joy_node',
        name='joy_node',
        namespace='manav',
        parameters=[manav_joy_params],
        output='screen'
    )

    # ── Teleop nodes (convert joy → cmd_vel Twist) ────────────────────────────

    teleop_manav = Node(
        package='teleop_twist_joy',
        executable='teleop_node',
        name='teleop_node',
        namespace='manav',
        parameters=[manav_joy_params],
        remappings=[('cmd_vel', 'diff_drive_controller/cmd_vel')],
        output='screen'
    )

    return LaunchDescription([
        joy_manav,
        teleop_manav,
    ])