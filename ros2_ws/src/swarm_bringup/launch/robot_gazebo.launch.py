from launch import LaunchDescription
from launch.actions import RegisterEventHandler
from launch.event_handlers import OnProcessStart
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.substitutions import Command, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource


def generate_launch_description():

    # Launch argument
    is_sim = LaunchConfiguration('is_sim')

    declare_is_sim = DeclareLaunchArgument(
        'is_sim',
        default_value='true'
    )

    # Paths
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
        'arena_world.sdf'
    ])

    # Robot state publisher
    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        parameters=[{
            'robot_description': Command([
                'xacro ',
                urdf_path,
                ' ',
                'is_sim:=',
                is_sim
            ])
        }]
    )

    # Gazebo include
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

    # Spawn robot
    spawn_robot = Node(
        package='ros_gz_sim',
        executable='create',
        arguments=[
            '-topic', 'robot_description',
            '-x', '-1.4',
            '-y', '-5.5',
            '-z', '0.2',
            '-Y', '1.57'
        ]
    )

    # Bridge
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        parameters=[{
            'config_file': gazebo_config_path
        }]
    )

    # Controllers
    joint_state_broadcaster = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster']
    )

    diff_drive_controller = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['diff_drive_controller']
    )

    # Joystick include
    joystick = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('swarm_bringup'),
                'launch',
                'joystick.launch.py'
            ])
        ])
    )

    # RViz
    rviz = Node(
        package='rviz2',
        executable='rviz2',
        output='screen',
        arguments=['-d', rviz_config_path]
    )

    # Delay joint_state_broadcaster start after gazebo
    delay_joints_state_broadcaster = RegisterEventHandler(
        event_handler=OnProcessStart(
            target_action=spawn_robot,
            on_start=[joint_state_broadcaster],
        )
    )

    # Delay diff_drive_controller start after joint_state_broadcaster
    delay_diff_drive_controller = RegisterEventHandler(
        event_handler=OnProcessStart(
            target_action=joint_state_broadcaster,
            on_start=[diff_drive_controller],
        )
    )

    return LaunchDescription([
        declare_is_sim,
        robot_state_publisher_node,
        gazebo,
        spawn_robot,
        bridge,
        delay_joints_state_broadcaster,
        delay_diff_drive_controller,
        joystick,
        rviz
    ])