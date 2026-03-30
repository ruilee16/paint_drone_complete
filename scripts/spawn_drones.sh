#!/usr/bin/env bash
# =============================================================================
# scripts/spawn_drones.sh
# Spawns Model A and Model B into Gazebo by copying SDFs into
# PX4's models directory (which Gazebo can always access).
# =============================================================================

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WS_DIR="$(dirname "$SCRIPT_DIR")"
PX4_DIR="${PX4_DIR:-$HOME/PX4-Autopilot}"

SRC_A="$WS_DIR/src/paint_drone_gazebo/models/model_A_commercial/model.sdf"
SRC_B="$WS_DIR/src/paint_drone_gazebo/models/model_B_academic/model.sdf"

# PX4's gz models dir — Gazebo always has access here
PX4_MODELS="$PX4_DIR/Tools/simulation/gz/models"

SPAWN="${1:-both}"  # A, B, or both

echo "============================================================"
echo " Paint Drone — Spawning Drone Models"
echo "============================================================"

if ! command -v gz &>/dev/null; then
    echo "[ERROR] 'gz' not found."
    exit 1
fi

# Detect world
WORLD="default"
if ! gz topic -l 2>/dev/null | grep -q "/world/${WORLD}/"; then
    DETECTED=$(gz topic -l 2>/dev/null | grep "^/world/" \
               | sed 's|/world/||;s|/.*||' | grep -v "^$" | head -1)
    [ -n "$DETECTED" ] && WORLD="$DETECTED"
fi
echo "[INFO] World: $WORLD"
SERVICE="/world/${WORLD}/create"

spawn_model() {
    local label="$1"
    local src_sdf="$2"
    local model_name="$3"
    local dest_dir="$PX4_MODELS/$model_name"

    if [ ! -f "$src_sdf" ]; then
        echo "[ERROR] SDF not found: $src_sdf"
        return 1
    fi

    # Copy SDF into PX4's models directory so Gazebo can find it
    mkdir -p "$dest_dir"
    cp "$src_sdf" "$dest_dir/model.sdf"

    echo "[INFO] Spawning $label..."
    RESULT=$(gz service \
        -s "$SERVICE" \
        --reqtype gz.msgs.EntityFactory \
        --reptype gz.msgs.Boolean \
        --timeout 5000 \
        --req "sdf_filename: \"${dest_dir}/model.sdf\", name: \"${model_name}\"" \
        2>&1)

    if echo "$RESULT" | grep -q "data: true"; then
        echo "[OK]  $label spawned as '$model_name'"
    else
        echo "[FAIL] $label: $RESULT" | head -c 200
    fi
}

if [ "$SPAWN" = "A" ] || [ "$SPAWN" = "both" ]; then
    spawn_model "Model A (Commercial Hexarotor)" "$SRC_A" "commercial_spray_drone"
fi

if [ "$SPAWN" = "B" ] || [ "$SPAWN" = "both" ]; then
    spawn_model "Model B (Academic PTU Quad)"    "$SRC_B" "academic_ptu_spray_drone"
fi

echo ""
echo "[INFO] Done."