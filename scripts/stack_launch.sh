#!/usr/bin/env bash
# =============================================================================
# scripts/stack.sh
# Launches the full Paint Drone simulation stack in separate terminals.
#
# Order:
#   T1: PX4 SITL + Gazebo
#   T2: micro-XRCE-DDS Agent        (after Gazebo world is detected)
#   T3: spawn_walls.sh               (after T2 is up)
#   T4: spawn_drones.sh              (after walls are spawned)
# =============================================================================

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "============================================================"
echo " Paint Drone — Full Stack Launch"
echo "============================================================"

# ── Terminal helper ────────────────────────────────────────────────────
open_terminal() {
    local title="$1"
    local cmd="$2"
    if command -v gnome-terminal &>/dev/null; then
        gnome-terminal --title="$title" -- bash -c "$cmd; exec bash"
    elif command -v xterm &>/dev/null; then
        xterm -title "$title" -e bash -c "$cmd; exec bash" &
    elif command -v konsole &>/dev/null; then
        konsole --title "$title" -e bash -c "$cmd; exec bash" &
    elif command -v xfce4-terminal &>/dev/null; then
        xfce4-terminal --title="$title" -e "bash -c '$cmd; exec bash'" &
    else
        echo "[WARN] No terminal emulator found."
        echo "       Run manually: $cmd"
    fi
}

# ── T1: PX4 SITL + Gazebo ─────────────────────────────────────────────
echo "[1/4] Opening T1: PX4 SITL + Gazebo..."
open_terminal "T1: PX4 SITL" "bash ~/paint_drone_complete/scripts/run_sitl.sh"

# Wait until Gazebo world is up
echo "[...] Waiting for Gazebo world..."
for i in $(seq 1 120); do
    sleep 1
    if gz topic -l 2>/dev/null | grep -q "/world/"; then
        echo "[OK]  Gazebo world detected (${i}s)"
        break
    fi
    (( i % 10 == 0 )) && echo "      Still waiting... (${i}s)"
done

# Extra settle time so drone spawns before walls
echo "[...] Waiting 8s for drone to fully spawn..."
sleep 8

# ── T2: micro-XRCE-DDS Agent ──────────────────────────────────────────
echo "[2/4] Opening T2: micro-XRCE-DDS Agent..."
open_terminal "T2: XRCE Agent" "bash ~/paint_drone_complete/scripts/run_xrce_agent.sh"

# Wait for agent to connect (time sync converged)
echo "[...] Waiting 5s for XRCE agent to connect..."
sleep 5

# ── T3: Spawn walls ───────────────────────────────────────────────────
echo "[3/4] Opening T3: Spawn walls..."
open_terminal "T3: Spawn Walls" \
    "source ~/.bashrc && bash ~/paint_drone_complete/scripts/spawn_walls.sh"

# Wait for walls to spawn
echo "[...] Waiting 5s for walls to spawn..."
sleep 5

# ── T4: Spawn drone models ────────────────────────────────────────────
echo "[4/4] Opening T4: Spawn drone models..."
open_terminal "T4: Spawn Drones" \
    "source ~/.bashrc && bash ~/paint_drone_complete/scripts/spawn_drones.sh"

echo ""
echo "============================================================"
echo " Stack launched."
echo ""
echo " Next — open these manually when ready:"
echo "   ros2 launch paint_drone_bringup sim.launch.py"
echo "   ros2 launch paint_task paint_task.launch.py"
echo "   ros2 run paint_task task_ui"
echo "============================================================"