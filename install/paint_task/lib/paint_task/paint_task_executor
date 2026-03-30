#!/usr/bin/env python3
"""
paint_task/nodes/paint_task_executor.py
=========================================
Paint Task Executor

Full autonomous task state machine that:
  1. Takes off to operating altitude
  2. Executes a 360° yaw sweep to identify all walls (calls wall_identifier)
  3. Presents the discovered wall map to the user
  4. Accepts user color selection per wall (or 'all')
  5. For each selected wall:
       a. Navigates to approach waypoint (standoff from wall surface)
       b. Aligns to face wall normal
       c. Executes a zigzag lawnmower spray pattern across the wall face
       d. Marks wall as painted in the wall map
  6. Returns to home and lands

State machine:
  IDLE
   → TAKEOFF             arm + climb to operating altitude
   → SWEEP               slow 360° yaw, wall_identifier collects data
   → AWAITING_SELECTION  publish wall map, wait for user color choices
   → NAVIGATE_TO_WALL    fly to approach waypoint for next wall
   → ALIGN               fine-position facing wall normal
   → PAINTING            execute zigzag spray pattern row by row
   → NEXT_WALL           check if more walls in queue
   → RETURN              fly back to home
   → LAND
   → IDLE

Topics published:
  /offboard_setpoint        geometry_msgs/PoseStamped   → offboard_control
  /spray_trigger            std_msgs/String (JSON)      → spray_controller
  /task_state               std_msgs/String (JSON)      → UI / debug
  /paint_path_markers       visualization_msgs/MarkerArray  → RViz
  /wall_id_command          std_msgs/String             → wall_identifier

Topics subscribed:
  /wall_map                 std_msgs/String (JSON)      ← wall_identifier
  /wall_id_status           std_msgs/String (JSON)      ← wall_identifier
  /drone_odometry           geometry_msgs/PoseStamped   ← offboard_control
  /drone_status             std_msgs/String (JSON)      ← offboard_control
  /paint_color_selection    std_msgs/String (JSON)      ← user / UI

Services:
  /start_paint_task         std_srvs/srv/Trigger        ← CLI / UI
"""

import json
import math
import time
from dataclasses import dataclass
from enum import Enum, auto
from typing import List, Optional, Dict

import rclpy
from rclpy.node import Node

from geometry_msgs.msg import PoseStamped, Point
from std_msgs.msg import String, Bool
from std_srvs.srv import Trigger
from visualization_msgs.msg import Marker, MarkerArray


# ── Constants ────────────────────────────────────────────────────────────────
TAKEOFF_ALTITUDE_M  = 1.5     # metres AGL
SPRAY_STANDOFF_M    = 1.2     # metres from wall face
SPRAY_ALTITUDE_M    = 1.5     # NED z (same as takeoff)
SWEEP_DURATION_S    = 14.0    # seconds for 360° identification sweep
SWEEP_YAW_RATE      = (2 * math.pi) / SWEEP_DURATION_S  # rad/s

# Spray pattern parameters
SPRAY_ROW_HEIGHT_M  = 0.40    # vertical step between spray rows
SPRAY_ROW_SPEED_M   = 0.15    # horizontal sweep speed (m per tick)
SPRAY_OVERLAP       = 0.10    # overlap between rows (metres)
SPRAY_WALL_HEIGHT   = 2.5     # metres of wall to cover
SPRAY_NUM_ROWS      = int(SPRAY_WALL_HEIGHT / (SPRAY_ROW_HEIGHT_M - SPRAY_OVERLAP))

# Position tolerances
XY_TOLERANCE_M      = 0.30    # metres
ALT_TOLERANCE_M     = 0.15    # metres
YAW_TOLERANCE_RAD   = 0.10    # radians

# PX4 pre-stream count before arming
PRESTREAM_COUNT     = 55

# Named colors → RGB for markers
COLOR_MAP = {
    "red":    (0.90, 0.10, 0.10),
    "blue":   (0.10, 0.30, 0.90),
    "green":  (0.10, 0.80, 0.20),
    "white":  (0.95, 0.95, 0.95),
    "yellow": (0.95, 0.85, 0.05),
    "orange": (0.95, 0.50, 0.05),
    "black":  (0.05, 0.05, 0.05),
}


class State(Enum):
    IDLE              = auto()
    TAKEOFF           = auto()
    SWEEP             = auto()
    AWAITING_SELECTION= auto()
    NAVIGATE_TO_WALL  = auto()
    ALIGN             = auto()
    PAINTING          = auto()
    NEXT_WALL         = auto()
    RETURN            = auto()
    LAND              = auto()
    FAILSAFE          = auto()


@dataclass
class PaintJob:
    wall_id:    str
    color:      str
    centroid_x: float
    centroid_y: float
    normal_x:   float
    normal_y:   float
    length:     float


class PaintTaskExecutorNode(Node):

    def __init__(self):
        super().__init__("paint_task_executor")

        # ── Parameters ────────────────────────────────────────────────
        self.declare_parameter("tick_rate_hz", 10.0)
        tick_hz = self.get_parameter("tick_rate_hz").value

        # ── State machine ─────────────────────────────────────────────
        self._state = State.IDLE
        self._prev_state = State.IDLE

        # ── Task data ─────────────────────────────────────────────────
        self._walls: List[dict]     = []
        self._paint_queue: List[PaintJob] = []
        self._current_job: Optional[PaintJob] = None
        self._color_selection: Dict[str, str] = {}  # wall_id → color

        # ── Sweep state ───────────────────────────────────────────────
        self._sweep_start: Optional[float] = None
        self._sweep_yaw_target = 0.0
        self._sweep_yaw_accumulated = 0.0
        self._scan_triggered = False

        # ── Navigation state ──────────────────────────────────────────
        self._nav_target = (0.0, 0.0, -TAKEOFF_ALTITUDE_M)
        self._nav_yaw_target = 0.0
        self._home = (0.0, 0.0, -TAKEOFF_ALTITUDE_M)

        # ── Spray pattern state ───────────────────────────────────────
        self._spray_rows: List[tuple] = []   # list of (start, end) waypoints
        self._spray_row_idx = 0
        self._spray_row_going_right = True
        self._spray_active = False
        self._spray_path_markers: List[tuple] = []  # (x,y,z,color) visited

        # ── Drone telemetry ───────────────────────────────────────────
        self._drone_x = 0.0
        self._drone_y = 0.0
        self._drone_z = 0.0
        self._drone_yaw = 0.0
        self._drone_armed = False
        self._drone_offboard = False
        self._setpoints_sent = 0
        self._offboard_triggered = False

        # ── Subscriptions ─────────────────────────────────────────────
        self.create_subscription(String,      "/wall_map",           self._wall_map_cb,       10)
        self.create_subscription(String,      "/wall_id_status",     self._wall_status_cb,    10)
        self.create_subscription(PoseStamped, "/drone_odometry",     self._odom_cb,           10)
        self.create_subscription(String,      "/drone_status",       self._drone_status_cb,   10)
        self.create_subscription(String,      "/paint_color_selection", self._color_select_cb, 10)

        # ── Publications ──────────────────────────────────────────────
        self._pub_setpoint    = self.create_publisher(PoseStamped,  "/offboard_setpoint",   10)
        self._pub_spray       = self.create_publisher(String,       "/spray_trigger",       10)
        self._pub_task_state  = self.create_publisher(String,       "/task_state",          10)
        self._pub_path_markers= self.create_publisher(MarkerArray,  "/paint_path_markers",  10)
        self._pub_wall_cmd    = self.create_publisher(String,       "/wall_id_command",     10)
        self._pub_flight_cmd  = self.create_publisher(String,       "/flight_command",      10)

        # ── Service ───────────────────────────────────────────────────
        self.create_service(Trigger, "/start_paint_task", self._start_task_cb)

        # ── Timer ─────────────────────────────────────────────────────
        self._timer = self.create_timer(1.0 / tick_hz, self._tick)

        self.get_logger().info(
            "PaintTaskExecutorNode ready.\n"
            "  Start:  ros2 service call /start_paint_task std_srvs/srv/Trigger\n"
            "  Colors: ros2 topic pub /paint_color_selection std_msgs/msg/String "
            "'{\"data\": \"{\\\"wall_01\\\": \\\"red\\\", \\\"all\\\": \\\"blue\\\"}\"}'"
        )

    # ── Callbacks ──────────────────────────────────────────────────────────

    def _wall_map_cb(self, msg: String):
        try:
            self._walls = json.loads(msg.data)
        except json.JSONDecodeError:
            pass

    def _wall_status_cb(self, msg: String):
        try:
            data = json.loads(msg.data)
            if data.get("phase") == "DONE" and self._state == State.SWEEP:
                self.get_logger().info(
                    f"Scan complete: {data['walls_found']} walls found."
                )
                self._transition(State.AWAITING_SELECTION)
        except json.JSONDecodeError:
            pass

    def _odom_cb(self, msg: PoseStamped):
        self._drone_x = msg.pose.position.x
        self._drone_y = msg.pose.position.y
        self._drone_z = msg.pose.position.z
        q = msg.pose.orientation
        self._drone_yaw = math.atan2(
            2*(q.w*q.z + q.x*q.y),
            1 - 2*(q.y*q.y + q.z*q.z)
        )

    def _drone_status_cb(self, msg: String):
        try:
            d = json.loads(msg.data)
            self._drone_armed    = d.get("armed", False)
            self._drone_offboard = d.get("offboard", False)
            self._setpoints_sent = d.get("setpoints_sent", 0)
        except json.JSONDecodeError:
            pass

    def _color_select_cb(self, msg: String):
        """
        Receive color selections from user.
        Expected JSON:
          {"wall_01": "red", "wall_02": "blue"}      — specific walls
          {"all": "red"}                              — paint all walls red
          {"wall_01": "red", "all": "blue"}           — wall_01=red, rest=blue
        """
        if self._state != State.AWAITING_SELECTION:
            self.get_logger().warn(
                "Color selection received but not in AWAITING_SELECTION state — ignored."
            )
            return
        try:
            selection = json.loads(msg.data)
            self._color_selection = selection
            self.get_logger().info(f"Color selection received: {selection}")

            # Build paint queue
            self._paint_queue = []
            default_color = selection.get("all", "")

            for wall in self._walls:
                wid   = wall["wall_id"]
                color = selection.get(wid, default_color)
                if not color:
                    self.get_logger().info(f"Wall {wid} has no color assigned — skipping.")
                    continue
                if color not in COLOR_MAP:
                    self.get_logger().warn(
                        f"Unknown color '{color}' for {wid}. "
                        f"Valid: {list(COLOR_MAP.keys())}"
                    )
                    color = "white"
                self._paint_queue.append(PaintJob(
                    wall_id    = wid,
                    color      = color,
                    centroid_x = wall["centroid_x"],
                    centroid_y = wall["centroid_y"],
                    normal_x   = wall["normal_x"],
                    normal_y   = wall["normal_y"],
                    length     = wall["length"],
                ))

            self.get_logger().info(
                f"Paint queue: {[f'{j.wall_id}={j.color}' for j in self._paint_queue]}"
            )
            self._transition(State.NEXT_WALL)

        except (json.JSONDecodeError, KeyError) as e:
            self.get_logger().error(f"Bad color selection JSON: {e}")

    def _start_task_cb(self, request, response):
        if self._state != State.IDLE:
            response.success = False
            response.message = f"Task already running (state={self._state.name})"
            return response
        self._transition(State.TAKEOFF)
        response.success = True
        response.message = "Paint task started."
        return response

    # ── Main tick ──────────────────────────────────────────────────────────

    def _tick(self):
        # Publish task state every tick for UI
        self._publish_task_state()

        handler = {
            State.IDLE:               self._s_idle,
            State.TAKEOFF:            self._s_takeoff,
            State.SWEEP:              self._s_sweep,
            State.AWAITING_SELECTION: self._s_awaiting,
            State.NAVIGATE_TO_WALL:   self._s_navigate,
            State.ALIGN:              self._s_align,
            State.PAINTING:           self._s_painting,
            State.NEXT_WALL:          self._s_next_wall,
            State.RETURN:             self._s_return,
            State.LAND:               self._s_land,
            State.FAILSAFE:           self._s_failsafe,
        }.get(self._state, self._s_idle)
        handler()

    # ── State handlers ─────────────────────────────────────────────────────

    def _s_idle(self):
        pass

    def _s_takeoff(self):
        # Stream setpoints before arming
        self._send_setpoint(0.0, 0.0, -TAKEOFF_ALTITUDE_M, 0.0)

        if not self._offboard_triggered and self._setpoints_sent >= PRESTREAM_COUNT:
            self._pub_flight_cmd.publish(self._str("arm"))
            time.sleep(0.5)
            self._pub_flight_cmd.publish(self._str("offboard"))
            self._offboard_triggered = True
            self.get_logger().info("Takeoff: ARM + OFFBOARD requested")

        if self._drone_offboard and self._drone_armed:
            alt_err = abs(self._drone_z - (-TAKEOFF_ALTITUDE_M))
            if alt_err < ALT_TOLERANCE_M:
                self.get_logger().info("Takeoff complete. Starting wall identification sweep.")
                self._transition(State.SWEEP)

    def _s_sweep(self):
        """Slowly rotate 360° while wall_identifier collects scan data."""
        if self._sweep_start is None:
            self._sweep_start = time.monotonic()
            # Tell wall_identifier to start collecting
            self._pub_wall_cmd.publish(self._str("start"))
            self.get_logger().info("Starting 360° sweep for wall identification...")

        elapsed = time.monotonic() - self._sweep_start
        fraction = min(elapsed / SWEEP_DURATION_S, 1.0)
        sweep_yaw = -math.pi + fraction * 2 * math.pi  # -180° → +180°

        # Command drone to hold position but rotate
        self._send_setpoint(0.0, 0.0, -TAKEOFF_ALTITUDE_M, sweep_yaw)

        if elapsed >= SWEEP_DURATION_S + 2.0:  # +2s grace after scanner done
            self.get_logger().warn("Sweep timeout — forcing AWAITING_SELECTION")
            self._transition(State.AWAITING_SELECTION)

    def _s_awaiting(self):
        """Hold position and wait for user to publish color selections."""
        self._send_setpoint(0.0, 0.0, -TAKEOFF_ALTITUDE_M, 0.0)

        # Print discovered walls every 5 seconds as reminder
        if not hasattr(self, "_last_wall_print"):
            self._last_wall_print = 0.0
        now = time.monotonic()
        if now - self._last_wall_print > 5.0:
            self._last_wall_print = now
            self.get_logger().info(
                f"\n{'='*60}\n"
                f"  WALLS IDENTIFIED: {len(self._walls)}\n" +
                "\n".join([
                    f"  {w['wall_id']}: at ({w['centroid_x']:.1f}, {w['centroid_y']:.1f}) "
                    f"length={w['length']:.1f}m"
                    for w in self._walls
                ]) +
                f"\n\n  To paint, publish color selection JSON to:\n"
                f"  /paint_color_selection\n"
                f"\n  Example:\n"
                f"  ros2 topic pub --once /paint_color_selection "
                f"std_msgs/msg/String "
                f"'{{\"data\": \"{{}}\".format(json.dumps({{\"all\":\"red\"}}))}}\n"
                f"{'='*60}"
            )

    def _s_navigate(self):
        """Fly to approach waypoint for current wall."""
        if self._current_job is None:
            self._transition(State.NEXT_WALL)
            return

        job = self._current_job
        # Approach point = centroid + standoff along inward normal
        tx = job.centroid_x - job.normal_x * SPRAY_STANDOFF_M
        ty = job.centroid_y - job.normal_y * SPRAY_STANDOFF_M

        # Yaw to face the wall (opposite to outward normal)
        target_yaw = math.atan2(-job.normal_y, -job.normal_x)

        self._send_setpoint(tx, ty, -SPRAY_ALTITUDE_M, target_yaw)

        dist = self._xy_dist(tx, ty)
        yaw_err = abs(self._angle_diff(self._drone_yaw, target_yaw))

        if dist < XY_TOLERANCE_M and yaw_err < YAW_TOLERANCE_RAD:
            self.get_logger().info(
                f"Reached approach point for {job.wall_id}. Aligning..."
            )
            self._transition(State.ALIGN)

    def _s_align(self):
        """Fine-align: inch forward until at exact standoff distance."""
        job = self._current_job
        tx = job.centroid_x - job.normal_x * SPRAY_STANDOFF_M
        ty = job.centroid_y - job.normal_y * SPRAY_STANDOFF_M
        target_yaw = math.atan2(-job.normal_y, -job.normal_x)

        self._send_setpoint(tx, ty, -SPRAY_ALTITUDE_M, target_yaw)

        dist = self._xy_dist(tx, ty)
        yaw_err = abs(self._angle_diff(self._drone_yaw, target_yaw))

        if dist < 0.15 and yaw_err < 0.05:
            self.get_logger().info(
                f"Aligned to {job.wall_id}. Building spray pattern..."
            )
            self._build_spray_pattern(job)
            self._spray_row_idx = 0
            self._spray_row_going_right = True
            self._transition(State.PAINTING)

    def _s_painting(self):
        """Execute zigzag spray pattern row by row."""
        job = self._current_job
        if self._spray_row_idx >= len(self._spray_rows):
            # All rows done
            self._stop_spray(job)
            self.get_logger().info(
                f"Painting complete for {job.wall_id} ({job.color})."
            )
            self._transition(State.NEXT_WALL)
            return

        # Current row target
        row_start, row_end = self._spray_rows[self._spray_row_idx]
        target = row_end if self._spray_row_going_right else row_start
        tx, ty, tz = target

        target_yaw = math.atan2(-job.normal_y, -job.normal_x)
        self._send_setpoint(tx, ty, tz, target_yaw)

        # Start spraying as soon as painting begins
        if not self._spray_active:
            self._start_spray(job)

        # Track path for visualization
        self._spray_path_markers.append(
            (self._drone_x, self._drone_y, self._drone_z,
             *COLOR_MAP.get(job.color, (1.0, 1.0, 1.0)))
        )
        self._publish_path_markers()

        dist = self._xy_dist(tx, ty)
        if dist < XY_TOLERANCE_M:
            # Move to next row
            self._spray_row_idx += 1
            self._spray_row_going_right = not self._spray_row_going_right

    def _s_next_wall(self):
        """Pick next wall from queue and navigate to it."""
        # Mark current as done
        if self._current_job:
            for w in self._walls:
                if w["wall_id"] == self._current_job.wall_id:
                    w["painted"] = True
                    w["color"]   = self._current_job.color
            self._current_job = None

        if not self._paint_queue:
            self.get_logger().info("All walls painted. Returning home.")
            self._transition(State.RETURN)
            return

        self._current_job = self._paint_queue.pop(0)
        self._spray_path_markers = []
        self.get_logger().info(
            f"Next wall: {self._current_job.wall_id} color={self._current_job.color}"
        )
        self._transition(State.NAVIGATE_TO_WALL)

    def _s_return(self):
        """Fly back to home."""
        hx, hy, hz = self._home
        self._send_setpoint(hx, hy, hz, 0.0)
        if self._xy_dist(hx, hy) < XY_TOLERANCE_M:
            self.get_logger().info("Reached home. Landing.")
            self._transition(State.LAND)

    def _s_land(self):
        self._pub_flight_cmd.publish(self._str("land"))
        self.get_logger().info("Landing command sent. Task complete.")
        self._transition(State.IDLE)
        self._offboard_triggered = False
        self._sweep_start = None
        self._scan_triggered = False

    def _s_failsafe(self):
        self.get_logger().error("FAILSAFE: commanding immediate land!")
        self._pub_flight_cmd.publish(self._str("land"))

    # ── Spray pattern builder ───────────────────────────────────────────────

    def _build_spray_pattern(self, job: PaintJob):
        """
        Build a zigzag (lawnmower) path across the wall face.

        Coordinate system:
          - Origin at wall centroid - standoff * normal
          - Along-wall axis:  perpendicular to normal (right vector)
          - Altitude axis:    Z (up)

        Each row is a horizontal sweep across the wall width.
        Rows are stacked vertically with SPRAY_ROW_HEIGHT_M spacing.
        """
        # Right vector (perpendicular to normal, in XY plane)
        rx = -job.normal_y
        ry =  job.normal_x

        # Approach centre point (drone hovers here to spray)
        cx = job.centroid_x - job.normal_x * SPRAY_STANDOFF_M
        cy = job.centroid_y - job.normal_y * SPRAY_STANDOFF_M

        half_length = job.length / 2.0

        self._spray_rows = []
        alt_base = -SPRAY_ALTITUDE_M  # NED: negative is up

        for row in range(SPRAY_NUM_ROWS):
            z = alt_base + row * SPRAY_ROW_HEIGHT_M  # step upward

            # Row start (left edge of wall)
            sx = cx - rx * half_length
            sy = cy - ry * half_length

            # Row end (right edge of wall)
            ex = cx + rx * half_length
            ey = cy + ry * half_length

            self._spray_rows.append(
                ((sx, sy, z), (ex, ey, z))
            )

        self.get_logger().info(
            f"Spray pattern for {job.wall_id}: "
            f"{len(self._spray_rows)} rows, "
            f"wall_length={job.length:.1f}m, "
            f"standoff={SPRAY_STANDOFF_M}m"
        )

    # ── Spray control ──────────────────────────────────────────────────────

    def _start_spray(self, job: PaintJob):
        self._spray_active = True
        payload = {
            "action":   "start",
            "wall":     job.wall_id,
            "color":    job.color,
            "duration": 9999,  # keep open until stop called
            "pos_x":    self._drone_x,
            "pos_y":    self._drone_y,
            "pos_z":    self._drone_z,
        }
        msg = String(); msg.data = json.dumps(payload)
        self._pub_spray.publish(msg)
        self.get_logger().info(f"Spray ON — color={job.color}, wall={job.wall_id}")

    def _stop_spray(self, job: PaintJob):
        self._spray_active = False
        msg = String(); msg.data = json.dumps({"action": "stop", "wall": job.wall_id})
        self._pub_spray.publish(msg)
        self.get_logger().info("Spray OFF")

    # ── RViz visualization ─────────────────────────────────────────────────

    def _publish_path_markers(self):
        ma = MarkerArray()
        for i, (x, y, z, r, g, b) in enumerate(self._spray_path_markers):
            m = Marker()
            m.header.frame_id = "map"
            m.header.stamp    = self.get_clock().now().to_msg()
            m.ns   = "spray_path"
            m.id   = i
            m.type = Marker.SPHERE
            m.action = Marker.ADD
            m.pose.position.x = x
            m.pose.position.y = y
            m.pose.position.z = -z  # convert NED to RViz Z-up
            m.pose.orientation.w = 1.0
            m.scale.x = m.scale.y = m.scale.z = 0.06
            m.color.r = r; m.color.g = g; m.color.b = b; m.color.a = 0.85
            ma.markers.append(m)
        self._pub_path_markers.publish(ma)

    def _publish_task_state(self):
        state = {
            "state":       self._state.name,
            "walls_found": len(self._walls),
            "queue_len":   len(self._paint_queue),
            "current_job": (self._current_job.wall_id
                            if self._current_job else None),
            "current_color": (self._current_job.color
                              if self._current_job else None),
            "spray_row":   self._spray_row_idx,
            "spray_rows":  len(self._spray_rows),
            "spray_active": self._spray_active,
            "drone_pos":   [round(self._drone_x, 2),
                            round(self._drone_y, 2),
                            round(self._drone_z, 2)],
        }
        msg = String(); msg.data = json.dumps(state)
        self._pub_task_state.publish(msg)

    # ── Helpers ────────────────────────────────────────────────────────────

    def _send_setpoint(self, x: float, y: float, z: float, yaw: float):
        msg = PoseStamped()
        msg.header.stamp    = self.get_clock().now().to_msg()
        msg.header.frame_id = "map"
        msg.pose.position.x = x
        msg.pose.position.y = y
        msg.pose.position.z = z
        # Encode yaw in orientation quaternion
        msg.pose.orientation.z = math.sin(yaw / 2)
        msg.pose.orientation.w = math.cos(yaw / 2)
        self._pub_setpoint.publish(msg)

    def _transition(self, new_state: State):
        if new_state != self._state:
            self.get_logger().info(
                f"State: {self._state.name} → {new_state.name}"
            )
            self._prev_state = self._state
            self._state = new_state

    def _xy_dist(self, tx: float, ty: float) -> float:
        return math.sqrt((self._drone_x - tx)**2 + (self._drone_y - ty)**2)

    def _angle_diff(self, a: float, b: float) -> float:
        d = a - b
        while d >  math.pi: d -= 2*math.pi
        while d < -math.pi: d += 2*math.pi
        return d

    @staticmethod
    def _str(s: str) -> String:
        msg = String(); msg.data = s; return msg


def main(args=None):
    rclpy.init(args=args)
    node = PaintTaskExecutorNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
