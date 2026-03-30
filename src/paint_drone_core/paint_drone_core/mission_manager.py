#!/usr/bin/env python3
"""
paint_drone_core/mission_manager.py
=====================================
Mission Manager Node — the brain of the paint drone.

Implements a state machine that drives the drone through a full painting mission:

  IDLE
   -> TAKEOFF        (on StartMission service call)
   -> NAVIGATE       (fly toward target wall)
   -> ALIGN          (position in front of wall at spray distance)
   -> SPRAY          (activate virtual spray)
   -> RETURN         (fly back to home position)
   -> LAND           (land and disarm)
   -> IDLE

Each state is a method prefixed with _state_*.
Transitions are driven by:
  - Wall detection data from wall_detector (/wall_info)
  - Drone odometry (/drone_odometry)
  - Drone status (/drone_status)
  - Timer ticks (self._timer, 5 Hz)

External interface:
  Service  /start_mission  (StartMission) — start a mission
  Publishes /offboard_setpoint  (PoseStamped) — desired drone position
  Publishes /spray_trigger      (String)       — triggers spray_controller
  Publishes /mission_state      (String)       — current state name (debug)
"""

import json
import math
import time
from enum import Enum, auto

import rclpy
from rclpy.node import Node

from geometry_msgs.msg import PoseStamped
from std_msgs.msg import String

from paint_drone_msgs.srv import StartMission


# ---------------------------------------------------------------------------
# State definitions
# ---------------------------------------------------------------------------

class State(Enum):
    IDLE      = auto()
    TAKEOFF   = auto()
    NAVIGATE  = auto()
    ALIGN     = auto()
    SPRAY     = auto()
    RETURN    = auto()
    LAND      = auto()
    FAILSAFE  = auto()


# Mapping from target_wall name to NED navigation waypoint (x, y, z_hold)
# These are simulation-specific; adjust to match your Gazebo world layout.
WALL_WAYPOINTS = {
    "north": (8.0,  0.0, -1.5),   # fly 8 m north at 1.5 m altitude
    "south": (-8.0, 0.0, -1.5),
    "east":  (0.0,  8.0, -1.5),
    "west":  (0.0, -8.0, -1.5),
}

# Spray standoff distance from wall (metres)
SPRAY_STANDOFF = 1.5

# Takeoff altitude (NED: negative = up)
TAKEOFF_ALT_NED = -1.5

# Altitude tolerance for "reached altitude" check (metres)
ALT_TOLERANCE = 0.2

# XY position tolerance for "reached waypoint" check (metres)
XY_TOLERANCE = 0.4

# Arm/offboard pre-stream count threshold
PRESTREAM_COUNT = 55


class MissionManagerNode(Node):

    def __init__(self):
        super().__init__("mission_manager")

        # ---------- Parameters ----------
        self.declare_parameter("default_spray_duration", 3.0)
        self.declare_parameter("tick_rate_hz", 5.0)

        self._default_spray_duration = self.get_parameter("default_spray_duration").value
        tick_hz = self.get_parameter("tick_rate_hz").value

        # ---------- Mission state ----------
        self._state = State.IDLE
        self._mission: dict = {}          # populated on StartMission
        self._spray_start_time: float = 0.0
        self._spray_duration: float = self._default_spray_duration
        self._nav_target: tuple = (0.0, 0.0, TAKEOFF_ALT_NED)  # (x, y, z NED)
        self._home: tuple = (0.0, 0.0, TAKEOFF_ALT_NED)
        self._offboard_triggered: bool = False

        # ---------- Sensor cache ----------
        self._wall_distance: float = float("inf")
        self._wall_angle_deg: float = 0.0
        self._wall_detected: bool = False

        self._drone_x: float = 0.0
        self._drone_y: float = 0.0
        self._drone_z: float = 0.0

        self._drone_armed: bool = False
        self._drone_offboard: bool = False
        self._setpoints_sent: int = 0

        # ---------- Publishers ----------
        self._pub_setpoint = self.create_publisher(PoseStamped, "/offboard_setpoint", 10)
        self._pub_spray = self.create_publisher(String, "/spray_trigger", 10)
        self._pub_state = self.create_publisher(String, "/mission_state", 10)

        # ---------- Subscribers ----------
        self.create_subscription(String, "/wall_info", self._wall_info_callback, 10)
        self.create_subscription(PoseStamped, "/drone_odometry", self._odom_callback, 10)
        self.create_subscription(String, "/drone_status", self._status_callback, 10)

        # ---------- Service ----------
        self._srv = self.create_service(
            StartMission, "/start_mission", self._start_mission_callback
        )

        # ---------- Timer ----------
        self._timer = self.create_timer(1.0 / tick_hz, self._tick)

        self.get_logger().info("MissionManagerNode ready.  Waiting for /start_mission call.")

    # ------------------------------------------------------------------
    # Callbacks
    # ------------------------------------------------------------------

    def _wall_info_callback(self, msg: String):
        try:
            data = json.loads(msg.data)
            self._wall_distance = data.get("distance", float("inf"))
            self._wall_angle_deg = data.get("angle_deg", 0.0)
            self._wall_detected = data.get("detected", False)
        except json.JSONDecodeError:
            self.get_logger().warn("Bad JSON from /wall_info")

    def _odom_callback(self, msg: PoseStamped):
        self._drone_x = msg.pose.position.x
        self._drone_y = msg.pose.position.y
        self._drone_z = msg.pose.position.z

    def _status_callback(self, msg: String):
        try:
            data = json.loads(msg.data)
            self._drone_armed = data.get("armed", False)
            self._drone_offboard = data.get("offboard", False)
            self._setpoints_sent = data.get("setpoints_sent", 0)
        except json.JSONDecodeError:
            pass

    def _start_mission_callback(self, request, response):
        if self._state != State.IDLE:
            response.accepted = False
            response.message = f"Busy — currently in state {self._state.name}"
            return response

        wall = request.target_wall.lower()
        if wall not in WALL_WAYPOINTS:
            response.accepted = False
            response.message = f"Unknown wall '{wall}'. Choose from: {list(WALL_WAYPOINTS)}"
            return response

        self._mission = {
            "target_wall": wall,
            "spray_duration": request.spray_duration if request.spray_duration > 0
                              else self._default_spray_duration,
            "color": request.color or "default",
        }
        self._spray_duration = self._mission["spray_duration"]
        self._nav_target = WALL_WAYPOINTS[wall]

        self._transition(State.TAKEOFF)

        response.accepted = True
        response.message = (
            f"Mission accepted: wall={wall}, "
            f"duration={self._mission['spray_duration']}s, "
            f"color={self._mission['color']}"
        )
        self.get_logger().info(response.message)
        return response

    # ------------------------------------------------------------------
    # State machine tick (5 Hz)
    # ------------------------------------------------------------------

    def _tick(self):
        # Publish current state for debugging
        state_msg = String()
        state_msg.data = self._state.name
        self._pub_state.publish(state_msg)

        # Dispatch to state handler
        handler = {
            State.IDLE:     self._state_idle,
            State.TAKEOFF:  self._state_takeoff,
            State.NAVIGATE: self._state_navigate,
            State.ALIGN:    self._state_align,
            State.SPRAY:    self._state_spray,
            State.RETURN:   self._state_return,
            State.LAND:     self._state_land,
            State.FAILSAFE: self._state_failsafe,
        }.get(self._state, self._state_idle)
        handler()

    # ------------------------------------------------------------------
    # State handlers
    # ------------------------------------------------------------------

    def _state_idle(self):
        """Do nothing — wait for StartMission service call."""
        pass

    def _state_takeoff(self):
        """
        1. Stream setpoints so PX4 will accept offboard mode.
        2. ARM the drone.
        3. Switch to OFFBOARD mode.
        4. Command climb to takeoff altitude.
        5. Transition to NAVIGATE once altitude reached.
        """
        # Command: hold current XY, climb to takeoff altitude
        self._send_setpoint(0.0, 0.0, TAKEOFF_ALT_NED)

        if not self._offboard_triggered and self._setpoints_sent >= PRESTREAM_COUNT:
            # Request offboard mode and arm via a dedicated topic
            # offboard_control node watches /offboard_command for these requests
            self._publish_flight_command("arm")
            time.sleep(0.5)
            self._publish_flight_command("offboard")
            self._offboard_triggered = True
            self.get_logger().info("Takeoff: ARM + OFFBOARD requested")

        # Check if we've reached takeoff altitude (within tolerance)
        if self._drone_offboard and self._drone_armed:
            alt_error = abs(self._drone_z - TAKEOFF_ALT_NED)
            if alt_error < ALT_TOLERANCE:
                self.get_logger().info(
                    f"Takeoff complete. Altitude: {self._drone_z:.2f} m (NED)"
                )
                self._transition(State.NAVIGATE)

    def _state_navigate(self):
        """
        Fly toward the pre-approach point for the target wall.
        The pre-approach point is offset back from the wall by SPRAY_STANDOFF.
        Transition to ALIGN when close enough.
        """
        wx, wy, wz = self._nav_target
        self._send_setpoint(wx, wy, wz)

        dist = self._xy_distance(wx, wy)
        if dist < XY_TOLERANCE:
            self.get_logger().info(
                f"Reached navigation waypoint ({wx:.1f}, {wy:.1f}). "
                "Switching to ALIGN."
            )
            self._transition(State.ALIGN)

    def _state_align(self):
        """
        Use wall detector data to inch toward the wall until we are at
        SPRAY_STANDOFF distance, then align heading toward the wall.
        For MVP: we assume the wall is directly ahead (X-axis) — simple.
        Transition to SPRAY once aligned.
        """
        if not self._wall_detected:
            self.get_logger().warn("ALIGN: no wall detected yet — holding position.")
            return

        error = self._wall_distance - SPRAY_STANDOFF

        if abs(error) < 0.15:
            self.get_logger().info(
                f"ALIGN: wall at {self._wall_distance:.2f} m — aligned. Ready to spray."
            )
            self._transition(State.SPRAY)
            return

        # Move toward or away from wall along X axis (assumes wall is north)
        wx, wy, _ = self._nav_target
        step = 0.2 * math.copysign(1, error)   # 20 cm steps
        new_x = self._drone_x + step
        self._send_setpoint(new_x, self._drone_y, TAKEOFF_ALT_NED)
        self.get_logger().debug(
            f"ALIGN: wall_dist={self._wall_distance:.2f}m  error={error:.2f}m  step={step:.2f}"
        )

    def _state_spray(self):
        """
        Hold position and trigger the virtual spray.
        Transition to RETURN after spray_duration seconds.
        """
        if self._spray_start_time == 0.0:
            self._spray_start_time = time.monotonic()
            trigger = String()
            trigger.data = json.dumps({
                "action": "start",
                "wall": self._mission.get("target_wall", "unknown"),
                "color": self._mission.get("color", "default"),
                "duration": self._spray_duration,
                "pos_x": self._drone_x,
                "pos_y": self._drone_y,
                "pos_z": self._drone_z,
            })
            self._pub_spray.publish(trigger)
            self.get_logger().info(
                f"SPRAY: started — wall={self._mission['target_wall']}, "
                f"duration={self._spray_duration}s"
            )

        # Hold position during spray
        self._send_setpoint(self._drone_x, self._drone_y, TAKEOFF_ALT_NED)

        elapsed = time.monotonic() - self._spray_start_time
        if elapsed >= self._spray_duration:
            # Signal spray stop
            stop_msg = String()
            stop_msg.data = json.dumps({"action": "stop"})
            self._pub_spray.publish(stop_msg)
            self.get_logger().info(f"SPRAY: complete after {elapsed:.1f}s")
            self._transition(State.RETURN)

    def _state_return(self):
        """Fly back to home position."""
        hx, hy, hz = self._home
        self._send_setpoint(hx, hy, hz)

        dist = self._xy_distance(hx, hy)
        if dist < XY_TOLERANCE:
            self.get_logger().info("RETURN: reached home. Switching to LAND.")
            self._transition(State.LAND)

    def _state_land(self):
        """Command landing — PX4 will handle the descent."""
        self._publish_flight_command("land")
        self.get_logger().info("LAND: landing command sent.")
        self._transition(State.IDLE)
        # Reset mission state
        self._spray_start_time = 0.0
        self._offboard_triggered = False
        self.get_logger().info("Mission complete. Back to IDLE.")

    def _state_failsafe(self):
        """Emergency: command land immediately."""
        self.get_logger().error("FAILSAFE: commanding immediate land!")
        self._publish_flight_command("land")

    # ------------------------------------------------------------------
    # Helpers
    # ------------------------------------------------------------------

    def _transition(self, new_state: State):
        self.get_logger().info(f"State: {self._state.name} -> {new_state.name}")
        self._state = new_state

    def _send_setpoint(self, x: float, y: float, z: float):
        """Publish a desired position to the offboard_control node."""
        msg = PoseStamped()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = "map"
        msg.pose.position.x = x
        msg.pose.position.y = y
        msg.pose.position.z = z
        self._pub_setpoint.publish(msg)

    def _publish_flight_command(self, command: str):
        """
        Publishes a string command for offboard_control to act on.
        Commands: 'arm', 'disarm', 'offboard', 'land'
        offboard_control listens on /flight_command.
        """
        msg = String()
        msg.data = command
        # We publish to a dedicated topic that offboard_control watches
        if not hasattr(self, "_pub_flight_cmd"):
            self._pub_flight_cmd = self.create_publisher(String, "/flight_command", 10)
        self._pub_flight_cmd.publish(msg)

    def _xy_distance(self, tx: float, ty: float) -> float:
        return math.sqrt((self._drone_x - tx) ** 2 + (self._drone_y - ty) ** 2)


def main(args=None):
    rclpy.init(args=args)
    node = MissionManagerNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
