"""
paint_drone_bringup/launch/sim.launch.py
=========================================
Full simulation launch for ROS 2 Jazzy.
Starts all four core ROS 2 nodes with shared params.

Prerequisites (must be running in separate terminals):
    Terminal 1:  bash scripts/run_sitl.sh       (PX4 SITL + Gazebo Harmonic)
    Terminal 2:  bash scripts/run_xrce_agent.sh  (micro-XRCE-DDS bridge)
"""

import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, LogInfo
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    # Resolve path to shared params file
    bringup_dir = get_package_share_directory("paint_drone_bringup")
    params_file = os.path.join(bringup_dir, "config", "params.yaml")

    # ---------- Launch arguments ----------
    log_level_arg = DeclareLaunchArgument(
        "log_level",
        default_value="info",
        description="ROS 2 log level: debug | info | warn | error",
    )
    log_level = LaunchConfiguration("log_level")

    # ---------- Nodes ----------

    wall_detector_node = Node(
        package="paint_drone_vision",
        executable="wall_detector",
        name="wall_detector",
        output="screen",
        parameters=[params_file],
        arguments=["--ros-args", "--log-level", log_level],
    )

    offboard_control_node = Node(
        package="paint_drone_core",
        executable="offboard_control",
        name="offboard_control",
        output="screen",
        parameters=[params_file],
        arguments=["--ros-args", "--log-level", log_level],
    )

    mission_manager_node = Node(
        package="paint_drone_core",
        executable="mission_manager",
        name="mission_manager",
        output="screen",
        parameters=[params_file],
        arguments=["--ros-args", "--log-level", log_level],
    )

    spray_controller_node = Node(
        package="paint_drone_core",
        executable="spray_controller",
        name="spray_controller",
        output="screen",
        parameters=[params_file],
        arguments=["--ros-args", "--log-level", log_level],
    )

    return LaunchDescription([
        log_level_arg,

        LogInfo(msg="=== Paint Drone Simulation Starting ==="),
        LogInfo(msg=f"Params: {params_file}"),

        wall_detector_node,
        offboard_control_node,
        mission_manager_node,
        spray_controller_node,

        LogInfo(msg="All nodes launched. Call /start_mission to begin."),
    ])
