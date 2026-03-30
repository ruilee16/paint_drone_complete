#!/usr/bin/env python3
"""
paint_task/nodes/wall_identifier.py
=====================================
Wall Identifier Node

The drone systematically rotates 360° and uses the 2D laser scan
to detect, segment, and register all distinct walls in the environment.

Algorithm:
  1. Drone hovers at a fixed altitude
  2. Rotates slowly 360° (yaw sweep)
  3. At each heading angle, reads the LaserScan forward arc
  4. Groups consecutive close-range readings into wall segments
  5. Fits a line to each segment (least-squares) → wall normal + centroid
  6. Deduplicates walls that appear at the same bearing from multiple angles
  7. Assigns each wall a unique ID and publishes the wall map

Published topics:
  /wall_map         std_msgs/String   (JSON: list of detected walls)
  /wall_markers     visualization_msgs/MarkerArray  (RViz display)
  /wall_id_status   std_msgs/String   (current phase: SCANNING | DONE | ERROR)

Subscribed topics:
  /scan             sensor_msgs/LaserScan
  /drone_odometry   geometry_msgs/PoseStamped
"""

import json
import math
import time
from dataclasses import dataclass, field, asdict
from typing import List, Optional

import numpy as np
import rclpy
from rclpy.node import Node

from geometry_msgs.msg import PoseStamped, Point
from sensor_msgs.msg import LaserScan
from std_msgs.msg import String
from visualization_msgs.msg import Marker, MarkerArray


# ── Tuning constants ─────────────────────────────────────────────────────────
WALL_MIN_POINTS     = 8       # min laser points to call something a wall
WALL_MAX_GAP        = 0.40    # metres — max gap between points in same wall
WALL_MIN_LENGTH     = 0.80    # metres — minimum wall segment length
WALL_MAX_RANGE      = 12.0    # metres — ignore readings beyond this
WALL_MIN_RANGE      = 0.30    # metres — ignore too-close (own body)
MERGE_DISTANCE      = 0.60    # metres — centroids closer than this = same wall
FORWARD_ARC_DEG     = 45.0    # degrees — forward detection cone per scan


@dataclass
class WallRecord:
    """A detected wall segment."""
    wall_id:    str
    centroid_x: float          # world-frame centroid (metres)
    centroid_y: float
    normal_x:   float          # outward-facing unit normal
    normal_y:   float
    length:     float          # estimated wall width (metres)
    distance:   float          # distance from drone when detected
    heading:    float          # drone yaw when detected (radians)
    confidence: float          # 0-1 quality score
    painted:    bool = False
    color:      str  = ""
    point_count: int = 0


class WallIdentifierNode(Node):

    def __init__(self):
        super().__init__("wall_identifier")

        # ── Parameters ────────────────────────────────────────────────
        self.declare_parameter("scan_complete_after_sec", 12.0)
        self.declare_parameter("publish_rate_hz", 5.0)

        self._scan_duration = self.get_parameter("scan_complete_after_sec").value
        rate_hz = self.get_parameter("publish_rate_hz").value

        # ── State ─────────────────────────────────────────────────────
        self._walls: List[WallRecord] = []
        self._scan_start_time: Optional[float] = None
        self._scanning = False
        self._scan_complete = False

        self._latest_scan: Optional[LaserScan] = None
        self._drone_x = 0.0
        self._drone_y = 0.0
        self._drone_yaw = 0.0

        self._wall_counter = 0

        # ── Subscriptions ─────────────────────────────────────────────
        self.create_subscription(LaserScan, "/scan", self._scan_cb, 10)
        self.create_subscription(PoseStamped, "/drone_odometry", self._odom_cb, 10)
        self.create_subscription(String, "/wall_id_command", self._command_cb, 10)

        # ── Publications ──────────────────────────────────────────────
        self._pub_wall_map    = self.create_publisher(String,      "/wall_map",       10)
        self._pub_markers     = self.create_publisher(MarkerArray, "/wall_markers",   10)
        self._pub_status      = self.create_publisher(String,      "/wall_id_status", 10)

        # ── Timer ─────────────────────────────────────────────────────
        self._timer = self.create_timer(1.0 / rate_hz, self._tick)

        self.get_logger().info("WallIdentifierNode ready. "
                               "Publish 'start' to /wall_id_command to begin scan.")

    # ── Callbacks ──────────────────────────────────────────────────────────

    def _scan_cb(self, msg: LaserScan):
        self._latest_scan = msg
        if self._scanning:
            self._process_scan(msg)

    def _odom_cb(self, msg: PoseStamped):
        self._drone_x = msg.pose.position.x
        self._drone_y = msg.pose.position.y
        q = msg.pose.orientation
        siny = 2.0 * (q.w * q.z + q.x * q.y)
        cosy = 1.0 - 2.0 * (q.y * q.y + q.z * q.z)
        self._drone_yaw = math.atan2(siny, cosy)

    def _command_cb(self, msg: String):
        cmd = msg.data.strip().lower()
        if cmd == "start":
            self._start_scan()
        elif cmd == "reset":
            self._reset()
        elif cmd == "stop":
            self._scanning = False
            self.get_logger().info("Scan stopped manually.")

    # ── Scan control ───────────────────────────────────────────────────────

    def _start_scan(self):
        if self._scanning:
            self.get_logger().warn("Already scanning.")
            return
        self.get_logger().info("Starting 360° wall identification scan...")
        self._walls = []
        self._wall_counter = 0
        self._scan_start_time = time.monotonic()
        self._scanning = True
        self._scan_complete = False

    def _reset(self):
        self._walls = []
        self._wall_counter = 0
        self._scanning = False
        self._scan_complete = False
        self.get_logger().info("Wall map reset.")

    # ── Main scan processing ────────────────────────────────────────────────

    def _process_scan(self, scan: LaserScan):
        """Extract wall segments from one laser scan frame."""
        ranges   = scan.ranges
        angle_min = scan.angle_min
        angle_inc = scan.angle_increment

        # ── 1. Convert to Cartesian points (laser frame) ──────────────
        points = []
        for i, r in enumerate(ranges):
            if math.isnan(r) or math.isinf(r):
                continue
            if r < WALL_MIN_RANGE or r > WALL_MAX_RANGE:
                continue
            a = angle_min + i * angle_inc
            x_l = r * math.cos(a)
            y_l = r * math.sin(a)
            points.append((x_l, y_l, r, a))

        if len(points) < WALL_MIN_POINTS:
            return

        # ── 2. Segment into clusters (gap-based) ──────────────────────
        clusters = []
        current = [points[0]]
        for i in range(1, len(points)):
            dx = points[i][0] - points[i-1][0]
            dy = points[i][1] - points[i-1][1]
            if math.sqrt(dx*dx + dy*dy) > WALL_MAX_GAP:
                if len(current) >= WALL_MIN_POINTS:
                    clusters.append(current)
                current = [points[i]]
            else:
                current.append(points[i])
        if len(current) >= WALL_MIN_POINTS:
            clusters.append(current)

        # ── 3. Fit line to each cluster → extract wall properties ──────
        for cluster in clusters:
            wall = self._fit_wall(cluster)
            if wall is None:
                continue
            # Convert from laser frame to world frame
            wall = self._transform_to_world(wall)
            # Merge with existing walls or add new
            self._merge_or_add(wall)

    def _fit_wall(self, cluster: list) -> Optional[dict]:
        """Least-squares line fit to a cluster of laser points."""
        xs = np.array([p[0] for p in cluster])
        ys = np.array([p[1] for p in cluster])

        # Span (length) of the cluster
        x_span = xs.max() - xs.min()
        y_span = ys.max() - ys.min()
        length = math.sqrt(x_span**2 + y_span**2)

        if length < WALL_MIN_LENGTH:
            return None

        # Centroid
        cx = float(np.mean(xs))
        cy = float(np.mean(ys))

        # Line direction (principal component)
        dxs = xs - cx
        dys = ys - cy
        angle = math.atan2(float(np.sum(dxs * dys)),
                           float(np.sum(dxs * dxs) - np.sum(dys * dys)) / 2.0)

        # Wall normal (perpendicular to line direction, pointing toward drone)
        nx = -math.sin(angle)
        ny =  math.cos(angle)

        # Ensure normal points toward drone (origin of laser frame)
        if cx * nx + cy * ny > 0:  # centroid in same direction as normal
            nx, ny = -nx, -ny      # flip

        dist = math.sqrt(cx*cx + cy*cy)
        confidence = min(1.0, len(cluster) / 30.0)

        return {
            "cx": cx, "cy": cy,
            "nx": nx, "ny": ny,
            "length": length,
            "distance": dist,
            "confidence": confidence,
            "point_count": len(cluster),
        }

    def _transform_to_world(self, wall: dict) -> dict:
        """Rotate wall centroid and normal from laser frame to world frame."""
        yaw = self._drone_yaw
        cos_y = math.cos(yaw)
        sin_y = math.sin(yaw)

        # Rotate centroid
        wx = cos_y * wall["cx"] - sin_y * wall["cy"] + self._drone_x
        wy = sin_y * wall["cx"] + cos_y * wall["cy"] + self._drone_y

        # Rotate normal
        wnx = cos_y * wall["nx"] - sin_y * wall["ny"]
        wny = sin_y * wall["nx"] + cos_y * wall["ny"]

        wall["cx"] = wx
        wall["cy"] = wy
        wall["nx"] = wnx
        wall["ny"] = wny
        wall["heading"] = self._drone_yaw
        return wall

    def _merge_or_add(self, candidate: dict):
        """Add candidate wall, or merge with existing if nearby."""
        for existing in self._walls:
            dx = existing.centroid_x - candidate["cx"]
            dy = existing.centroid_y - candidate["cy"]
            dist = math.sqrt(dx*dx + dy*dy)
            if dist < MERGE_DISTANCE:
                # Weighted average (higher confidence wins more)
                w1 = existing.confidence
                w2 = candidate["confidence"]
                total = w1 + w2
                existing.centroid_x = (existing.centroid_x*w1 + candidate["cx"]*w2) / total
                existing.centroid_y = (existing.centroid_y*w1 + candidate["cy"]*w2) / total
                existing.normal_x   = (existing.normal_x*w1   + candidate["nx"]*w2) / total
                existing.normal_y   = (existing.normal_y*w1   + candidate["ny"]*w2) / total
                existing.confidence = min(1.0, existing.confidence + candidate["confidence"] * 0.1)
                existing.point_count += candidate["point_count"]
                # Re-normalise normal
                mag = math.sqrt(existing.normal_x**2 + existing.normal_y**2)
                if mag > 0:
                    existing.normal_x /= mag
                    existing.normal_y /= mag
                return

        # New wall
        self._wall_counter += 1
        wall_id = f"wall_{self._wall_counter:02d}"
        self._walls.append(WallRecord(
            wall_id    = wall_id,
            centroid_x = candidate["cx"],
            centroid_y = candidate["cy"],
            normal_x   = candidate["nx"],
            normal_y   = candidate["ny"],
            length     = candidate["length"],
            distance   = candidate["distance"],
            heading    = candidate["heading"],
            confidence = candidate["confidence"],
            point_count= candidate["point_count"],
        ))
        self.get_logger().info(
            f"New wall detected: {wall_id} at "
            f"({candidate['cx']:.2f}, {candidate['cy']:.2f}), "
            f"dist={candidate['distance']:.2f}m, "
            f"confidence={candidate['confidence']:.2f}"
        )

    # ── Main tick ──────────────────────────────────────────────────────────

    def _tick(self):
        # Check scan completion
        if self._scanning and self._scan_start_time is not None:
            elapsed = time.monotonic() - self._scan_start_time
            if elapsed >= self._scan_duration:
                self._scanning = False
                self._scan_complete = True
                self.get_logger().info(
                    f"Wall scan complete. {len(self._walls)} walls identified."
                )
                for w in self._walls:
                    self.get_logger().info(
                        f"  {w.wall_id}: centroid=({w.centroid_x:.2f},{w.centroid_y:.2f}) "
                        f"normal=({w.normal_x:.2f},{w.normal_y:.2f}) "
                        f"length={w.length:.2f}m conf={w.confidence:.2f}"
                    )

        # Publish status
        status = {
            "phase": "SCANNING" if self._scanning
                     else ("DONE" if self._scan_complete else "IDLE"),
            "walls_found": len(self._walls),
            "elapsed":     round(time.monotonic() - self._scan_start_time, 1)
                           if self._scan_start_time else 0,
        }
        s = String(); s.data = json.dumps(status)
        self._pub_status.publish(s)

        # Publish wall map
        wall_list = [asdict(w) for w in self._walls]
        wm = String(); wm.data = json.dumps(wall_list)
        self._pub_wall_map.publish(wm)

        # Publish RViz markers
        self._pub_markers.publish(self._build_markers())

    # ── RViz markers ──────────────────────────────────────────────────────

    def _build_markers(self) -> MarkerArray:
        ma = MarkerArray()

        # Clear old markers first
        clear = Marker()
        clear.action = Marker.DELETEALL
        ma.markers.append(clear)

        COLORS = {
            False: (0.3, 0.8, 1.0),   # unpainted: cyan
            True:  (0.1, 0.9, 0.1),   # painted: green
        }

        for i, wall in enumerate(self._walls):
            # ── Wall plane marker (flat box) ──────────────────────────
            plane = Marker()
            plane.header.frame_id = "map"
            plane.header.stamp    = self.get_clock().now().to_msg()
            plane.ns              = "wall_planes"
            plane.id              = i
            plane.type            = Marker.CUBE
            plane.action          = Marker.ADD
            plane.pose.position.x = wall.centroid_x
            plane.pose.position.y = wall.centroid_y
            plane.pose.position.z = 1.5  # wall height centre
            # Orientation: align with normal
            yaw = math.atan2(wall.normal_y, wall.normal_x)
            plane.pose.orientation.z = math.sin(yaw / 2)
            plane.pose.orientation.w = math.cos(yaw / 2)
            plane.scale.x = 0.08          # thin slab
            plane.scale.y = max(0.5, wall.length)
            plane.scale.z = 3.0           # 3m tall
            r, g, b = COLORS[wall.painted]
            plane.color.r = r; plane.color.g = g; plane.color.b = b
            plane.color.a = 0.4 if not wall.painted else 0.7
            ma.markers.append(plane)

            # ── Normal arrow ──────────────────────────────────────────
            arrow = Marker()
            arrow.header.frame_id = "map"
            arrow.header.stamp    = self.get_clock().now().to_msg()
            arrow.ns              = "wall_normals"
            arrow.id              = i
            arrow.type            = Marker.ARROW
            arrow.action          = Marker.ADD
            start = Point(x=wall.centroid_x, y=wall.centroid_y, z=1.5)
            end   = Point(x=wall.centroid_x - wall.normal_x * 0.8,
                          y=wall.centroid_y - wall.normal_y * 0.8,
                          z=1.5)
            arrow.points = [start, end]
            arrow.scale.x = 0.05; arrow.scale.y = 0.10; arrow.scale.z = 0.10
            arrow.color.r = 1.0; arrow.color.g = 0.5; arrow.color.b = 0.0
            arrow.color.a = 0.9
            ma.markers.append(arrow)

            # ── Wall ID text ──────────────────────────────────────────
            text = Marker()
            text.header.frame_id = "map"
            text.header.stamp    = self.get_clock().now().to_msg()
            text.ns              = "wall_labels"
            text.id              = i
            text.type            = Marker.TEXT_VIEW_FACING
            text.action          = Marker.ADD
            text.pose.position.x = wall.centroid_x
            text.pose.position.y = wall.centroid_y
            text.pose.position.z = 3.4
            text.pose.orientation.w = 1.0
            text.scale.z = 0.35
            text.color.r = 1.0; text.color.g = 1.0; text.color.b = 1.0
            text.color.a = 1.0
            status_str = f" [{wall.color}]" if wall.painted else ""
            text.text = f"{wall.wall_id}{status_str}\n{wall.length:.1f}m | conf={wall.confidence:.2f}"
            ma.markers.append(text)

        return ma

    # ── Public API for other nodes ─────────────────────────────────────────

    def get_walls(self) -> List[WallRecord]:
        return list(self._walls)

    def mark_painted(self, wall_id: str, color: str):
        for w in self._walls:
            if w.wall_id == wall_id:
                w.painted = True
                w.color   = color
                return True
        return False

    def is_scan_complete(self) -> bool:
        return self._scan_complete


def main(args=None):
    rclpy.init(args=args)
    node = WallIdentifierNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
