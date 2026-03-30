#!/usr/bin/env python3
"""
paint_drone_vision/wall_detector.py
=====================================
Wall Detector Node — detects walls using a 2D laser scan (Hokuyo / lidar).

MVP approach (no deep learning, no pointcloud):
  - Subscribe to /scan (sensor_msgs/LaserScan)
  - Find the closest obstacle in the forward arc (±30 degrees)
  - Compute distance and bearing to that obstacle
  - Publish a JSON string on /wall_info for mission_manager

Why LaserScan for MVP?
  - Zero ML dependency
  - Reliable in Gazebo simulation
  - Directly gives metric distance
  - Easy to tune with min/max range thresholds

Future upgrades (post-MVP):
  - Use depth camera pointcloud + RANSAC plane fitting
  - Semantic segmentation to distinguish wall vs floor vs other obstacles
  - SLAM map to track multiple wall surfaces

Topics subscribed:
  /scan   sensor_msgs/LaserScan   (Gazebo Hokuyo plugin)

Topics published:
  /wall_info   std_msgs/String   (JSON: distance, angle_deg, detected)
  /wall_viz    std_msgs/String   (human-readable debug string)
"""

import json
import math

import rclpy
from rclpy.node import Node

from sensor_msgs.msg import LaserScan
from std_msgs.msg import String


class WallDetectorNode(Node):

    def __init__(self):
        super().__init__("wall_detector")

        # ---------- Parameters ----------
        self.declare_parameter("forward_arc_deg", 30.0)   # half-angle of detection cone
        self.declare_parameter("min_range", 0.3)           # ignore readings closer than this
        self.declare_parameter("max_range", 15.0)          # ignore readings farther than this
        self.declare_parameter("publish_rate_hz", 10.0)

        self._arc_half = math.radians(
            self.get_parameter("forward_arc_deg").value
        )
        self._min_range = self.get_parameter("min_range").value
        self._max_range = self.get_parameter("max_range").value

        # ---------- State ----------
        self._latest_scan: LaserScan | None = None

        # ---------- Subscriber ----------
        self.create_subscription(LaserScan, "/scan", self._scan_callback, 10)

        # ---------- Publishers ----------
        self._pub_wall_info = self.create_publisher(String, "/wall_info", 10)
        self._pub_viz = self.create_publisher(String, "/wall_viz", 10)

        # ---------- Timer ----------
        rate = self.get_parameter("publish_rate_hz").value
        self._timer = self.create_timer(1.0 / rate, self._process_and_publish)

        self.get_logger().info("WallDetectorNode ready — listening on /scan")

    # ------------------------------------------------------------------
    # Callbacks
    # ------------------------------------------------------------------

    def _scan_callback(self, msg: LaserScan):
        """Cache the latest laser scan."""
        self._latest_scan = msg

    # ------------------------------------------------------------------
    # Processing
    # ------------------------------------------------------------------

    def _process_and_publish(self):
        """Analyse latest scan and publish wall_info."""
        result = self._detect_wall()

        # Publish structured JSON for mission_manager
        info_msg = String()
        info_msg.data = json.dumps(result)
        self._pub_wall_info.publish(info_msg)

        # Publish human-readable debug string
        viz_msg = String()
        if result["detected"]:
            viz_msg.data = (
                f"WALL DETECTED | dist={result['distance']:.2f}m | "
                f"angle={result['angle_deg']:.1f}° | "
                f"bearing={result['bearing_deg']:.1f}°"
            )
        else:
            viz_msg.data = "No wall detected in forward arc"
        self._pub_viz.publish(viz_msg)

    def _detect_wall(self) -> dict:
        """
        Analyse the forward arc of the laser scan.

        Returns a dict:
          detected    : bool   — True if a wall is within range
          distance    : float  — metres to closest point in arc
          angle_deg   : float  — angle of closest point relative to drone heading
                                  (0 = straight ahead, positive = right)
          bearing_deg : float  — absolute bearing in scan frame
          confidence  : float  — simple 0-1 score (fraction of arc rays that hit)
        """
        NO_WALL = {
            "detected": False,
            "distance": float("inf"),
            "angle_deg": 0.0,
            "bearing_deg": 0.0,
            "confidence": 0.0,
        }

        if self._latest_scan is None:
            return NO_WALL

        scan = self._latest_scan
        angle_min = scan.angle_min
        angle_inc = scan.angle_increment
        ranges = scan.ranges

        # --- Find rays in the forward arc ---
        # "Forward" = angle 0 in the laser frame.
        # We collect all valid readings within ±arc_half radians.

        candidates = []   # list of (distance, angle_rad)
        hit_count = 0
        total_arc_rays = 0

        for i, r in enumerate(ranges):
            ray_angle = angle_min + i * angle_inc

            # Only consider forward arc
            if abs(ray_angle) > self._arc_half:
                continue

            total_arc_rays += 1

            # Filter invalid readings
            if math.isnan(r) or math.isinf(r):
                continue
            if r < self._min_range or r > self._max_range:
                continue

            hit_count += 1
            candidates.append((r, ray_angle))

        if not candidates:
            return NO_WALL

        # Closest point in arc
        closest_dist, closest_angle = min(candidates, key=lambda x: x[0])

        confidence = hit_count / max(total_arc_rays, 1)

        return {
            "detected": True,
            "distance": round(closest_dist, 3),
            "angle_deg": round(math.degrees(closest_angle), 2),
            "bearing_deg": round(math.degrees(closest_angle), 2),
            "confidence": round(confidence, 3),
            "hit_count": hit_count,
            "arc_rays": total_arc_rays,
        }


def main(args=None):
    rclpy.init(args=args)
    node = WallDetectorNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
