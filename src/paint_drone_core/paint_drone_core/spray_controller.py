#!/usr/bin/env python3
"""
paint_drone_core/spray_controller.py
======================================
Spray Controller Node — virtual spray simulation.

In the MVP this node:
  1. Listens for spray trigger commands from mission_manager
  2. Logs spray events with full metadata
  3. Publishes SprayEvent messages (for recording/replay/analysis)
  4. Publishes a heartbeat on /spray_active (Bool) during active spray

In a real system, this node would also:
  - Publish a PWM command to a hardware bridge (ESP32 via UART/MQTT)
  - Monitor valve feedback
  - Handle pressure / flow errors

Subscriptions:
  /spray_trigger   std_msgs/String  (JSON payload from mission_manager)

Publications:
  /spray_events    paint_drone_msgs/SprayEvent
  /spray_active    std_msgs/Bool
"""

import json
import time

import rclpy
from rclpy.node import Node

from std_msgs.msg import String, Bool

from paint_drone_msgs.msg import SprayEvent


class SprayControllerNode(Node):

    def __init__(self):
        super().__init__("spray_controller")

        # ---------- Parameters ----------
        self.declare_parameter("default_duration", 3.0)
        self.declare_parameter("simulate_hardware_delay", 0.1)

        self._default_duration = self.get_parameter("default_duration").value
        self._hw_delay = self.get_parameter("simulate_hardware_delay").value

        # ---------- State ----------
        self._spraying = False
        self._spray_start: float = 0.0
        self._current_event: dict = {}

        # ---------- Subscriptions ----------
        self.create_subscription(String, "/spray_trigger", self._trigger_callback, 10)

        # ---------- Publications ----------
        self._pub_events = self.create_publisher(SprayEvent, "/spray_events", 10)
        self._pub_active = self.create_publisher(Bool, "/spray_active", 10)

        # Heartbeat timer — publishes /spray_active at 2 Hz
        self._hb_timer = self.create_timer(0.5, self._heartbeat)

        self.get_logger().info("SprayControllerNode ready.")

    # ------------------------------------------------------------------
    # Callbacks
    # ------------------------------------------------------------------

    def _trigger_callback(self, msg: String):
        try:
            payload = json.loads(msg.data)
        except json.JSONDecodeError:
            self.get_logger().error(f"Bad spray trigger JSON: {msg.data}")
            return

        action = payload.get("action", "")

        if action == "start":
            self._start_spray(payload)
        elif action == "stop":
            self._stop_spray()
        else:
            self.get_logger().warn(f"Unknown spray action: '{action}'")

    # ------------------------------------------------------------------
    # Spray control
    # ------------------------------------------------------------------

    def _start_spray(self, payload: dict):
        if self._spraying:
            self.get_logger().warn("Start spray requested but already spraying — ignoring.")
            return

        self._spraying = True
        self._spray_start = time.monotonic()
        self._current_event = payload

        wall = payload.get("wall", "unknown")
        color = payload.get("color", "default")
        duration = payload.get("duration", self._default_duration)

        self.get_logger().info(
            f"[SPRAY START] wall={wall}  color={color}  "
            f"duration={duration}s  "
            f"pos=({payload.get('pos_x', 0):.2f}, "
            f"{payload.get('pos_y', 0):.2f}, "
            f"{payload.get('pos_z', 0):.2f})"
        )

        # Simulate hardware command (would be UART/MQTT to ESP32 in real system)
        if self._hw_delay > 0:
            # In a real system: send valve OPEN command here
            self.get_logger().debug(
                f"[SIM] Hardware spray valve OPEN (simulated delay {self._hw_delay}s)"
            )

    def _stop_spray(self):
        if not self._spraying:
            return

        elapsed = time.monotonic() - self._spray_start
        self._spraying = False

        # Publish SprayEvent record
        event = SprayEvent()
        event.header.stamp = self.get_clock().now().to_msg()
        event.header.frame_id = "map"
        event.wall_id = self._current_event.get("wall", "unknown")
        event.pos_x = float(self._current_event.get("pos_x", 0.0))
        event.pos_y = float(self._current_event.get("pos_y", 0.0))
        event.pos_z = float(self._current_event.get("pos_z", 0.0))
        event.duration_sec = elapsed
        event.success = True
        event.notes = f"color={self._current_event.get('color', 'default')}"

        self._pub_events.publish(event)

        self.get_logger().info(
            f"[SPRAY STOP]  wall={event.wall_id}  "
            f"duration={elapsed:.2f}s  success={event.success}"
        )

        # Log a prominent summary line (useful in the terminal during demos)
        self.get_logger().info(
            "=" * 55 + "\n"
            f"  VIRTUAL SPRAY COMPLETE\n"
            f"  Wall   : {event.wall_id}\n"
            f"  Color  : {self._current_event.get('color', 'default')}\n"
            f"  Duration: {elapsed:.2f} s\n"
            f"  Position: ({event.pos_x:.2f}, {event.pos_y:.2f}, {event.pos_z:.2f})\n"
            + "=" * 55
        )

        # Simulate hardware command
        self.get_logger().debug("[SIM] Hardware spray valve CLOSE")

    def _heartbeat(self):
        """Publish spray active status at 2 Hz."""
        msg = Bool()
        msg.data = self._spraying
        self._pub_active.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    node = SprayControllerNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()
