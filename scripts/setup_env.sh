#!/usr/bin/env bash
# =============================================================================
# scripts/setup_env.sh
# Paint Drone — Environment Setup
#
# Target stack:
#   OS      : Ubuntu 24.04 LTS (Noble)
#   ROS 2   : Jazzy Jalisco
#   Gazebo  : Harmonic (gz-sim 8)   ← replaces Gazebo Classic on Jazzy
#   PX4     : v1.15+                ← first PX4 release with Gazebo Harmonic
#   Python  : 3.12
#
# Checks every dependency before touching anything.
# Safe to re-run — only installs what is actually missing.
#
# Run from the workspace root:
#   cd ~/paint_drone_complete
#   bash scripts/setup_env.sh
# =============================================================================

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WS_DIR="$(dirname "$SCRIPT_DIR")"

# ── Colour helpers ────────────────────────────────────────────────────────────
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
RED="\033[0;31m"
CYAN="\033[0;36m"
BOLD="\033[1m"
RESET="\033[0m"

ok()   { echo -e "  ${GREEN}[OK]${RESET}   $*"; }
skip() { echo -e "  ${YELLOW}[SKIP]${RESET} $*"; }
info() { echo -e "  ${CYAN}[....] $*${RESET}"; }
warn() { echo -e "  ${YELLOW}[WARN]${RESET} $*"; }
fail() { echo -e "  ${RED}[FAIL]${RESET} $*"; SETUP_ERRORS+=("$*"); }

SETUP_ERRORS=()

echo ""
echo -e "${BOLD}============================================================${RESET}"
echo -e "${BOLD} Paint Drone — Environment Setup${RESET}"
echo -e "  Workspace   : $WS_DIR"
echo -e "  Target ROS  : Jazzy Jalisco"
echo -e "  Target OS   : Ubuntu 24.04 (Noble)"
echo -e "  Target Sim  : Gazebo Harmonic (gz-sim 8)"
echo -e "${BOLD}============================================================${RESET}"
echo ""

# ─────────────────────────────────────────────────────────────────────────────
# Utility functions
# ─────────────────────────────────────────────────────────────────────────────

apt_installed() {
    dpkg-query -W -f='${Status}' "$1" 2>/dev/null | grep -q "install ok installed"
}

python_pkg_ok() {
    python3 -c "import $1" 2>/dev/null
}

cmd_exists() {
    command -v "$1" &>/dev/null
}

# ─────────────────────────────────────────────────────────────────────────────
# Pre-flight: confirm Ubuntu 24.04
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[0/6] OS check${RESET}"

UBUNTU_VER=$(lsb_release -rs 2>/dev/null || echo "unknown")
UBUNTU_CODENAME=$(lsb_release -cs 2>/dev/null || echo "unknown")

if [ "$UBUNTU_CODENAME" = "noble" ]; then
    ok "Ubuntu 24.04 Noble  (required for ROS 2 Jazzy)"
elif [ "$UBUNTU_CODENAME" = "jammy" ]; then
    warn "Ubuntu 22.04 Jammy detected."
    warn "ROS 2 Jazzy requires Ubuntu 24.04. This script targets Jazzy."
    warn "You have two options:"
    warn "  1. Upgrade to Ubuntu 24.04 and re-run"
    warn "  2. Switch to ROS 2 Humble — edit this script and replace 'jazzy' with 'humble'"
    warn "Continuing anyway — some steps may fail."
else
    warn "Ubuntu version '$UBUNTU_VER' detected — expected 24.04 (Noble)"
    warn "Continuing, but compatibility is not guaranteed."
fi

echo ""

# ─────────────────────────────────────────────────────────────────────────────
# STEP 1 — System apt packages
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[1/6] System packages${RESET}"

# Format: "apt-package-name|Human readable label"
#
# Jazzy changes vs Humble:
#   ros-humble-desktop          → ros-jazzy-desktop
#   ros-humble-gazebo-ros-pkgs  → ros-jazzy-ros-gz-sim   (Gazebo Harmonic)
#   ros-humble-ros-gz-bridge    → ros-jazzy-ros-gz-bridge (same name, new msgs)
#   ros-humble-gazebo-ros       → ros-jazzy-ros-gz-sim
#   All other ros-humble-*      → ros-jazzy-*

PACKAGES=(
    # Build tools
    "git|git"
    "curl|curl"
    "wget|wget"
    "build-essential|build-essential (gcc, g++, make)"
    "cmake|cmake"
    "ninja-build|ninja-build"
    "lsb-release|lsb-release"
    "gnupg|gnupg"
    # Python
    "python3-pip|python3-pip"
    "python3-colcon-common-extensions|colcon (ROS 2 build tool)"
    "python3-vcstool|vcstool (vcs)"
    "python3-numpy|python3-numpy (system-level)"
    # ROS 2 Jazzy core
    "ros-jazzy-desktop|ROS 2 Jazzy Desktop"
    # Gazebo Harmonic integration (replaces gazebo-classic on Jazzy)
    "ros-jazzy-ros-gz-sim|ros_gz_sim (Gazebo Harmonic bridge)"
    "ros-jazzy-ros-gz-bridge|ros_gz_bridge"
    "ros-jazzy-ros-gz-interfaces|ros_gz_interfaces"
    # ROS 2 standard message packages
    "ros-jazzy-sensor-msgs|sensor_msgs"
    "ros-jazzy-geometry-msgs|geometry_msgs"
    "ros-jazzy-std-msgs|std_msgs"
    "ros-jazzy-std-srvs|std_srvs"
    "ros-jazzy-nav-msgs|nav_msgs"
    "ros-jazzy-visualization-msgs|visualization_msgs"
    "ros-jazzy-tf2-ros|tf2_ros"
    "ros-jazzy-tf2-geometry-msgs|tf2_geometry_msgs"
    # ROS 2 robot tools
    "ros-jazzy-joint-state-publisher|joint_state_publisher"
    "ros-jazzy-robot-state-publisher|robot_state_publisher"
    "ros-jazzy-rviz2|rviz2"
    "ros-jazzy-xacro|xacro"
    "ros-jazzy-launch-ros|launch_ros"
)

MISSING_APT=()

for entry in "${PACKAGES[@]}"; do
    pkg="${entry%%|*}"
    label="${entry##*|}"
    if apt_installed "$pkg"; then
        skip "$label  ($pkg)"
    else
        warn "$label  ($pkg) — not installed"
        MISSING_APT+=("$pkg")
    fi
done

if [ ${#MISSING_APT[@]} -gt 0 ]; then
    echo ""
    # Add ROS 2 Jazzy apt repo if not already present
    if ! apt_installed "ros-jazzy-desktop"; then
        info "Adding ROS 2 Jazzy apt repository..."
        sudo apt-get install -y curl gnupg lsb-release
        sudo curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key \
            -o /usr/share/keyrings/ros-archive-keyring.gpg
        echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] \
            http://packages.ros.org/ros2/ubuntu $(lsb_release -cs) main" | \
            sudo tee /etc/apt/sources.list.d/ros2.list > /dev/null
        ok "ROS 2 apt repo added."
    fi

    info "Updating apt package index..."
    sudo apt-get update -qq

    info "Installing ${#MISSING_APT[@]} missing package(s)..."
    sudo apt-get install -y "${MISSING_APT[@]}" && \
        ok "${#MISSING_APT[@]} package(s) installed." || \
        fail "apt-get install failed — check output above"
else
    ok "All system packages already present."
fi

echo ""

# ─────────────────────────────────────────────────────────────────────────────
# STEP 2 — Python packages
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[2/6] Python packages${RESET}"

# On Ubuntu 24.04, prefer apt python3-numpy over pip to avoid externally-managed-env errors.
# pip is only used as fallback.

if python_pkg_ok "numpy"; then
    VER=$(python3 -c "import numpy; print(numpy.__version__)" 2>/dev/null)
    skip "numpy  (version $VER)"
else
    info "numpy not found — trying apt first, then pip..."
    sudo apt-get install -y python3-numpy -qq && \
        ok "numpy installed via apt." || \
        pip3 install numpy --break-system-packages && \
        ok "numpy installed via pip." || \
        fail "numpy install failed"
fi

if python_pkg_ok "cv2"; then
    VER=$(python3 -c "import cv2; print(cv2.__version__)" 2>/dev/null)
    skip "opencv  (version $VER)"
else
    info "opencv not found — installing headless build..."
    pip3 install opencv-python-headless --break-system-packages 2>/dev/null || \
        pip3 install opencv-python-headless
    python_pkg_ok "cv2" && ok "opencv installed." || \
        warn "opencv install failed — not required for core simulation"
fi

echo ""

# ─────────────────────────────────────────────────────────────────────────────
# STEP 3 — PX4 Autopilot
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[3/6] PX4-Autopilot${RESET}"

PX4_DIR="${PX4_DIR:-$HOME/PX4-Autopilot}"

# NOTE: For ROS 2 Jazzy + Gazebo Harmonic, use PX4 v1.15+ (main branch).
# PX4 v1.14 used Gazebo Classic which is not available on Ubuntu 24.04.
# The first stable Jazzy-compatible release is v1.15.
PX4_BRANCH="v1.15.0"
PX4_FALLBACK_BRANCH="main"  # use main if v1.15.0 tag not yet released

if [ -d "$PX4_DIR" ] && [ -f "$PX4_DIR/CMakeLists.txt" ]; then
    PX4_TAG=$(git -C "$PX4_DIR" describe --tags --abbrev=0 2>/dev/null || echo "unknown tag")
    skip "PX4-Autopilot already at $PX4_DIR  ($PX4_TAG)"

    # Warn if they have v1.14 — it won't work with Jazzy/Gazebo Harmonic
    if echo "$PX4_TAG" | grep -q "v1\.14"; then
        warn "PX4 v1.14 detected. Jazzy requires PX4 v1.15+ with Gazebo Harmonic."
        warn "To upgrade:"
        warn "  cd $PX4_DIR && git fetch --tags && git checkout v1.15.0"
        warn "  (or delete $PX4_DIR and re-run this script)"
    fi

    if python_pkg_ok "jinja2"; then
        skip "PX4 Python deps  (jinja2 present)"
    else
        info "Running PX4 ubuntu.sh --no-nuttx ..."
        bash "$PX4_DIR/Tools/setup/ubuntu.sh" --no-nuttx && \
            ok "PX4 deps installed." || \
            warn "ubuntu.sh reported errors — review output above"
    fi

elif [ -d "$PX4_DIR" ]; then
    warn "$PX4_DIR exists but CMakeLists.txt not found — skipping clone."
    warn "Delete $PX4_DIR manually and re-run for a fresh clone."

else
    info "Cloning PX4-Autopilot ($PX4_BRANCH) into $PX4_DIR ..."
    # Try v1.15.0 tag first, fall back to main if not yet tagged
    git clone --branch "$PX4_BRANCH" --depth 1 \
        https://github.com/PX4/PX4-Autopilot.git "$PX4_DIR" 2>/dev/null || \
    git clone --branch "$PX4_FALLBACK_BRANCH" --depth 1 \
        https://github.com/PX4/PX4-Autopilot.git "$PX4_DIR" && \
        ok "PX4-Autopilot cloned." || \
        fail "git clone PX4 failed"

    if [ -d "$PX4_DIR" ]; then
        info "Running PX4 ubuntu.sh --no-nuttx ..."
        bash "$PX4_DIR/Tools/setup/ubuntu.sh" --no-nuttx && \
            ok "PX4 deps installed." || \
            warn "ubuntu.sh reported errors — review output above"
    fi
fi

echo ""

# ─────────────────────────────────────────────────────────────────────────────
# STEP 4 — px4_msgs (Jazzy-compatible branch)
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[4/6] px4_msgs ROS 2 package${RESET}"

PX4_MSGS_DIR="$WS_DIR/src/px4_msgs"

# For Jazzy: use 'main' branch of px4_msgs (tracks PX4 main/v1.15)
# release/1.14 only works with ROS 2 Humble
PX4_MSGS_BRANCH="main"

if [ -d "$PX4_MSGS_DIR" ] && [ -f "$PX4_MSGS_DIR/package.xml" ]; then
    BRANCH=$(git -C "$PX4_MSGS_DIR" rev-parse --abbrev-ref HEAD 2>/dev/null || echo "unknown")
    skip "px4_msgs already at $PX4_MSGS_DIR  (branch: $BRANCH)"

    # Warn if on release/1.14 — won't build against PX4 v1.15
    if [ "$BRANCH" = "release/1.14" ]; then
        warn "px4_msgs is on release/1.14 — this targets PX4 v1.14 / ROS 2 Humble."
        warn "For Jazzy, switch to main branch:"
        warn "  cd $PX4_MSGS_DIR && git checkout main && git pull"
    fi

elif [ -d "$PX4_MSGS_DIR" ]; then
    warn "$PX4_MSGS_DIR exists but has no package.xml — may be incomplete."
    warn "Delete it and re-run this script."

else
    info "Cloning px4_msgs ($PX4_MSGS_BRANCH) into $PX4_MSGS_DIR ..."
    git clone --branch "$PX4_MSGS_BRANCH" --depth 1 \
        https://github.com/PX4/px4_msgs.git "$PX4_MSGS_DIR" && \
        ok "px4_msgs cloned." || \
        fail "git clone px4_msgs failed"
fi

echo ""

# ─────────────────────────────────────────────────────────────────────────────
# STEP 5 — micro-XRCE-DDS Agent
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[5/6] micro-XRCE-DDS Agent${RESET}"

XRCE_DIR="${XRCE_DIR:-$HOME/Micro-XRCE-DDS-Agent}"

if cmd_exists "MicroXRCEAgent"; then
    BIN_PATH=$(command -v MicroXRCEAgent)
    skip "MicroXRCEAgent already on PATH  ($BIN_PATH)"

elif [ -f "$XRCE_DIR/build/MicroXRCEAgent" ]; then
    skip "MicroXRCEAgent binary at $XRCE_DIR/build/MicroXRCEAgent"
    warn "Not on PATH — add to ~/.bashrc:"
    warn "  export PATH=\$PATH:$XRCE_DIR/build"

elif [ -d "$XRCE_DIR" ] && [ -f "$XRCE_DIR/CMakeLists.txt" ]; then
    info "Source found at $XRCE_DIR but no binary — building..."
    mkdir -p "$XRCE_DIR/build" && cd "$XRCE_DIR/build"
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    make -j"$(nproc)"             && \
    sudo make install             && \
    sudo ldconfig /usr/local/lib/ && \
        ok "MicroXRCEAgent built and installed." || \
        fail "MicroXRCEAgent build failed"
    cd "$WS_DIR"

elif [ -d "$XRCE_DIR" ]; then
    warn "$XRCE_DIR exists but no CMakeLists.txt — skipping."
    warn "Delete it and re-run for a fresh build."

else
    info "Cloning Micro-XRCE-DDS-Agent into $XRCE_DIR ..."
    git clone --depth 1 \
        https://github.com/eProsima/Micro-XRCE-DDS-Agent.git "$XRCE_DIR" && \
        ok "Cloned." || \
        { fail "git clone Micro-XRCE-DDS-Agent failed"; }

    if [ -d "$XRCE_DIR" ]; then
        info "Building MicroXRCEAgent (~2 minutes)..."
        mkdir -p "$XRCE_DIR/build" && cd "$XRCE_DIR/build"
        cmake .. -DCMAKE_BUILD_TYPE=Release && \
        make -j"$(nproc)"             && \
        sudo make install             && \
        sudo ldconfig /usr/local/lib/ && \
            ok "MicroXRCEAgent built and installed." || \
            fail "MicroXRCEAgent build failed — check output above"
        cd "$WS_DIR"
    fi
fi

echo ""

# ─────────────────────────────────────────────────────────────────────────────
# STEP 6 — Verification
# ─────────────────────────────────────────────────────────────────────────────
echo -e "${BOLD}[6/6] Verification${RESET}"

verify_cmd() {
    local label="$1" cmd="$2"
    if cmd_exists "$cmd"; then
        VER=$($cmd --version 2>/dev/null | head -1)
        ok "$label  →  $VER"
    else
        fail "$label — '$cmd' not found on PATH"
    fi
}

verify_cmd "git"     "git"
verify_cmd "cmake"   "cmake"
verify_cmd "colcon"  "colcon"
verify_cmd "python3" "python3"

# ROS 2 Jazzy
if [ -f "/opt/ros/jazzy/setup.bash" ]; then
    ok "ROS 2 Jazzy  →  /opt/ros/jazzy/setup.bash"
else
    fail "ROS 2 Jazzy not found — /opt/ros/jazzy/setup.bash missing"
fi

# Gazebo Harmonic (gz command replaces 'gazebo' on Jazzy)
if cmd_exists "gz"; then
    GZ_VER=$(gz sim --version 2>/dev/null | head -1 || echo "")
    ok "Gazebo Harmonic (gz)  →  $GZ_VER"
elif cmd_exists "gazebo"; then
    warn "'gazebo' found but 'gz' not found — Jazzy uses Gazebo Harmonic ('gz sim')"
    warn "Install: sudo apt install gz-harmonic"
else
    fail "Gazebo not found — install with: sudo apt install ros-jazzy-ros-gz-sim"
fi

# PX4
if [ -f "$PX4_DIR/CMakeLists.txt" ]; then
    PX4_TAG=$(git -C "$PX4_DIR" describe --tags --abbrev=0 2>/dev/null || echo "unknown")
    ok "PX4-Autopilot  →  $PX4_DIR  ($PX4_TAG)"
else
    fail "PX4-Autopilot not found at $PX4_DIR"
fi

# px4_msgs
if [ -f "$PX4_MSGS_DIR/package.xml" ]; then
    ok "px4_msgs  →  $PX4_MSGS_DIR"
else
    fail "px4_msgs not found at $PX4_MSGS_DIR"
fi

# MicroXRCEAgent
if cmd_exists "MicroXRCEAgent"; then
    ok "MicroXRCEAgent  →  $(command -v MicroXRCEAgent)"
elif [ -f "$XRCE_DIR/build/MicroXRCEAgent" ]; then
    ok "MicroXRCEAgent  →  $XRCE_DIR/build/MicroXRCEAgent  (not on PATH yet)"
else
    fail "MicroXRCEAgent not found"
fi

# Python packages
for pymod in "numpy" "cv2"; do
    if python_pkg_ok "$pymod"; then
        ok "Python: $pymod"
    else
        warn "Python: $pymod — not importable (may cause runtime issues)"
    fi
done

echo ""
echo -e "${BOLD}============================================================${RESET}"

# ─────────────────────────────────────────────────────────────────────────────
# Summary
# ─────────────────────────────────────────────────────────────────────────────
if [ ${#SETUP_ERRORS[@]} -eq 0 ]; then
    echo -e "${GREEN}${BOLD}  All checks passed — environment is ready.${RESET}"
    EXIT_CODE=0
else
    echo -e "${RED}${BOLD}  Setup finished with ${#SETUP_ERRORS[@]} error(s):${RESET}"
    for err in "${SETUP_ERRORS[@]}"; do
        echo -e "    ${RED}• $err${RESET}"
    done
    echo ""
    echo -e "${YELLOW}  Fix the errors above before building the workspace.${RESET}"
    EXIT_CODE=1
fi

echo ""
echo -e "${BOLD}Next steps:${RESET}"
echo "  1.  source /opt/ros/jazzy/setup.bash"
echo "  2.  cd $WS_DIR"
echo "  3.  colcon build --symlink-install"
echo "  4.  source install/setup.bash"
echo "  ---"
echo "  T1: bash scripts/run_sitl.sh"
echo "  T2: bash scripts/run_xrce_agent.sh"
echo "  T3: ros2 launch paint_drone_bringup sim.launch.py"
echo "  T4: ros2 launch paint_task paint_task.launch.py"
echo "  T5: ros2 run paint_task task_ui"
echo ""

exit $EXIT_CODE
