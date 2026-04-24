import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():
    # 1. Path to your package and config file
    # Replace 'my_robot_bringup' with your actual package name
    pkg_name = 'my_robot_bringup' 
    pkg_share = get_package_share_directory("swarm_bringup")
    
    ekf_config_path = os.path.join(pkg_share, 'config', 'ekf.yaml')

    robot_name = LaunchConfiguration('robot_name')

    # 2. The EKF Node (robot_localization)
    # This node fuses /wheel_odom and /imu/data to provide /odom
    ekf_node = Node(
        package='robot_localization',
        executable='ekf_node',
        name='ekf_filter_node',
        namespace=robot_name,
        output='screen',
        parameters=[ekf_config_path],
        remappings=[('/odometry/filtered', '/odom')]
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
        ekf_node,
        imu_static_tf
    ])
