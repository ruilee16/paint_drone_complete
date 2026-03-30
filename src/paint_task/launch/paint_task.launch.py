"""
paint_task/launch/paint_task.launch.py
========================================
Launches all nodes required for the full wall-identification
and painting task on top of the existing simulation stack.

Assumes already running in other terminals:
  - PX4 SITL + Gazebo  (run_sitl.sh)
  - micro-XRCE-DDS     (run_xrce_agent.sh)
  - Core drone nodes   (paint_drone_bringup sim.launch.py)

Usage:
  ros2 launch paint_task paint_task.launch.py

Then:
  ros2 run paint_task task_ui          (interactive color selector)
  ros2 service call /start_paint_task std_srvs/srv/Trigger
"""

import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, LogInfo
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    pkg = get_package_share_directory("paint_task")
    params = os.path.join(pkg, "config", "paint_task_params.yaml")

    log_arg = DeclareLaunchArgument(
        "log_level", default_value="info",
        description="ROS 2 log level"
    )
    log_level = LaunchConfiguration("log_level")

    # ── Wall Identifier ───────────────────────────────────────────────
    wall_identifier = Node(
        package="paint_task",
        executable="wall_identifier",
        name="wall_identifier",
        output="screen",
        parameters=[params] if os.path.exists(params) else [],
        arguments=["--ros-args", "--log-level", log_level],
    )

    # ── Paint Task Executor ───────────────────────────────────────────
    task_executor = Node(
        package="paint_task",
        executable="paint_task_executor",
        name="paint_task_executor",
        output="screen",
        parameters=[params] if os.path.exists(params) else [],
        arguments=["--ros-args", "--log-level", log_level],
    )

    # ── Visual Spray Painter ──────────────────────────────────────────
    visual_painter = Node(
        package="paint_task",
        executable="visual_spray_painter",
        name="visual_spray_painter",
        output="screen",
        arguments=["--ros-args", "--log-level", log_level],
    )

    return LaunchDescription([
        log_arg,
        LogInfo(msg="=== Paint Task: Wall Identification + Painting ==="),
        wall_identifier,
        task_executor,
        visual_painter,
        LogInfo(msg=(
            "All nodes started.\n"
            "  Start task: ros2 service call /start_paint_task std_srvs/srv/Trigger\n"
            "  UI:         ros2 run paint_task task_ui"
        )),
    ])
