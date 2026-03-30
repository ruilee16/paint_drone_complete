#!/usr/bin/env python3
"""
paint_task/nodes/task_ui.py
=============================
Interactive CLI for the paint task.

Subscribes to /wall_map and /task_state, prints live status,
and lets the user interactively select colors per wall.

Usage:
  ros2 run paint_task task_ui
  
Then follow the on-screen prompts.
"""

import json
import math
import sys
import threading
import time

import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from std_srvs.srv import Trigger


# ANSI color codes
RESET  = "\033[0m"
BOLD   = "\033[1m"
RED    = "\033[91m"
GREEN  = "\033[92m"
YELLOW = "\033[93m"
BLUE   = "\033[94m"
CYAN   = "\033[96m"
WHITE  = "\033[97m"
GREY   = "\033[90m"

VALID_COLORS = ["red", "blue", "green", "white", "yellow", "orange", "black"]

COLOR_ANSI = {
    "red":    "\033[91m",
    "blue":   "\033[94m",
    "green":  "\033[92m",
    "white":  "\033[97m",
    "yellow": "\033[93m",
    "orange": "\033[38;5;214m",
    "black":  "\033[90m",
}


class TaskUINode(Node):

    def __init__(self):
        super().__init__("task_ui")

        self._walls:      list = []
        self._task_state: dict = {}
        self._state_name        = "IDLE"

        self.create_subscription(String, "/wall_map",    self._wall_map_cb,   10)
        self.create_subscription(String, "/task_state",  self._task_state_cb, 10)

        self._pub_color = self.create_publisher(String, "/paint_color_selection", 10)

        self._start_client = self.create_client(Trigger, "/start_paint_task")

        # Run the UI in a background thread so ROS 2 can keep spinning
        self._ui_thread = threading.Thread(target=self._run_ui, daemon=True)
        self._ui_thread.start()

    def _wall_map_cb(self, msg: String):
        try:
            self._walls = json.loads(msg.data)
        except Exception:
            pass

    def _task_state_cb(self, msg: String):
        try:
            self._task_state = json.loads(msg.data)
            self._state_name = self._task_state.get("state", "IDLE")
        except Exception:
            pass

    # ── UI logic ───────────────────────────────────────────────────────────

    def _run_ui(self):
        time.sleep(2.0)  # wait for ROS 2 to connect
        self._print_banner()

        while rclpy.ok():
            try:
                self._main_menu()
            except KeyboardInterrupt:
                print(f"\n{YELLOW}Interrupted. Exiting UI.{RESET}")
                break
            except EOFError:
                break

    def _print_banner(self):
        print(f"""
{CYAN}{BOLD}╔══════════════════════════════════════════════════════╗
║          PAINT DRONE — TASK CONTROL INTERFACE        ║
║          Simulation-First Autonomous Paint System    ║
╚══════════════════════════════════════════════════════╝{RESET}
""")

    def _main_menu(self):
        print(f"\n{BOLD}Current state: {YELLOW}{self._state_name}{RESET}")
        print(f"  [1] Start task (takeoff + wall scan)")
        print(f"  [2] View discovered walls")
        print(f"  [3] Select colors and begin painting")
        print(f"  [4] Live status")
        print(f"  [q] Quit")

        choice = input(f"\n{CYAN}Choice: {RESET}").strip().lower()

        if choice == "1":
            self._do_start()
        elif choice == "2":
            self._show_walls()
        elif choice == "3":
            self._do_color_selection()
        elif choice == "4":
            self._show_live_status()
        elif choice == "q":
            sys.exit(0)
        else:
            print(f"{RED}Unknown choice.{RESET}")

    def _do_start(self):
        if not self._start_client.wait_for_service(timeout_sec=2.0):
            print(f"{RED}Service /start_paint_task not available.{RESET}")
            return
        future = self._start_client.call_async(Trigger.Request())
        # Wait for future in a thread-safe way — don't use
        # rclpy.spin_until_future_complete() here because the
        # node is already being spun by the main thread.
        import time
        timeout = 5.0
        start = time.monotonic()
        while not future.done():
            if time.monotonic() - start > timeout:
                print(f"{RED}Service call timed out.{RESET}")
                return
            time.sleep(0.05)
        r = future.result()
        if r is not None:
            if r.success:
                print(f"{GREEN}Task started: {r.message}{RESET}")
            else:
                print(f"{RED}Task start rejected: {r.message}{RESET}")
        else:
            print(f"{RED}Service call failed.{RESET}")

    def _show_walls(self):
        if not self._walls:
            print(f"{YELLOW}No walls discovered yet. "
                  f"Run the task first (option 1).{RESET}")
            return

        print(f"\n{BOLD}{'='*60}")
        print(f"  DISCOVERED WALLS ({len(self._walls)} total)")
        print(f"{'='*60}{RESET}")
        for w in self._walls:
            painted_str = ""
            if w.get("painted"):
                c = w.get("color", "?")
                painted_str = (f"  {COLOR_ANSI.get(c,'')}"
                               f"[PAINTED: {c}]{RESET}")
            print(
                f"  {BOLD}{w['wall_id']}{RESET}"
                f"  centroid=({w['centroid_x']:+.1f}, {w['centroid_y']:+.1f})"
                f"  length={w['length']:.1f}m"
                f"  conf={w['confidence']:.2f}"
                f"{painted_str}"
            )
        print(f"{BOLD}{'='*60}{RESET}")

    def _do_color_selection(self):
        if self._state_name != "AWAITING_SELECTION":
            print(
                f"{YELLOW}Drone is in state '{self._state_name}', "
                f"not AWAITING_SELECTION.\n"
                f"Wait for the wall scan to complete before selecting colors.{RESET}"
            )
            return

        if not self._walls:
            print(f"{RED}No walls available to paint.{RESET}")
            return

        self._show_walls()

        print(f"\n{BOLD}Available colors:{RESET}")
        for c in VALID_COLORS:
            swatch = f"{COLOR_ANSI.get(c,'')}██{RESET}"
            print(f"  {swatch}  {c}")

        print(f"\n{BOLD}Color selection options:{RESET}")
        print(f"  • Enter a color for ALL walls:   {CYAN}all=red{RESET}")
        print(f"  • Enter per-wall:                {CYAN}wall_01=red,wall_02=blue{RESET}")
        print(f"  • Mix:                           {CYAN}all=white,wall_01=red{RESET}")
        print(f"  • Skip a wall:                   omit it from the list")

        raw = input(f"\n{CYAN}Color selection: {RESET}").strip()
        if not raw:
            print(f"{YELLOW}No selection made.{RESET}")
            return

        # Parse "all=red,wall_01=blue" → dict
        selection = {}
        for part in raw.split(","):
            part = part.strip()
            if "=" not in part:
                print(f"{RED}Bad format: '{part}'. Use key=value.{RESET}")
                return
            k, v = part.split("=", 1)
            k = k.strip().lower()
            v = v.strip().lower()
            if v not in VALID_COLORS:
                print(f"{RED}Unknown color '{v}'. Valid: {VALID_COLORS}{RESET}")
                return
            selection[k] = v

        # Preview
        print(f"\n{BOLD}Preview:{RESET}")
        for wall in self._walls:
            wid = wall["wall_id"]
            color = selection.get(wid) or selection.get("all", "(skip)")
            c_str = f"{COLOR_ANSI.get(color,'')}██ {color}{RESET}" if color != "(skip)" else f"{GREY}(skip){RESET}"
            print(f"  {wid}: {c_str}")

        confirm = input(f"\n{CYAN}Confirm and start painting? [y/N]: {RESET}").strip().lower()
        if confirm != "y":
            print(f"{YELLOW}Cancelled.{RESET}")
            return

        # Publish
        msg = String()
        msg.data = json.dumps(selection)
        self._pub_color.publish(msg)
        print(f"{GREEN}Color selection sent. Drone will begin painting.{RESET}")

    def _show_live_status(self):
        print(f"\n{BOLD}Live status (press Enter to exit):{RESET}")
        try:
            while True:
                s = self._task_state
                pos = s.get("drone_pos", [0,0,0])
                row = s.get("spray_row", 0)
                rows = s.get("spray_rows", 0)
                job  = s.get("current_job") or "-"
                color= s.get("current_color") or "-"
                spray= "ON" if s.get("spray_active") else "off"

                spray_str = (f"{GREEN}{spray}{RESET}"
                             if s.get("spray_active")
                             else f"{GREY}{spray}{RESET}")
                row_bar = ""
                if rows > 0:
                    done = int(20 * row / rows)
                    row_bar = f"[{'█'*done}{'░'*(20-done)}] {row}/{rows}"

                print(
                    f"\r  {YELLOW}{self._state_name:<22}{RESET} "
                    f"pos=({pos[0]:+5.1f},{pos[1]:+5.1f},{pos[2]:+5.1f})  "
                    f"wall={job:<10} color={color:<8}  "
                    f"spray={spray_str}  "
                    f"rows={row_bar}",
                    end="", flush=True
                )

                if sys.stdin in __import__("select").select([sys.stdin], [], [], 0)[0]:
                    sys.stdin.readline()
                    break
                time.sleep(0.25)
        except KeyboardInterrupt:
            pass
        print()


def main(args=None):
    rclpy.init(args=args)
    node = TaskUINode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()