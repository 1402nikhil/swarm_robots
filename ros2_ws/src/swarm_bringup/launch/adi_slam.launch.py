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
    autostart             = LaunchConfiguration('autostart')
    use_lifecycle_manager = LaunchConfiguration('use_lifecycle_manager')
    use_sim_time          = LaunchConfiguration('use_sim_time')

    # ── Separate params file per robot ───────────────────────────────────────
    adi_slam_params_file   = LaunchConfiguration('adi_slam_params_file')

    # robot-specific topics
    adi_scan_topic   = LaunchConfiguration('adi_scan_topic')
    adi_map_topic    = LaunchConfiguration('adi_map_topic')

    # ── Declare arguments ────────────────────────────────────────────────────
    declare_autostart_cmd = DeclareLaunchArgument(
        'autostart', default_value='true')

    declare_use_lifecycle_manager = DeclareLaunchArgument(
        'use_lifecycle_manager', default_value='false')

    declare_use_sim_time = DeclareLaunchArgument(
        'use_sim_time', default_value='true')   # false for real robots

    declare_adi_slam_params = DeclareLaunchArgument(
        'adi_slam_params_file',
        default_value=os.path.join(
            get_package_share_directory('swarm_bringup'),
            'config', 'slam_toolbox_adi.yaml'),   # ← your edited file
        description='Slam params for adi')

    declare_adi_scan = DeclareLaunchArgument(
        'adi_scan_topic', default_value='/adi/scan')

    declare_adi_map = DeclareLaunchArgument(
        'adi_map_topic', default_value='/adi/map')

    # ── Create SLAM instances ─────────────────────────────────────────────────
    adi_node, adi_configure, adi_activate = create_slam_instance(
        robot_name='adi',
        scan_topic=adi_scan_topic,
        map_topic=adi_map_topic,
        autostart=autostart,
        use_lifecycle_manager=use_lifecycle_manager,
        use_sim_time=use_sim_time,
        slam_params_file=adi_slam_params_file,    # ← separate file
    )

    # ── Assemble LaunchDescription ────────────────────────────────────────────
    ld = LaunchDescription()

    ld.add_action(declare_autostart_cmd)
    ld.add_action(declare_use_lifecycle_manager)
    ld.add_action(declare_use_sim_time)
    ld.add_action(declare_adi_slam_params)
    ld.add_action(declare_adi_scan)
    ld.add_action(declare_adi_map)

    ld.add_action(adi_node)
    ld.add_action(adi_configure)
    ld.add_action(adi_activate)

    return ld