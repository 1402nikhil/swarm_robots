import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    adi_joy_params = os.path.join(get_package_share_directory('swarm_bringup'),'config','adi_joystick.yaml')
    manav_joy_params = os.path.join(get_package_share_directory('swarm_bringup'),'config','manav_joystick.yaml')

    # ── Joy nodes (one per joystick device) ──────────────────────────────────
    joy_adi = Node(
        package='joy',
        executable='joy_node',
        name='joy_node',
        namespace='adi',
        parameters=[adi_joy_params],
        output='screen'
    )

    joy_manav = Node(
        package='joy',
        executable='joy_node',
        name='joy_node',
        namespace='manav',
        parameters=[manav_joy_params],
        output='screen'
    )

    # ── Teleop nodes (convert joy → cmd_vel Twist) ────────────────────────────
    teleop_adi = Node(
        package='teleop_twist_joy',
        executable='teleop_node',
        name='teleop_node',
        namespace='adi',
        parameters=[adi_joy_params],
        output='screen'
    )

    teleop_manav = Node(
        package='teleop_twist_joy',
        executable='teleop_node',
        name='teleop_node',
        namespace='manav',
        parameters=[manav_joy_params],
        output='screen'
    )

    return LaunchDescription([
        joy_adi,
        joy_manav,
        teleop_adi,
        teleop_manav,
    ])