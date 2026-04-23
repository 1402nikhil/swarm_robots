# import os
# from ament_index_python.packages import get_package_share_directory
# from launch import LaunchDescription
# from launch.actions import (DeclareLaunchArgument, EmitEvent, LogInfo,
#                             RegisterEventHandler, GroupAction)
# from launch.conditions import IfCondition
# from launch.events import matches_action
# from launch.substitutions import (AndSubstitution, LaunchConfiguration,
#                                   NotSubstitution)
# from launch_ros.actions import LifecycleNode
# from launch_ros.event_handlers import OnStateTransition
# from launch_ros.events.lifecycle import ChangeState
# from lifecycle_msgs.msg import Transition


# def generate_launch_description():

#     autostart = LaunchConfiguration('autostart')
#     use_lifecycle_manager = LaunchConfiguration("use_lifecycle_manager")
#     use_sim_time = LaunchConfiguration('use_sim_time')

#     declare_autostart_cmd = DeclareLaunchArgument(
#         'autostart', default_value='true',
#         description='Automatically startup the slamtoolbox. '
#                     'Ignored when use_lifecycle_manager is true.')

#     declare_use_lifecycle_manager = DeclareLaunchArgument(
#         'use_lifecycle_manager', default_value='false',
#         description='Enable bond connection during node activation')

#     declare_use_sim_time_argument = DeclareLaunchArgument(
#         'use_sim_time',
#         default_value='true',
#         description='Use simulation/Gazebo clock')

#     def create_slam_nodes(robot_name):
#         slam_params_file = os.path.join(
#             get_package_share_directory('swarm_bringup'),
#             'config',
#             'slam_toolbox_robot1.yaml'
#         )

#         slam_node = LifecycleNode(
#             parameters=[
#                 slam_params_file,
#                 {
#                     'use_lifecycle_manager': use_lifecycle_manager,
#                     'use_sim_time': use_sim_time,
#                 }
#             ],
#             package='slam_toolbox',
#             executable='async_slam_toolbox_node',
#             name='slam_toolbox',
#             namespace=robot_name,
#             output='screen',
#         )

#         configure_event = EmitEvent(
#             event=ChangeState(
#                 lifecycle_node_matcher=matches_action(slam_node),
#                 transition_id=Transition.TRANSITION_CONFIGURE
#             ),
#             condition=IfCondition(AndSubstitution(autostart, NotSubstitution(use_lifecycle_manager)))
#         )

#         activate_event = RegisterEventHandler(
#             OnStateTransition(
#                 target_lifecycle_node=slam_node,
#                 start_state="configuring",
#                 goal_state="inactive",
#                 entities=[
#                     LogInfo(msg=f"[LifecycleLaunch] {robot_name} slam_toolbox node is activating."),
#                     EmitEvent(event=ChangeState(
#                         lifecycle_node_matcher=matches_action(slam_node),
#                         transition_id=Transition.TRANSITION_ACTIVATE
#                     ))
#                 ]
#             ),
#             condition=IfCondition(AndSubstitution(autostart, NotSubstitution(use_lifecycle_manager)))
#         )

#         return [slam_node, configure_event, activate_event]

#     robot1_nodes = create_slam_nodes('robot1')
#     robot2_nodes = create_slam_nodes('robot2')

#     ld = LaunchDescription()

#     # Declare arguments
#     ld.add_action(declare_autostart_cmd)
#     ld.add_action(declare_use_lifecycle_manager)
#     ld.add_action(declare_use_sim_time_argument)

#     # Robot 1 SLAM
#     for action in robot1_nodes:
#         ld.add_action(action)

#     # Robot 2 SLAM
#     for action in robot2_nodes:
#         ld.add_action(action)

#     return ld

import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import (DeclareLaunchArgument, EmitEvent, GroupAction,
                            LogInfo, RegisterEventHandler)
from launch.conditions import IfCondition
from launch.events import matches_action
from launch.substitutions import (AndSubstitution, LaunchConfiguration,
                                  NotSubstitution)
from launch_ros.actions import LifecycleNode
from launch_ros.event_handlers import OnStateTransition
from launch_ros.events.lifecycle import ChangeState
from lifecycle_msgs.msg import Transition


def create_slam_instance(robot_name, scan_topic, map_topic,
                          autostart, use_lifecycle_manager,
                          use_sim_time, slam_params_file):
    """Helper to create a slam_toolbox lifecycle node + configure/activate events."""

    node = LifecycleNode(
        parameters=[
            slam_params_file,
            {
                'use_lifecycle_manager': use_lifecycle_manager,
                'use_sim_time': use_sim_time,
                'odom_frame': f'{robot_name}/odom',
                'map_frame': f'{robot_name}/map',
                'base_frame': f'{robot_name}/base_footprint',
                'scan_topic': scan_topic,
                'map_name': map_topic,
            }
        ],
        package='slam_toolbox',
        executable='async_slam_toolbox_node',
        name='slam_toolbox',
        namespace=robot_name,
        output='screen',
        remappings=[
            ('/scan', scan_topic),
            ('/map', map_topic),
            ('/map_metadata', f'/{robot_name}/map_metadata'),
            ('/slam_toolbox/scan_visualization', f'/{robot_name}/slam_toolbox/scan_visualization'),
        ]
    )

    configure_event = EmitEvent(
        event=ChangeState(
            lifecycle_node_matcher=matches_action(node),
            transition_id=Transition.TRANSITION_CONFIGURE
        ),
        condition=IfCondition(
            AndSubstitution(autostart, NotSubstitution(use_lifecycle_manager))
        )
    )

    activate_event = RegisterEventHandler(
        OnStateTransition(
            target_lifecycle_node=node,
            start_state="configuring",
            goal_state="inactive",
            entities=[
                LogInfo(msg=f"[LifecycleLaunch] {robot_name} slam_toolbox node is activating."),
                EmitEvent(event=ChangeState(
                    lifecycle_node_matcher=matches_action(node),
                    transition_id=Transition.TRANSITION_ACTIVATE
                ))
            ]
        ),
        condition=IfCondition(
            AndSubstitution(autostart, NotSubstitution(use_lifecycle_manager))
        )
    )

    return node, configure_event, activate_event


def generate_launch_description():
    # ── Shared launch arguments ──────────────────────────────────────────────
    autostart              = LaunchConfiguration('autostart')
    use_lifecycle_manager  = LaunchConfiguration('use_lifecycle_manager')
    use_sim_time           = LaunchConfiguration('use_sim_time')
    slam_params_file       = LaunchConfiguration('slam_params_file')

    # robot-specific topics
    robot1_scan_topic = LaunchConfiguration('robot1_scan_topic')
    robot2_scan_topic = LaunchConfiguration('robot2_scan_topic')
    robot1_map_topic  = LaunchConfiguration('robot1_map_topic')
    robot2_map_topic  = LaunchConfiguration('robot2_map_topic')

    # ── Declare arguments ────────────────────────────────────────────────────
    declare_autostart_cmd = DeclareLaunchArgument(
        'autostart', default_value='true',
        description='Automatically startup the slamtoolbox. '
                    'Ignored when use_lifecycle_manager is true.')

    declare_use_lifecycle_manager = DeclareLaunchArgument(
        'use_lifecycle_manager', default_value='false',
        description='Enable bond connection during node activation')

    declare_use_sim_time = DeclareLaunchArgument(
        'use_sim_time', default_value='true',
        description='Use simulation/Gazebo clock')

    declare_slam_params_file = DeclareLaunchArgument(
        'slam_params_file',
        default_value=os.path.join(
            get_package_share_directory("slam_toolbox"),
            'config', 'mapper_params_online_async.yaml'),
        description='Full path to the ROS2 parameters file for slam_toolbox')

    declare_robot1_scan = DeclareLaunchArgument(
        'robot1_scan_topic', default_value='/robot1/scan',
        description='Scan topic for robot1')

    declare_robot2_scan = DeclareLaunchArgument(
        'robot2_scan_topic', default_value='/robot2/scan',
        description='Scan topic for robot2')

    declare_robot1_map = DeclareLaunchArgument(
        'robot1_map_topic', default_value='/robot1/map',
        description='Map topic for robot1')

    declare_robot2_map = DeclareLaunchArgument(
        'robot2_map_topic', default_value='/robot2/map',
        description='Map topic for robot2')

    # ── Create SLAM instances ────────────────────────────────────────────────
    robot1_node, robot1_configure, robot1_activate = create_slam_instance(
        robot_name='robot1',
        scan_topic=robot1_scan_topic,
        map_topic=robot1_map_topic,
        autostart=autostart,
        use_lifecycle_manager=use_lifecycle_manager,
        use_sim_time=use_sim_time,
        slam_params_file=slam_params_file,
    )

    robot2_node, robot2_configure, robot2_activate = create_slam_instance(
        robot_name='robot2',
        scan_topic=robot2_scan_topic,
        map_topic=robot2_map_topic,
        autostart=autostart,
        use_lifecycle_manager=use_lifecycle_manager,
        use_sim_time=use_sim_time,
        slam_params_file=slam_params_file,
    )

    # ── Assemble LaunchDescription ───────────────────────────────────────────
    ld = LaunchDescription()

    # shared args
    ld.add_action(declare_autostart_cmd)
    ld.add_action(declare_use_lifecycle_manager)
    ld.add_action(declare_use_sim_time)
    ld.add_action(declare_slam_params_file)

    # robot-specific args
    ld.add_action(declare_robot1_scan)
    ld.add_action(declare_robot2_scan)
    ld.add_action(declare_robot1_map)
    ld.add_action(declare_robot2_map)

    # robot1 SLAM
    ld.add_action(robot1_node)
    ld.add_action(robot1_configure)
    ld.add_action(robot1_activate)

    # robot2 SLAM
    ld.add_action(robot2_node)
    ld.add_action(robot2_configure)
    ld.add_action(robot2_activate)

    return ld