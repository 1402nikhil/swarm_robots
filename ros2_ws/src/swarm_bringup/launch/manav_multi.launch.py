import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import (DeclareLaunchArgument, GroupAction,
                             IncludeLaunchDescription, RegisterEventHandler)
from launch.conditions import IfCondition
from launch.event_handlers import OnProcessStart
from launch.launch_description_sources import AnyLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, Command, OrSubstitution, EqualsSubstitution, PathJoinSubstitution, FindExecutable
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def create_robot_launch(robot_name: str, use_sim: LaunchConfiguration):

    bringup_dir  = get_package_share_directory('swarm_bringup')
    urdf_path    = os.path.join(get_package_share_directory('swarm_description'),
                                'urdf', 'swarm_robot.xacro')
    # controller_config = os.path.join(bringup_dir, 'config', 'robot_controller.yaml')
    controller_config = os.path.join(
        get_package_share_directory('swarm_bringup'),
        'config', f'{robot_name}_controller.yaml'  # → adi_controller.yaml / manav_controller.yaml
    )

    # ── Robot State Publisher ─────────────────────────────────────────────────
    rsp = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        namespace=robot_name,                       # explicit namespace
        output='screen',
        parameters=[{
            'robot_description': Command([
                'xacro ', urdf_path,
                ' is_sim:=',    use_sim,
                ' robot_name:=', robot_name,
            ]),
            # 'frame_prefix': f'{robot_name}/',       # TF: adi/base_link, adi/laser …
        }]
    )
    
    # ── ros2_control node ─────────────────────────────────────────────────────
    ros2_control_node = Node(
        package='controller_manager',
        executable='ros2_control_node',
        # name='controller_manager',
        namespace=robot_name,                       # explicit namespace
        output='both',
        # parameters=[controller_config],
        parameters=[urdf_path, controller_config],
    )

    # ── Controller spawners ───────────────────────────────────────────────────
    # Sequenced: ros2_control_node starts → jsb → diff_drive
    joint_state_broadcaster = Node(
        package='controller_manager',
        executable='spawner',
        name='jsb_spawner',
        namespace=robot_name,                       # explicit namespace
        output='screen',
        arguments=[
            'joint_state_broadcaster',
            '--controller-manager', f'/{robot_name}/controller_manager'
        ]
    )

    diff_drive_controller = Node(
        package='controller_manager',
        executable='spawner',
        name='diff_drive_spawner',
        namespace=robot_name,                       # explicit namespace
        output='screen',
        arguments=[
            'diff_drive_controller',
            '--controller-manager', f'/{robot_name}/controller_manager'
        ]
    )

    # ── Sequencing: RSP → CM → JSB → diff_drive ──────────────────────────────
    delay_cm_after_rsp = RegisterEventHandler(        # ← KEY FIX
        event_handler=OnProcessStart(
            target_action=rsp,
            on_start=[ros2_control_node],
        )
    )

    delay_jsb_after_cm = RegisterEventHandler(
        event_handler=OnProcessStart(
            target_action=ros2_control_node,
            on_start=[joint_state_broadcaster],
        )
    )

    delay_dd_after_jsb = RegisterEventHandler(
        event_handler=OnProcessStart(
            target_action=joint_state_broadcaster,
            on_start=[diff_drive_controller],
        )
    )

    # ── Included launch files ─────────────────────────────────────────────────
    # NOTE: these launch files must internally use robot_name arg or
    #       accept a namespace arg to avoid topic conflicts between robots
    lidar = IncludeLaunchDescription(
        AnyLaunchDescriptionSource(
            os.path.join(bringup_dir, 'launch', 'lidar.launch.py')),
        launch_arguments={'robot_name': robot_name}.items()
    )

    micro_ros = IncludeLaunchDescription(
        AnyLaunchDescriptionSource(
            os.path.join(bringup_dir, 'launch', 'micro_ros.launch.py')),
        launch_arguments={'robot_name': robot_name}.items()
    )

    esp32_micro_ros = IncludeLaunchDescription(
        AnyLaunchDescriptionSource(
            os.path.join(bringup_dir, 'launch', 'esp32_micro_ros.launch.py')),
        launch_arguments={'robot_name': robot_name}.items()
    )

    ekf = IncludeLaunchDescription(
        AnyLaunchDescriptionSource(
            os.path.join(bringup_dir, 'launch', 'ekf_filter.launch.py')),
        launch_arguments={'robot_name': robot_name}.items()
    )

    # ── Custom nodes ──────────────────────────────────────────────────────────
    
    imu_stamped = Node(
        package='swarm_description',
        executable='imu_stamped',
        name='imu_stamped',
        namespace=robot_name,
        output='screen',
        parameters=[{
            'frame_id': f'{robot_name}/imu_link',  # → adi/imu_link
            # input_topic and output_topic use defaults (relative), no need to override
        }]
    )

    twist_to_stamped = Node(
    package='swarm_description',
    executable='twist_to_stamped',
    name='twist_to_stamped',
    namespace=robot_name,
    output='screen',
    parameters=[{
        'frame_id': f'{robot_name}/base_footprint',  # → adi/base_footprint
        # input/output topics use defaults, no need to override
    }]
)

    return GroupAction(actions=[
        rsp,                    # 1. starts immediately
        delay_cm_after_rsp,     # 2. CM waits for RSP → guarantees description is ready
        delay_jsb_after_cm,     # 3. JSB waits for CM
        delay_dd_after_jsb,
        lidar,
        # micro_ros,
        # esp32_micro_ros,
        ekf,
        imu_stamped,
        twist_to_stamped,
    ])


def generate_launch_description():

    use_sim    = LaunchConfiguration('use_sim')
    robot_arg  = LaunchConfiguration('robot')

    declare_use_sim = DeclareLaunchArgument(
        'use_sim', default_value='false',
        description='Use simulation if true, real hardware if false')

    declare_robot = DeclareLaunchArgument(
        'robot', default_value='manav',
        description='Which robot to launch: adi | manav | both')

    adi_group = GroupAction(
        actions=[create_robot_launch('adi', use_sim)],
        condition=IfCondition(OrSubstitution(
            EqualsSubstitution(robot_arg, 'adi'),
            EqualsSubstitution(robot_arg, 'both')
        ))
    )

    manav_group = GroupAction(
        actions=[create_robot_launch('manav', use_sim)],
        condition=IfCondition(OrSubstitution(
            EqualsSubstitution(robot_arg, 'manav'),
            EqualsSubstitution(robot_arg, 'both')
        ))
    )

    return LaunchDescription([
        declare_use_sim,
        declare_robot,
        adi_group,
        manav_group,
    ])