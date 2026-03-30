#!/usr/bin/env python3
"""
paint_drone_core/offboard_control.py
=====================================
Offboard Control Node — bridges ROS 2 pose setpoints to PX4 SITL.

Responsibilities:
  - Stream OffboardControlMode keepalive at 10 Hz (PX4 requirement)
  - Receive desired poses on /offboard_setpoint
  - Publish TrajectorySetpoint to PX4
  - Handle ARM / DISARM / set-offboard-mode commands
  - Publish current odometry on /drone_odometry for other nodes

PX4 Offboard mode rules (important):
  - Must receive setpoints for >0.5 s BEFORE switching to offboard mode
  - Must continue receiving setpoints or PX4 will exit offboard mode
  - We stream the last setpoint if no new one arrives (hold position)

Topics published (to PX4 via uXRCE-DDS):
  /fmu/in/offboard_control_mode   — OffboardControlMode
  /fmu/in/trajectory_setpoint     — TrajectorySetpoint
  /fmu/in/vehicle_command         — VehicleCommand

Topics subscribed (from PX4):
  /fmu/out/vehicle_odometry       — VehicleOdometry  (PX4 v1.14 name)
  /fmu/out/vehicle_odometry_v1    — VehicleOdometry  (PX4 v1.15 name, used here)
  /fmu/out/vehicle_status_v1      — VehicleStatus    (PX4 v1.15 renamed from vehicle_status)

Topics subscribed (from mission_manager):
  /offboard_setpoint              — geometry_msgs/PoseStamped

Topics published (to mission_manager):
  /drone_odometry                 — geometry_msgs/PoseStamped  (re-publish)
  /drone_status                   — std_msgs/String (JSON: armed, mode, etc.)
"""

import json
import math

import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy, DurabilityPolicy, HistoryPolicy

from geometry_msgs.msg import PoseStamped
from std_msgs.msg import String

# PX4 message types — provided by the px4_msgs package
from px4_msgs.msg import (
    OffboardControlMode,
    TrajectorySetpoint,
    VehicleCommand,
    VehicleOdometry,
    VehicleStatus,
)


# QoS profile required by PX4 uXRCE-DDS topics
PX4_QOS = QoSProfile(
    reliability=ReliabilityPolicy.BEST_EFFORT,
    durability=DurabilityPolicy.TRANSIENT_LOCAL,
    history=HistoryPolicy.KEEP_LAST,
    depth=1,
)


class OffboardControlNode(Node):
    """Translates high-level pose setpoints into PX4 offboard commands."""

    def __init__(self):
        super().__init__("offboard_control")

        # ---------- Parameters ----------
        self.declare_parameter("takeoff_altitude", -1.5)   # NED: negative = up
        self.declare_parameter("setpoint_rate_hz", 10.0)
        self.declare_parameter("arm_on_start", False)

        self._takeoff_alt = self.get_parameter("takeoff_altitude").value
        self._rate_hz = self.get_parameter("setpoint_rate_hz").value

        # ---------- Internal state ----------
        self._armed = False
        self._nav_mode = 0           # VehicleStatus nav_state
        self._offboard_active = False
        self._setpoint_count = 0     # counts streamed setpoints before arming

        # Current desired position (NED, metres).  Hold home until updated.
        self._target_x: float = 0.0
        self._target_y: float = 0.0
        self._target_z: float = self._takeoff_alt  # start by holding altitude

        # Current odometry
        self._odom_x: float = 0.0
        self._odom_y: float = 0.0
        self._odom_z: float = 0.0

        # ---------- Publishers → PX4 ----------
        self._pub_offboard_mode = self.create_publisher(
            OffboardControlMode,
            "/fmu/in/offboard_control_mode",
            PX4_QOS,
        )
        self._pub_trajectory = self.create_publisher(
            TrajectorySetpoint,
            "/fmu/in/trajectory_setpoint",
            PX4_QOS,
        )
        self._pub_vehicle_cmd = self.create_publisher(
            VehicleCommand,
            "/fmu/in/vehicle_command",
            PX4_QOS,
        )

        # ---------- Subscribers ← PX4 ----------
        # PX4 v1.15 renamed these topics (added _v1 suffix).
        # Revert to vehicle_odometry / vehicle_status for PX4 v1.14.
        self._sub_odom = self.create_subscription(
            VehicleOdometry,
            "/fmu/out/vehicle_odometry",
            self._odom_callback,
            PX4_QOS,
        )
        self._sub_status = self.create_subscription(
            VehicleStatus,
            "/fmu/out/vehicle_status_v1",
            self._status_callback,
            PX4_QOS,
        )

        # ---------- Subscriber ← mission_manager ----------
        self._sub_setpoint = self.create_subscription(
            PoseStamped,
            "/offboard_setpoint",
            self._setpoint_callback,
            10,
        )

        # ---------- Subscriber ← mission_manager (flight commands) ----------
        # Accepts string commands: 'arm', 'disarm', 'offboard', 'land'
        self.create_subscription(String, "/flight_command", self._flight_command_callback, 10)

        # ---------- Publishers → mission_manager ----------
        self._pub_odom_out = self.create_publisher(PoseStamped, "/drone_odometry", 10)
        self._pub_status_out = self.create_publisher(String, "/drone_status", 10)

        # ---------- Main control timer ----------
        period = 1.0 / self._rate_hz
        self._timer = self.create_timer(period, self._control_loop)

        self.get_logger().info("OffboardControlNode ready.")

    # ------------------------------------------------------------------
    # Callbacks
    # ------------------------------------------------------------------

    def _flight_command_callback(self, msg: String):
        """
        Receive high-level flight commands from mission_manager.
        Commands: 'arm', 'disarm', 'offboard', 'land'
        """
        cmd = msg.data.strip().lower()
        self.get_logger().info(f"Flight command received: '{cmd}'")
        if cmd == "arm":
            self.arm()
        elif cmd == "disarm":
            self.disarm()
        elif cmd == "offboard":
            self.set_offboard_mode()
        elif cmd == "land":
            self.land()
        else:
            self.get_logger().warn(f"Unknown flight command: '{cmd}'")

    def _odom_callback(self, msg: VehicleOdometry):
        """Store latest position from PX4 (NED frame)."""
        self._odom_x = msg.position[0]
        self._odom_y = msg.position[1]
        self._odom_z = msg.position[2]

        # Re-publish in a simpler format for other nodes
        ps = PoseStamped()
        ps.header.stamp = self.get_clock().now().to_msg()
        ps.header.frame_id = "map"
        ps.pose.position.x = self._odom_x
        ps.pose.position.y = self._odom_y
        ps.pose.position.z = self._odom_z
        self._pub_odom_out.publish(ps)

    def _status_callback(self, msg: VehicleStatus):
        """Track arming state and navigation mode."""
        prev_armed = self._armed
        self._armed = msg.arming_state == VehicleStatus.ARMING_STATE_ARMED
        self._nav_mode = msg.nav_state

        # Detect offboard mode (nav_state == 14 in PX4)
        self._offboard_active = self._nav_mode == VehicleStatus.NAVIGATION_STATE_OFFBOARD

        # Publish status for mission_manager
        status = {
            "armed": self._armed,
            "nav_state": int(self._nav_mode),
            "offboard": self._offboard_active,
            "setpoints_sent": self._setpoint_count,
        }
        msg_out = String()
        msg_out.data = json.dumps(status)
        self._pub_status_out.publish(msg_out)

        if self._armed != prev_armed:
            state_str = "ARMED" if self._armed else "DISARMED"
            self.get_logger().info(f"Vehicle {state_str}")

    def _setpoint_callback(self, msg: PoseStamped):
        """Receive desired position from mission_manager."""
        self._target_x = msg.pose.position.x
        self._target_y = msg.pose.position.y
        self._target_z = msg.pose.position.z

    # ------------------------------------------------------------------
    # Main control loop (10 Hz)
    # ------------------------------------------------------------------

    def _control_loop(self):
        """Continuously stream offboard keepalive and trajectory setpoint."""
        self._publish_offboard_control_mode()
        self._publish_trajectory_setpoint()
        self._setpoint_count += 1

        # After streaming for ~0.5 s (5 cycles at 10 Hz), request offboard + arm
        # This is called once; arm_on_start can be enabled via parameter or
        # triggered externally via the arm() method.
        if self._setpoint_count == 50:
            self.get_logger().info(
                "50 setpoints sent — ready to accept ARM/OFFBOARD commands."
            )

    def _publish_offboard_control_mode(self):
        """Must be published at >2 Hz to keep PX4 in offboard mode."""
        msg = OffboardControlMode()
        msg.timestamp = self._px4_timestamp()
        msg.position = True   # we are commanding in position mode
        msg.velocity = False
        msg.acceleration = False
        msg.attitude = False
        msg.body_rate = False
        self._pub_offboard_mode.publish(msg)

    def _publish_trajectory_setpoint(self):
        """Send current target position to PX4."""
        msg = TrajectorySetpoint()
        msg.timestamp = self._px4_timestamp()
        # NED frame: x=North, y=East, z=Down (negative = up)
        msg.position = [self._target_x, self._target_y, self._target_z]
        msg.yaw = 0.0  # face North; could be computed from target bearing
        self._pub_trajectory.publish(msg)

    # ------------------------------------------------------------------
    # Command helpers (called by mission_manager via service or topic)
    # ------------------------------------------------------------------

    def arm(self):
        """Send ARM command to PX4."""
        self.get_logger().info("Sending ARM command...")
        self._publish_vehicle_command(
            VehicleCommand.VEHICLE_CMD_COMPONENT_ARM_DISARM, param1=1.0
        )

    def disarm(self):
        """Send DISARM command to PX4."""
        self.get_logger().info("Sending DISARM command...")
        self._publish_vehicle_command(
            VehicleCommand.VEHICLE_CMD_COMPONENT_ARM_DISARM, param1=0.0
        )

    def set_offboard_mode(self):
        """Switch PX4 to offboard flight mode."""
        self.get_logger().info("Requesting OFFBOARD mode...")
        self._publish_vehicle_command(
            VehicleCommand.VEHICLE_CMD_DO_SET_MODE,
            param1=1.0,   # MAV_MODE_FLAG_CUSTOM_MODE_ENABLED
            param2=6.0,   # PX4 custom mode: offboard
        )

    def land(self):
        """Command PX4 to land in place."""
        self.get_logger().info("Sending LAND command...")
        self._publish_vehicle_command(VehicleCommand.VEHICLE_CMD_NAV_LAND)

    def set_position(self, x: float, y: float, z: float):
        """Convenience: update target position directly (meters, NED)."""
        self._target_x = x
        self._target_y = y
        self._target_z = z

    # ------------------------------------------------------------------
    # Internal helpers
    # ------------------------------------------------------------------

    def _publish_vehicle_command(self, command: int, param1: float = 0.0, param2: float = 0.0):
        msg = VehicleCommand()
        msg.timestamp = self._px4_timestamp()
        msg.param1 = param1
        msg.param2 = param2
        msg.command = command
        msg.target_system = 1
        msg.target_component = 1
        msg.source_system = 1
        msg.source_component = 1
        msg.from_external = True
        self._pub_vehicle_cmd.publish(msg)

    def _px4_timestamp(self) -> int:
        """PX4 expects timestamp in microseconds."""
        return int(self.get_clock().now().nanoseconds / 1000)

    # ------------------------------------------------------------------
    # Properties (read by mission_manager)
    # ------------------------------------------------------------------

    @property
    def is_armed(self) -> bool:
        return self._armed

    @property
    def is_offboard(self) -> bool:
        return self._offboard_active

    @property
    def position(self) -> tuple:
        return (self._odom_x, self._odom_y, self._odom_z)

    @property
    def setpoints_sent(self) -> int:
        return self._setpoint_count


def main(args=None):
    rclpy.init(args=args)
    node = OffboardControlNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()