#!/usr/bin/env python3
"""
paint_task/nodes/visual_spray_painter.py
==========================================
Visual Spray Painter

Receives spray events and renders the painted area as colored
RViz markers ON the wall face itself, simulating visible paint.

As the drone moves along each spray row, this node:
  1. Listens to /spray_trigger (when spray is active)
  2. Listens to /drone_odometry (drone position)
  3. Projects the drone position onto the nearest wall face
  4. Publishes a dense grid of colored cube markers on the wall
     → This creates a visible "painted" region in RViz

The markers use CUBE type at 5cm resolution to simulate
paint coverage. Overlapping markers are deduplicated by grid index.

Topics subscribed:
  /spray_trigger     std_msgs/String (JSON)
  /drone_odometry    geometry_msgs/PoseStamped
  /wall_map          std_msgs/String (JSON)

Topics published:
  /painted_surface   visualization_msgs/MarkerArray  (colored wall tiles)
"""

import json
import math
from typing import Dict, Tuple

import rclpy
from rclpy.node import Node

from geometry_msgs.msg import PoseStamped
from std_msgs.msg import String
from visualization_msgs.msg import Marker, MarkerArray


TILE_SIZE       = 0.08   # metres — paint tile resolution (8cm squares)
WALL_DEPTH      = 0.02   # metres — tile depth (thin slab on wall surface)
SPRAY_RADIUS_M  = 0.25   # spray cone radius at standoff distance

COLOR_RGB = {
    "red":    (0.85, 0.05, 0.05),
    "blue":   (0.05, 0.20, 0.90),
    "green":  (0.05, 0.80, 0.10),
    "white":  (0.95, 0.95, 0.95),
    "yellow": (0.95, 0.85, 0.00),
    "orange": (0.95, 0.45, 0.00),
    "black":  (0.05, 0.05, 0.05),
}


class VisualSprayPainterNode(Node):

    def __init__(self):
        super().__init__("visual_spray_painter")

        # ── State ─────────────────────────────────────────────────────
        self._spraying     = False
        self._current_color = "white"
        self._current_wall  = ""
        self._walls: list  = []

        self._drone_x = 0.0
        self._drone_y = 0.0
        self._drone_z = 0.0

        # painted_tiles: dict of (wall_id, tile_row, tile_col) → (r,g,b)
        self._painted_tiles: Dict[Tuple, Tuple] = {}

        # ── Subscriptions ─────────────────────────────────────────────
        self.create_subscription(String,      "/spray_trigger",   self._spray_cb,  10)
        self.create_subscription(PoseStamped, "/drone_odometry",  self._odom_cb,   10)
        self.create_subscription(String,      "/wall_map",        self._wall_map_cb, 10)

        # ── Publishers ────────────────────────────────────────────────
        self._pub_surface = self.create_publisher(
            MarkerArray, "/painted_surface", 10
        )

        # Publish surface markers at 5 Hz
        self.create_timer(0.2, self._publish_surface)
        # Add paint dots while spraying at 10 Hz
        self.create_timer(0.10, self._paint_tick)

        self.get_logger().info("VisualSprayPainterNode ready.")

    # ── Callbacks ──────────────────────────────────────────────────────────

    def _spray_cb(self, msg: String):
        try:
            data = json.loads(msg.data)
            action = data.get("action", "")
            if action == "start":
                self._spraying      = True
                self._current_color  = data.get("color", "white")
                self._current_wall   = data.get("wall",  "")
                self.get_logger().info(
                    f"Spray ON: color={self._current_color} wall={self._current_wall}"
                )
            elif action == "stop":
                self._spraying = False
                self.get_logger().info("Spray OFF")
        except json.JSONDecodeError:
            pass

    def _odom_cb(self, msg: PoseStamped):
        self._drone_x = msg.pose.position.x
        self._drone_y = msg.pose.position.y
        self._drone_z = msg.pose.position.z

    def _wall_map_cb(self, msg: String):
        try:
            self._walls = json.loads(msg.data)
        except json.JSONDecodeError:
            pass

    # ── Paint tick ─────────────────────────────────────────────────────────

    def _paint_tick(self):
        """When spraying, project drone position onto wall and add paint tiles."""
        if not self._spraying or not self._walls:
            return

        # Find the current wall
        wall = None
        for w in self._walls:
            if w["wall_id"] == self._current_wall:
                wall = w
                break
        if wall is None:
            return

        # Project drone position onto wall face
        # Wall face is at: centroid + offset along normal toward drone
        wx  = wall["centroid_x"]
        wy  = wall["centroid_y"]
        nx  = wall["normal_x"]
        ny  = wall["normal_y"]

        # Point on wall directly in front of drone
        # (project drone pos onto wall plane)
        # Wall plane: nx*(x-wx) + ny*(y-wy) = 0
        # Project drone to nearest point on wall:
        dx = self._drone_x - wx
        dy = self._drone_y - wy
        dot = dx * nx + dy * ny
        proj_x = self._drone_x - dot * nx
        proj_y = self._drone_y - dot * ny
        proj_z = self._drone_z   # same altitude

        # Right vector along wall
        rx = -ny
        ry =  nx

        # Paint a disc of tiles around projection point
        n_tiles = int(SPRAY_RADIUS_M / TILE_SIZE) + 1
        for row_off in range(-n_tiles, n_tiles + 1):
            for col_off in range(-n_tiles, n_tiles + 1):
                # Tile centre
                along_wall = col_off * TILE_SIZE
                up_wall    = row_off * TILE_SIZE

                dist = math.sqrt(along_wall**2 + up_wall**2)
                if dist > SPRAY_RADIUS_M:
                    continue

                tile_x = proj_x + rx * along_wall
                tile_y = proj_y + ry * along_wall
                tile_z = proj_z + up_wall  # NED, add to go up

                # Grid key — discretized position
                key = (
                    self._current_wall,
                    int(round(along_wall / TILE_SIZE)),
                    int(round(-tile_z / TILE_SIZE)),
                )
                rgb = COLOR_RGB.get(self._current_color, (1.0, 1.0, 1.0))
                self._painted_tiles[key] = (
                    tile_x, tile_y, tile_z,
                    rgb[0], rgb[1], rgb[2]
                )

    # ── Marker publishing ──────────────────────────────────────────────────

    def _publish_surface(self):
        if not self._painted_tiles:
            return

        ma = MarkerArray()

        for i, (key, val) in enumerate(self._painted_tiles.items()):
            tx, ty, tz, r, g, b = val
            wall_id = key[0]

            # Find wall normal for marker orientation
            nx, ny = 0.0, 1.0
            for w in self._walls:
                if w["wall_id"] == wall_id:
                    nx = w["normal_x"]
                    ny = w["normal_y"]
                    break

            m = Marker()
            m.header.frame_id = "map"
            m.header.stamp    = self.get_clock().now().to_msg()
            m.ns   = "paint_surface"
            m.id   = i
            m.type = Marker.CUBE
            m.action = Marker.ADD

            # Position on wall face surface
            m.pose.position.x = tx + nx * (WALL_DEPTH / 2)
            m.pose.position.y = ty + ny * (WALL_DEPTH / 2)
            m.pose.position.z = -tz  # NED→RViz Z-up

            # Orientation: face outward along wall normal
            yaw = math.atan2(ny, nx)
            m.pose.orientation.z = math.sin(yaw / 2)
            m.pose.orientation.w = math.cos(yaw / 2)

            # Size: thin tile on wall face
            m.scale.x = WALL_DEPTH
            m.scale.y = TILE_SIZE
            m.scale.z = TILE_SIZE

            # Color
            m.color.r = r
            m.color.g = g
            m.color.b = b
            m.color.a = 0.92

            # Long lifetime so tiles persist
            m.lifetime.sec  = 3600
            m.lifetime.nanosec = 0

            ma.markers.append(m)

        self._pub_surface.publish(ma)
        self.get_logger().debug(
            f"Published {len(ma.markers)} paint tiles."
        )


def main(args=None):
    rclpy.init(args=args)
    node = VisualSprayPainterNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
