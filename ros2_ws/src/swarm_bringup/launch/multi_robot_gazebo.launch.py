from launch import LaunchDescription
from launch.actions import RegisterEventHandler, DeclareLaunchArgument, IncludeLaunchDescription, GroupAction
from launch.event_handlers import OnProcessStart
from launch.substitutions import Command, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node, PushRosNamespace
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource
import yaml
import tempfile
import os

def generate_launch_description():

    is_sim = LaunchConfiguration('is_sim')

    declare_is_sim = DeclareLaunchArgument(
        'is_sim',
        default_value='true'
    )

    urdf_path = PathJoinSubstitution([
        FindPackageShare('swarm_description'),
        'urdf',
        'swarm_robot.xacro'
    ])

    gazebo_config_path = PathJoinSubstitution([
        FindPackageShare('swarm_bringup'),
        'config',
        'gazebo_bridge.yaml'
    ])

    rviz_config_path = PathJoinSubstitution([
        FindPackageShare('swarm_bringup'),
        'rviz',
        'nav2_config.rviz'
    ])

    world_path = PathJoinSubstitution([
        FindPackageShare('swarm_bringup'),
        'worlds', 
        'sim',
        'sim.sdf'
        # 'arena_world.sdf'
    ])

    # Gazebo
    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('ros_gz_sim'),
                'launch',
                'gz_sim.launch.py'
            ])
        ]),
        launch_arguments={
            'gz_args': ['-r ', world_path]
        }.items()
    )

    # Bridge (shared)
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        parameters=[{
            'config_file': gazebo_config_path
        }]
    )

    def create_robot(robot_name, x, y, yaw):
        
        controller_config_path = PathJoinSubstitution([
            FindPackageShare('swarm_bringup'),
            'config',
            f'{robot_name}_controller.yaml'   # adi_controller.yaml / manav_controller.yaml
        ])

        # Robot State Publisher
        rsp = Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            namespace=robot_name,
            parameters=[{
                'robot_description': Command([
                    'xacro ',
                    urdf_path,
                    ' ',
                    'robot_name:=', robot_name,
                    ' ',
                    'is_sim:=', is_sim,
                    ' controller_yaml:=', controller_config_path
                ])
            }]
        )

        # Spawn
        spawn = Node(
            package='ros_gz_sim',
            executable='create',
            arguments=[
                '-name', robot_name,
                '-topic', f'/{robot_name}/robot_description',
                '-x', str(x),
                '-y', str(y),
                '-z', '0.0',
                '-Y', str(yaw)
            ]
        )

        # Controllers
        joint_state_broadcaster = Node(
            package='controller_manager',
            executable='spawner',
            namespace=robot_name,
            arguments=['joint_state_broadcaster']
        )

        diff_drive_controller = Node(
            package='controller_manager',
            executable='spawner',
            namespace=robot_name,
            arguments=['diff_drive_controller']
        )

        # Controller sequencing
        delay_jsb = RegisterEventHandler(
            event_handler=OnProcessStart(
                target_action=spawn,
                on_start=[joint_state_broadcaster],
            )
        )

        delay_dd = RegisterEventHandler(
            event_handler=OnProcessStart(
                target_action=joint_state_broadcaster,
                on_start=[diff_drive_controller],
            )
        )

        return GroupAction([
            # PushRosNamespace(robot_name),
            rsp,
            spawn,
            delay_jsb,
            delay_dd
        ])

    # Two robots
    adi = create_robot('adi', 1.0, 0.0, 0.0)
    manav = create_robot('manav', 1.0, 2.0, 0.0)

    # RViz (optional: usually single)
    rviz = Node(
        package='rviz2',
        executable='rviz2',
        arguments=['-d', rviz_config_path],
        output='screen'
    )

    return LaunchDescription([
        declare_is_sim,
        gazebo,
        bridge,
        adi,
        manav,
        # rviz
    ])
