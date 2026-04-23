import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():

    use_sim_time = LaunchConfiguration('use_sim_time')
    known_init_poses = LaunchConfiguration('known_init_poses')

    declare_use_sim_time = DeclareLaunchArgument(
        'use_sim_time', default_value='true')

    declare_known_init_poses = DeclareLaunchArgument(
        'known_init_poses', default_value='true',
        description='Whether robots have known initial poses')

    map_merge_node = Node(
        package='multirobot_map_merge',
        executable='map_merge',
        name='map_merge',
        output='screen',
        parameters=[{
            'use_sim_time': use_sim_time,
            'merging_rate': 0.5,           # how often to merge (Hz)
            'discovery_rate': 0.1,          # how often to look for new maps
            'estimation_rate': 0.1,         # pose estimation rate (unknown poses mode)
            'known_init_poses': known_init_poses,
            'estimation_confidence': 1.0,

            # ── robot1 initial pose in the merged map frame ──
            'robot1.map_topic': '/robot1/map',
            'robot1.initial_pose.x': 0.0,
            'robot1.initial_pose.y': 0.0,
            'robot1.initial_pose.z': 0.0,
            'robot1.initial_pose.yaw': 0.0,

            # ── robot2 initial pose in the merged map frame ──
            'robot2.map_topic': '/robot2/map',
            'robot2.initial_pose.x': 5.0,   # offset by real-world spawn distance
            'robot2.initial_pose.y': 0.0,
            'robot2.initial_pose.z': 0.0,
            'robot2.initial_pose.yaw': 0.0,
        }],
        remappings=[
            ('/map', '/merged_map'),   # merged output topic
        ]
    )

    ld = LaunchDescription()
    ld.add_action(declare_use_sim_time)
    ld.add_action(declare_known_init_poses)
    ld.add_action(map_merge_node)
    return ld