from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, TimerAction
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.substitutions import FindPackageShare
from launch.substitutions import PathJoinSubstitution


def generate_launch_description():

    # Paths
    nav2_params = PathJoinSubstitution([
        FindPackageShare('swarm_bringup'),
        'config',
        'nav2_params.yaml'
    ])

    slam_params = PathJoinSubstitution([
        FindPackageShare('swarm_bringup'),
        'config',
        'slam_gazebo_params.yaml'   # 👈 your file name
    ])

    # 1️⃣ Gazebo + robot
    robot_gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('swarm_bringup'),
                'launch',
                'robot_gazebo.launch.py'
            ])
        ])
    )

    # 2️⃣ Nav2 (delayed)
    nav2 = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('nav2_bringup'),
                'launch',
                'navigation_launch.py'
            ])
        ]),
        launch_arguments={
            'use_sim_time': 'true',
            'params_file': nav2_params
        }.items()
    )

    delayed_nav2 = TimerAction(
        period=5.0,   # ⏱️ adjust if needed
        actions=[nav2]
    )

    # 3️⃣ SLAM (delayed further)
    slam = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('slam_toolbox'),
                'launch',
                'online_async_launch.py'
            ])
        ]),
        launch_arguments={
            'use_sim_time': 'true',
            'slam_params_file': slam_params 
        }.items()
    )

    delayed_slam = TimerAction(
        period=5.0,   # ⏱️ after Nav2
        actions=[slam]
    )

    return LaunchDescription([
        robot_gazebo,
        delayed_slam,
        delayed_nav2
        
    ])