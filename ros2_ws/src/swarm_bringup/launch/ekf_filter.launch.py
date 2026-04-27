import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch.actions import DeclareLaunchArgument
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare 

def generate_launch_description():

    robot_name = LaunchConfiguration('robot_name')
    param_file = LaunchConfiguration('param_file')

    declare_robot_name = DeclareLaunchArgument(
        'robot_name', default_value='manav',
        description='Robot namespace: adi | manav')

    declare_param_file = DeclareLaunchArgument(
        'param_file', default_value='ekf.yaml',
        description='EKF yaml filename')

    # ✅ Only use PathJoinSubstitution — remove the os.path.join line
    ekf_config_path = PathJoinSubstitution([
        FindPackageShare('swarm_bringup'),
        'config',
        param_file
    ])

    # 2. The EKF Node (robot_localization)
    # This node fuses /wheel_odom and /imu/data to provide /odom
    ekf_node = Node(
        package='robot_localization',
        executable='ekf_node',
        name='ekf_filter_node',
        namespace=robot_name,
        output='screen',
        parameters=[ekf_config_path],
        remappings=[('odometry/filtered', 'odom')],
        # arguments=['--ros-args', '--log-level', "DEBUG"]
    )

    # 3. Static Transform for the IMU
    # This is CRITICAL. If your IMU is 5cm above the base, 
    # change the '0.05' below. Format: [x y z roll pitch yaw]
    imu_static_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='stat_tf_base_to_imu',
        namespace=robot_name,
        arguments=['0', '0', '0.05', '0', '0', '0', [robot_name, '/base_link'], [robot_name, '/imu_link']]
    )

    return LaunchDescription([
        declare_robot_name,
        declare_param_file,
        ekf_node,
        imu_static_tf
    ])
