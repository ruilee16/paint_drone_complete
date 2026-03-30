#!/usr/bin/env bash
# =============================================================================
# scripts/run_sitl.sh
#
# 1. Merges our paint walls into PX4's default world SDF
# 2. Opens Terminal A: PX4 SITL + Gazebo with the merged world
# 3. Once Gazebo is up: spawns walls + opens QGroundControl
# =============================================================================

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WS_DIR="$(dirname "$SCRIPT_DIR")"
PX4_DIR="${PX4_DIR:-$HOME/PX4-Autopilot}"
QGC_APPIMAGE="${QGC_APPIMAGE:-$HOME/QGC/QGroundControl-x86_64.AppImage}"
PX4_MODEL="gz_x500"

echo "============================================================"
echo " Paint Drone — PX4 SITL + Gazebo Harmonic"
echo " PX4   : $PX4_DIR"
echo " Model : $PX4_MODEL"
echo "============================================================"

# ── Validate ───────────────────────────────────────────────────────────
if [ ! -d "$PX4_DIR" ]; then
    echo "[ERROR] PX4-Autopilot not found at $PX4_DIR"
    exit 1
fi

# ── Source ROS 2 Jazzy ─────────────────────────────────────────────────
if [ -f "/opt/ros/jazzy/setup.bash" ]; then
    source /opt/ros/jazzy/setup.bash
fi

# ── Find PX4's gz worlds directory ────────────────────────────────────
PX4_GZ_WORLDS="$PX4_DIR/Tools/simulation/gz/worlds"
if [ ! -d "$PX4_GZ_WORLDS" ]; then
    echo "[ERROR] PX4 gz worlds not found: $PX4_GZ_WORLDS"
    echo "        Build PX4 first: cd $PX4_DIR && make px4_sitl gz_x500"
    exit 1
fi

# ── Merge: PX4 default world + our walls → paint_wall.sdf ─────────────
INSTALLED_WORLD="$WS_DIR/install/paint_drone_gazebo/share/paint_drone_gazebo/worlds/paint_wall.world"
if [ ! -f "$INSTALLED_WORLD" ]; then
    INSTALLED_WORLD="$WS_DIR/src/paint_drone_gazebo/worlds/paint_wall.world"
fi
if [ ! -f "$INSTALLED_WORLD" ]; then
    echo "[ERROR] paint_wall.world not found. Run: colcon build --symlink-install"
    exit 1
fi

PX4_DEFAULT_WORLD=""
for candidate in \
    "$PX4_GZ_WORLDS/default.sdf" \
    "$PX4_GZ_WORLDS/baylands.sdf" \
    $(ls "$PX4_GZ_WORLDS"/*.sdf 2>/dev/null | head -1); do
    if [ -f "$candidate" ]; then
        PX4_DEFAULT_WORLD="$candidate"
        break
    fi
done

MERGED_WORLD="$PX4_GZ_WORLDS/paint_wall.sdf"

if [ -n "$PX4_DEFAULT_WORLD" ]; then
    echo "[INFO] Base world  : $PX4_DEFAULT_WORLD"
    echo "[INFO] Our walls   : $INSTALLED_WORLD"

    python3 - "$PX4_DEFAULT_WORLD" "$INSTALLED_WORLD" "$MERGED_WORLD" << 'PYEOF'
import sys, re
base_path, our_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
with open(base_path) as f: base = f.read()
with open(our_path) as f:  our  = f.read()

existing = set(re.findall(r'<model name="([^"]+)"', base))
print(f"[INFO] Existing models in base world: {existing}")

all_models = re.findall(r'<model\b.*?</model>', our, flags=re.DOTALL)
to_inject = []
for m in all_models:
    hit = re.search(r'<model name="([^"]+)"', m)
    if not hit:
        continue
    name = hit.group(1)
    if name in existing:
        print(f"[INFO] Skipping '{name}' — already in base world")
    else:
        to_inject.append((name, m))

print(f"[INFO] Injecting {len(to_inject)} models: {[n for n,_ in to_inject]}")

for name in ['wall_north','wall_south','wall_east','wall_west','gsu_body','spawn_marker']:
    base = re.sub(rf'\s*<model name="{name}">.*?</model>', '', base, flags=re.DOTALL)

insert = '\n    <!-- PAINT DRONE WALLS -->\n'
insert += '\n'.join('    ' + m.strip() for _, m in to_inject) + '\n'
merged = base.replace('</world>', insert + '  </world>', 1) if '</world>' in base else base + insert

with open(out_path, 'w') as f:
    f.write(merged)
print(f"[INFO] Merged world → {out_path}")
PYEOF

else
    echo "[WARN] No PX4 default world found — using our world directly"
    cp "$INSTALLED_WORLD" "$MERGED_WORLD"
fi

if [ ! -f "$MERGED_WORLD" ]; then
    echo "[ERROR] Failed to create paint_wall.sdf"
    exit 1
fi
echo "[INFO] Merged world : $MERGED_WORLD"

# ── Set Gazebo resource path ───────────────────────────────────────────
export GZ_SIM_RESOURCE_PATH="\
$PX4_DIR/Tools/simulation/gz/models:\
$PX4_GZ_WORLDS:\
$WS_DIR/src/paint_drone_gazebo/models:\
${GZ_SIM_RESOURCE_PATH:-}"

# ── Build PX4 if needed ────────────────────────────────────────────────
if [ ! -f "$PX4_DIR/build/px4_sitl_default/bin/px4" ]; then
    echo "[INFO] Building PX4 SITL (first time, ~5 minutes)..."
    cd "$PX4_DIR"
    make px4_sitl "$PX4_MODEL"
fi

# ── Terminal helper ────────────────────────────────────────────────────
open_terminal() {
    local title="$1" cmd="$2"
    if   command -v gnome-terminal &>/dev/null; then
        gnome-terminal --title="$title" -- bash -c "$cmd; exec bash"
    elif command -v xterm &>/dev/null; then
        xterm -title "$title" -e bash -c "$cmd; exec bash" &
    elif command -v konsole &>/dev/null; then
        konsole --title "$title" -e bash -c "$cmd; exec bash" &
    elif command -v xfce4-terminal &>/dev/null; then
        xfce4-terminal --title="$title" -e "bash -c '$cmd; exec bash'" &
    else
        echo "[WARN] No terminal emulator found. Run manually:"
        echo "       $cmd"
    fi
}

# ── Step 1: Open Terminal A — PX4 SITL + Gazebo ───────────────────────
echo ""
echo "[INFO] Opening Terminal A: PX4 SITL + Gazebo (paint_wall world)..."

PX4_CMD="\
source /opt/ros/jazzy/setup.bash 2>/dev/null; \
export GZ_SIM_RESOURCE_PATH='$GZ_SIM_RESOURCE_PATH'; \
cd '$PX4_DIR' && \
echo '=== PX4 SITL + Gazebo ===' && \
make px4_sitl $PX4_MODEL"

open_terminal "PX4 SITL" "$PX4_CMD"

# ── Step 2: Wait for Gazebo, spawn walls, open QGC ────────────────────
echo "[INFO] Waiting for Gazebo world to start..."
QGC_LAUNCHED=false
WALLS_SPAWNED=false

for i in $(seq 1 120); do
    sleep 1

    if gz topic -l 2>/dev/null | grep -q "/world/"; then

        # Open QGC once
        if [ "$QGC_LAUNCHED" = "false" ]; then
            echo "[INFO] Gazebo world up (${i}s)."
            if [ -f "$QGC_APPIMAGE" ]; then
                echo "[INFO] Opening Terminal B: QGroundControl..."
                open_terminal "QGroundControl" "'$QGC_APPIMAGE'"
            else
                echo "[WARN] QGroundControl not found at: $QGC_APPIMAGE"
            fi
            QGC_LAUNCHED=true
        fi

        # Spawn walls once — wait 8s after Gazebo detected so drone spawns first
        if [ "$WALLS_SPAWNED" = "false" ] && [ "$i" -ge 8 ]; then
            echo "[INFO] Spawning paint walls..."
            bash "$SCRIPT_DIR/spawn_walls.sh"
            WALLS_SPAWNED=true

            echo ""
            echo "============================================================"
            echo " Simulation running — walls + drone loaded."
            echo " Next steps (each in a new terminal):"
            echo "   bash scripts/run_xrce_agent.sh"
            echo "   ros2 launch paint_drone_bringup sim.launch.py"
            echo "   ros2 launch paint_task paint_task.launch.py"
            echo "   ros2 run paint_task task_ui"
            echo "============================================================"
            break
        fi
    fi

    (( i % 10 == 0 )) && echo "[INFO] Still waiting... (${i}s)"
done