# Copyright 2020 ros2_control Development Team
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import PathJoinSubstitution, LaunchConfiguration

from launch_ros.actions import Node
import os
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():

    robot_name = LaunchConfiguration('robot_name')

    declare_robot_name = DeclareLaunchArgument(
        'robot_name', default_value='adi',
        description='Robot namespace: adi | manav')

    lidar_node = Node(
            package='rplidar_ros',
            executable='rplidar_composition',
            output='screen',
            namespace=robot_name,
            parameters=[{
                'serial_port': '/dev/ttyUSB0',
                # 'frame_id': 'laser_frame',
                'angle_compensate': True,
                'scan_mode': 'Standard',
                'frame_id': [robot_name, '/laser_frame'],  # ← adi/laser_frame
            }]
        )
    
    laser_filter = Node(
            package="laser_filters",
            executable="scan_to_scan_filter_chain",
            namespace=robot_name,
            parameters=[
                PathJoinSubstitution([
                    get_package_share_directory("swarm_bringup"),
                    "config", "scan_filter.yaml",
                ])],
    )

    nodes = [
        lidar_node,
        laser_filter,
    ]

    return LaunchDescription(nodes)