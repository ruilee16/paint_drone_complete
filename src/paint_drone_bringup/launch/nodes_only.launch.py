"""
paint_drone_bringup/launch/nodes_only.launch.py
================================================
Launches only the ROS 2 nodes — useful when PX4 SITL + Gazebo are already
running in a separate terminal (the normal workflow).

Identical to sim.launch.py but without any Gazebo/PX4 spawn actions.
Kept as a separate file for clarity.

Usage:
    ros2 launch paint_drone_bringup nodes_only.launch.py [log_level:=debug]
"""

import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    bringup_dir = get_package_share_directory("paint_drone_bringup")
    params_file = os.path.join(bringup_dir, "config", "params.yaml")

    log_level_arg = DeclareLaunchArgument(
        "log_level",
        default_value="info",
        description="ROS 2 log level: debug | info | warn | error",
    )
    log_level = LaunchConfiguration("log_level")

    return LaunchDescription([
        log_level_arg,

        Node(
            package="paint_drone_vision",
            executable="wall_detector",
            name="wall_detector",
            output="screen",
            parameters=[params_file],
            arguments=["--ros-args", "--log-level", log_level],
        ),
        Node(
            package="paint_drone_core",
            executable="offboard_control",
            name="offboard_control",
            output="screen",
            parameters=[params_file],
            arguments=["--ros-args", "--log-level", log_level],
        ),
        Node(
            package="paint_drone_core",
            executable="mission_manager",
            name="mission_manager",
            output="screen",
            parameters=[params_file],
            arguments=["--ros-args", "--log-level", log_level],
        ),
        Node(
            package="paint_drone_core",
            executable="spray_controller",
            name="spray_controller",
            output="screen",
            parameters=[params_file],
            arguments=["--ros-args", "--log-level", log_level],
        ),
    ])
