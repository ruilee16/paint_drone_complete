"""
paint_drone_gazebo/launch/gazebo_full.launch.py
=================================================
Master launch file for ROS 2 Jazzy + Gazebo Harmonic (gz-sim 8).

Key differences from Humble / Gazebo Classic:
  - Uses GzServer / IncludeLaunchDescription from ros_gz_sim (not gazebo_ros)
  - spawn_entity uses ros_gz_sim's create node (not gazebo_ros spawn_entity.py)
  - Bridge uses ros_gz_bridge with updated Harmonic message types
  - 'gz sim' replaces the old 'gazebo' command

Usage:
  ros2 launch paint_drone_gazebo gazebo_full.launch.py model:=A
  ros2 launch paint_drone_gazebo gazebo_full.launch.py model:=B

Prerequisites (separate terminals):
  bash scripts/run_sitl.sh          (PX4 SITL — starts Gazebo Harmonic too)
  bash scripts/run_xrce_agent.sh    (micro-XRCE-DDS bridge)
"""

import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import (
    DeclareLaunchArgument,
    IncludeLaunchDescription,
    LogInfo,
    TimerAction,
)
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PythonExpression
from launch_ros.actions import Node


def generate_launch_description():

    pkg_dir = get_package_share_directory("paint_drone_gazebo")
    world_file    = os.path.join(pkg_dir, "worlds",  "paint_wall.world")
    bridge_config = os.path.join(pkg_dir, "config",  "ros_gz_bridge.yaml")
    ptu_params    = os.path.join(pkg_dir, "config",  "ptu_params.yaml")

    # Load URDFs
    from paint_drone_models_path import get_urdf  # helper — see below
    # Direct path approach (avoids helper import):
    bringup_dir = get_package_share_directory("paint_drone_bringup")
    # For Jazzy we re-use the URDF files from the workspace source
    # (robot_state_publisher reads them at runtime)

    # ── Launch arguments ──────────────────────────────────────────────
    model_arg = DeclareLaunchArgument(
        "model", default_value="A",
        description="Drone model: A (commercial hexarotor) or B (academic PTU quad)",
        choices=["A", "B"],
    )
    log_arg = DeclareLaunchArgument(
        "log_level", default_value="info",
        description="ROS 2 log level: debug | info | warn | error",
    )
    rviz_arg = DeclareLaunchArgument(
        "use_rviz", default_value="true",
        description="Launch RViz2",
    )

    model     = LaunchConfiguration("model")
    log_level = LaunchConfiguration("log_level")
    use_rviz  = LaunchConfiguration("use_rviz")

    is_A = PythonExpression(["'", model, "' == 'A'"])
    is_B = PythonExpression(["'", model, "' == 'B'"])

    # ── 1. Gazebo Harmonic via ros_gz_sim ─────────────────────────────
    # ros_gz_sim provides a launch include for gz-sim.
    # If PX4 SITL already started Gazebo (via run_sitl.sh), skip this.
    # In standalone mode (no PX4), use this to start Gazebo independently.
    gz_sim_pkg = get_package_share_directory("ros_gz_sim")
    gz_launch  = os.path.join(gz_sim_pkg, "launch", "gz_sim.launch.py")

    # Only launch Gazebo here if NOT using PX4 SITL
    # (PX4 SITL starts its own gz-sim instance)
    # Set environment variable GZ_STANDALONE=1 to use this launch without PX4
    gz_standalone = os.environ.get("GZ_STANDALONE", "0") == "1"

    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(gz_launch),
        launch_arguments={
            "gz_args": f"-r {world_file}",
            "on_exit_shutdown": "True",
        }.items(),
    ) if gz_standalone and os.path.exists(gz_launch) else \
    LogInfo(msg="[INFO] Skipping standalone Gazebo launch — PX4 SITL manages gz-sim.")

    # ── 2. Spawn model (ros_gz_sim create node) ───────────────────────
    # Jazzy uses ros_gz_sim create node, not gazebo_ros spawn_entity.py
    spawn_A = Node(
        package="ros_gz_sim",
        executable="create",
        name="spawn_model_A",
        output="screen",
        arguments=[
            "-world",  "paint_wall_world",
            "-file",   os.path.join(
                get_package_share_directory("paint_drone_gazebo"),
                "models", "model_A_commercial", "model.sdf"
            ),
            "-name",  "commercial_spray_drone",
            "-x", "0.0", "-y", "0.0", "-z", "0.20",
        ],
        condition=IfCondition(is_A),
    )

    spawn_B = Node(
        package="ros_gz_sim",
        executable="create",
        name="spawn_model_B",
        output="screen",
        arguments=[
            "-world", "paint_wall_world",
            "-file",  os.path.join(
                get_package_share_directory("paint_drone_gazebo"),
                "models", "model_B_academic", "model.sdf"
            ),
            "-name",  "academic_ptu_spray_drone",
            "-x", "0.0", "-y", "0.0", "-z", "0.20",
        ],
        condition=IfCondition(is_B),
    )

    # ── 3. Robot State Publisher (TF from URDF) ───────────────────────
    # Read URDF files directly from source
    src_dir = os.path.join(
        os.path.dirname(pkg_dir),  # src/
    )
    urdf_A_path = os.path.join(
        os.path.dirname(pkg_dir),
        "paint_drone_models", "model_A_commercial", "urdf",
        "commercial_spray_drone.urdf"
    )
    urdf_B_path = os.path.join(
        os.path.dirname(pkg_dir),
        "paint_drone_models", "model_B_academic", "urdf",
        "academic_ptu_spray_drone.urdf"
    )

    # Fallback: use empty description if URDF files not found
    robot_desc_A = ""
    robot_desc_B = ""
    if os.path.exists(urdf_A_path):
        with open(urdf_A_path) as f:
            robot_desc_A = f.read()
    if os.path.exists(urdf_B_path):
        with open(urdf_B_path) as f:
            robot_desc_B = f.read()

    rsp_A = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        output="screen",
        parameters=[
            {"robot_description": robot_desc_A},
            {"use_sim_time": True},
        ],
        condition=IfCondition(is_A),
    )

    rsp_B = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        name="robot_state_publisher",
        output="screen",
        parameters=[
            {"robot_description": robot_desc_B},
            {"use_sim_time": True},
        ],
        condition=IfCondition(is_B),
    )

    jsp = Node(
        package="joint_state_publisher",
        executable="joint_state_publisher",
        name="joint_state_publisher",
        parameters=[{"use_sim_time": True}],
        output="screen",
    )

    # ── 4. ros_gz_bridge (Gazebo Harmonic ↔ ROS 2 Jazzy) ─────────────
    # Jazzy bridge uses '@' syntax:
    #   /topic@ros_type[gz_type   (GZ → ROS)
    #   /topic@ros_type]gz_type   (ROS → GZ)
    #   /topic@ros_type@gz_type   (bidirectional)
    # The config YAML handles this mapping.
    bridge = Node(
        package="ros_gz_bridge",
        executable="parameter_bridge",
        name="ros_gz_bridge",
        output="screen",
        parameters=[{"config_file": bridge_config}],
        arguments=["--ros-args", "--log-level", log_level],
    )

    # Clock bridge (sim time)
    clock_bridge = Node(
        package="ros_gz_bridge",
        executable="parameter_bridge",
        name="clock_bridge",
        output="screen",
        arguments=[
            "/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock",
            "--ros-args", "--log-level", log_level,
        ],
    )

    # ── 5. PTU Controller (Model B only) ─────────────────────────────
    ptu_controller = Node(
        package="model_B_academic",
        executable="ptu_controller",
        name="ptu_controller",
        output="screen",
        parameters=[
            ptu_params,
            {"use_sim_time": True},
        ],
        condition=IfCondition(is_B),
    )

    # ── 6. Static TF ──────────────────────────────────────────────────
    static_tf = Node(
        package="tf2_ros",
        executable="static_transform_publisher",
        name="static_tf_map_odom",
        arguments=["0", "0", "0", "0", "0", "0", "map", "odom"],
        parameters=[{"use_sim_time": True}],
    )

    # ── 7. RViz ───────────────────────────────────────────────────────
    rviz = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="screen",
        parameters=[{"use_sim_time": True}],
        condition=IfCondition(use_rviz),
    )

    return LaunchDescription([
        model_arg, log_arg, rviz_arg,
        LogInfo(msg=["Paint Drone Gazebo — model: ", model, "  (ROS 2 Jazzy)"]),

        gazebo,

        # Give Gazebo 3s to fully initialize before spawning
        TimerAction(period=3.0, actions=[spawn_A, spawn_B]),

        rsp_A, rsp_B, jsp,
        static_tf,
        clock_bridge,
        bridge,
        ptu_controller,
        rviz,
    ])
