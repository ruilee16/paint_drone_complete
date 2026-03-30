# Paint Drone — Complete Simulation Workspace
### Autonomous Wall Identification & Spray Painting in Gazebo + ROS 2 + PX4

---

## What This Project Does

This workspace simulates a drone that:
1. **Takes off** autonomously using PX4 offboard control
2. **Scans** the environment with a 360° laser sweep to **identify all walls**
3. **Waits** for the user to **select a color** per wall (via interactive CLI)
4. **Navigates** to each wall, aligns to its surface normal
5. **Paints** the wall with a zigzag lawnmower spray pattern
6. **Visualizes** the painted coverage in RViz in real time
7. **Returns home** and lands when all walls are done

Everything runs in **simulation only** — no real hardware required.

---

## Packages in This Workspace

```
paint_drone_complete/
├── scripts/                         ← Shell scripts (setup, launch helpers)
│   ├── setup_env.sh                 ← Install PX4, deps, XRCE agent (run ONCE)
│   ├── run_sitl.sh                  ← Start PX4 SITL + Gazebo
│   └── run_xrce_agent.sh            ← Start micro-XRCE-DDS bridge
│
└── src/
    ├── paint_drone_msgs/            ← Custom ROS 2 message & service definitions
    ├── paint_drone_core/            ← Flight control, state machine, spray controller
    ├── paint_drone_vision/          ← Basic wall detector (LaserScan → wall info)
    ├── paint_drone_bringup/         ← Launch files + shared parameter config
    ├── paint_drone_gazebo/          ← Gazebo world, SDF models, bridge config
    └── paint_task/                  ← Wall identification + painting task nodes + UI
```

### Package Responsibilities

| Package | What it contains | Role |
|---------|-----------------|------|
| `paint_drone_msgs` | `SprayEvent.msg`, `StartMission.srv` | Custom message types |
| `paint_drone_core` | `offboard_control`, `mission_manager`, `spray_controller` | PX4 bridge + flight logic |
| `paint_drone_vision` | `wall_detector` | 2D laser → wall distance/angle |
| `paint_drone_bringup` | `sim.launch.py`, `params.yaml` | Launches core nodes together |
| `paint_drone_gazebo` | `paint_wall.world`, `model_A.sdf`, `model_B.sdf`, `ros_gz_bridge.yaml` | Simulation environment |
| `paint_task` | `wall_identifier`, `paint_task_executor`, `visual_spray_painter`, `task_ui` | The actual task |

---

## System Architecture

```
┌─────────────────────────────────────────────────────────────────────┐
│                        USER                                         │
│   ros2 run paint_task task_ui  (interactive CLI)                    │
└────────────────────────┬────────────────────────────────────────────┘
                         │  /start_paint_task (Trigger service)
                         │  /paint_color_selection (String JSON)
                         ▼
┌─────────────────────────────────────────────────────────────────────┐
│                   paint_task_executor                               │
│   State machine: TAKEOFF → SWEEP → AWAITING_SELECTION →            │
│                  NAVIGATE → ALIGN → PAINTING → RETURN → LAND       │
└──────┬──────────────────┬───────────────────────┬───────────────────┘
       │                  │                       │
       │ /wall_id_command  │ /offboard_setpoint    │ /spray_trigger
       ▼                  ▼                       ▼
┌────────────┐   ┌─────────────────┐   ┌─────────────────────┐
│wall_       │   │offboard_control │   │  spray_controller   │
│identifier  │   │(PX4 bridge)     │   │  + visual_spray_    │
│            │   │                 │   │    painter          │
│ /scan →    │   │ /fmu/in/...     │   │ /painted_surface    │
│ /wall_map  │   │ /fmu/out/...    │   │ (RViz markers)      │
└────────────┘   └────────┬────────┘   └─────────────────────┘
      ▲                   │
      │ LaserScan         │ uXRCE-DDS
      │                   ▼
┌─────────────────────────────────────────────────────────────────────┐
│                    Gazebo Harmonic (Simulation)                      │
│   paint_wall.world  ─  4 walls, ground support unit, lighting      │
│   model_A.sdf (hexarotor) OR model_B.sdf (quadrotor + PTU)        │
│   Sensors: LaserScan, IMU, GPS, depth camera, sonar               │
└─────────────────────────────────────────────────────────────────────┘
                         ▲ ▼
                   micro-XRCE-DDS Agent (UDP 8888)
                         ▲ ▼
┌─────────────────────────────────────────────────────────────────────┐
│                       PX4 SITL                                     │
│   Flight controller, motor mixing, attitude/position control       │
└─────────────────────────────────────────────────────────────────────┘
```

---

## Prerequisites

| Requirement | Version | Notes |
|-------------|---------|-------|
| Ubuntu | 24.04 LTS (Noble) | Required for ROS 2 Jazzy |
| ROS 2 | Jazzy | Full desktop install |
| Python 3.12 | Included with Ubuntu 24.04 (Noble) |
| Gazebo Harmonic | 11 | `ros-jazzy-gazebo-ros-pkgs` |
| PX4 Autopilot | v1.14 | Cloned by `setup_env.sh` |
| px4_msgs main branch (PX4 v1.15) | Cloned by `setup_env.sh` |
| micro-XRCE-DDS Agent | latest | Built by `setup_env.sh` |
| numpy | any | `pip3 install numpy` |

---

## Step 1 — One-Time Setup

Run this **once** on a fresh machine. It clones PX4, builds the
micro-XRCE-DDS agent, and installs all ROS 2 dependencies.

```bash
cd ~/paint_drone_complete
bash scripts/setup_env.sh
```

This takes approximately 10–15 minutes. When it finishes you will see:
```
[6/6] Setup complete!
```

---

## Step 2 — Build the Workspace

```bash
source /opt/ros/jazzy/setup.bash
cd ~/ros2_ws
ln -s ~/paint_drone_complete src/
colcon build --symlink-install --allow-overriding paint_drone_msgs px4_msgs
source install/setup.bash
```

Add the source line to your shell so you don't need to repeat it:
```bash
echo "source ~/paint_drone_complete/install/setup.bash" >> ~/.bashrc
```

---

## Step 3 — Set Environment Variables

Add these to `~/.bashrc` so Gazebo can find the custom models and plugins:

```bash
# Custom drone models
export GAZEBO_MODEL_PATH=$GAZEBO_MODEL_PATH:\
~/paint_drone_complete/src/paint_drone_gazebo/models:\
~/PX4-Autopilot/Tools/simulation/gazebo-classic/sitl_gazebo-classic/models

# PX4 sensor plugins
export GAZEBO_PLUGIN_PATH=$GAZEBO_PLUGIN_PATH:\
~/PX4-Autopilot/build/px4_sitl_default/build_gazebo-classic
```

Then reload:
```bash
source ~/.bashrc
```

---

## Step 4 — Run the Simulation (4 terminals)

Open **4 separate terminals**. Run each command and wait for it to be
ready before moving to the next.

---

### Terminal 1 — PX4 SITL + Gazebo

```bash
bash ~/paint_drone_complete/scripts/run_sitl.sh
```

**Wait for:** Gazebo window opens and you see the drone model loaded.
You will also see `INFO [commander] Ready for takeoff!` in the PX4 log.

> **Note:** The first time PX4 builds, this can take 2–5 minutes.
> Subsequent runs start in under 10 seconds.

---

### Terminal 2 — micro-XRCE-DDS Agent

```bash
bash ~/paint_drone_complete/scripts/run_xrce_agent.sh
```

**Wait for:** You see output like:
```
[1735000000.000][AGENT] Running DDS-XRCE Agent...
[1735000000.000][AGENT] Waiting for client connection...
```

This bridge connects PX4's internal uORB topics to ROS 2 DDS.

---
```bash
# spawn walls
source ~/.bashrc
bash ~/paint_drone_complete/scripts/spawn_walls.sh
```

```bash
# Spawn both drone models
bash scripts/spawn_drones.sh
```

### Terminal 3 — Core Drone Nodes

```bash
source ~/.bashrc
ros2 launch paint_drone_bringup sim.launch.py
```

**Wait for:** All four nodes start without errors:
```
[offboard_control]  OffboardControlNode ready.
[mission_manager]   MissionManagerNode ready.
[spray_controller]  SprayControllerNode ready.
[wall_detector]     WallDetectorNode ready — listening on /scan
```

---

### Terminal 4 — Paint Task Nodes

```bash
source ~/.bashrc
ros2 launch paint_task paint_task.launch.py
```

**Wait for:**
```
[wall_identifier]       WallIdentifierNode ready.
[paint_task_executor]   PaintTaskExecutorNode ready.
[visual_spray_painter]  VisualSprayPainterNode ready.
```

---

## Step 5 — Run the Task (Interactive UI)

Open a **5th terminal** for the interactive control interface:

```bash
ros2 run paint_task task_ui
```

You will see:
```
╔══════════════════════════════════════════════════════╗
║          PAINT DRONE — TASK CONTROL INTERFACE        ║
╚══════════════════════════════════════════════════════╝

Current state: IDLE
  [1] Start task (takeoff + wall scan)
  [2] View discovered walls
  [3] Select colors and begin painting
  [4] Live status
  [q] Quit
```

### Full walkthrough:

**Press 1** — Start task. The drone will:
- Arm and switch to offboard mode
- Climb to 1.5m altitude
- Rotate 360° for ~14 seconds while identifying walls

**Press 4** — Watch live status during the sweep:
```
SWEEP        pos=( 0.0, 0.0,-1.5)  wall=-         color=-    spray=off  rows=[]
```

**When state changes to AWAITING_SELECTION**, press 2 to see discovered walls:
```
══════════════════════════════════════════════════════════
  DISCOVERED WALLS (4 total)
══════════════════════════════════════════════════════════
  wall_01  centroid=( 0.0,+9.9)  length=11.8m  conf=0.94
  wall_02  centroid=( 0.0,-9.9)  length=11.8m  conf=0.91
  wall_03  centroid=(+5.9, 0.0)  length=19.8m  conf=0.88
  wall_04  centroid=(-5.9, 0.0)  length=19.8m  conf=0.86
══════════════════════════════════════════════════════════
```

**Press 3** — Select colors. Enter one of these formats:

| Input | Effect |
|-------|--------|
| `all=red` | Paint every wall red |
| `wall_01=red,wall_02=blue` | Different color per wall |
| `all=white,wall_01=red` | All white except wall_01 which is red |

Available colors: `red` `blue` `green` `white` `yellow` `orange` `black`

**Confirm with `y`** — The drone begins painting each wall in sequence.

**Press 4** to watch live progress:
```
PAINTING     pos=(+0.2,+8.7,-1.5)  wall=wall_01  color=red  spray=ON  rows=[████████░░░░░░░░░░░░] 8/20
```

---

## Alternative: CLI-Only (no interactive UI)

If you prefer direct command-line control without the UI:

```bash
# Start the task
ros2 service call /start_paint_task std_srvs/srv/Trigger

# Monitor state
ros2 topic echo /task_state

# When state = AWAITING_SELECTION, send colors:
# Paint all walls red
ros2 topic pub --once /paint_color_selection std_msgs/msg/String \
  '{"data": "{\"all\": \"red\"}"}'

# Or per wall
ros2 topic pub --once /paint_color_selection std_msgs/msg/String \
  '{"data": "{\"wall_01\": \"red\", \"wall_02\": \"blue\", \"all\": \"white\"}"}'
```

---

## What to See in RViz

Launch RViz separately to visualize everything:

```bash
rviz2
```

Add these displays in RViz (click **Add** → **By topic**):

| Display type | Topic | What it shows |
|---|---|---|
| `MarkerArray` | `/wall_markers` | Translucent wall planes with ID labels and normal arrows |
| `MarkerArray` | `/painted_surface` | Colored paint tiles appearing on walls as drone paints |
| `MarkerArray` | `/paint_path_markers` | Drone's spray path (colored spheres) |
| `LaserScan` | `/scan` | Raw laser scan rays from drone |
| `TF` | — | Drone body frame coordinate axes |
| `String` | `/mission_state` | Current state machine state |

Set **Fixed Frame** to `map` in RViz.

---

## Troubleshooting

### Gazebo opens but drone is not visible
The drone model needs `GAZEBO_MODEL_PATH` to include the PX4 models directory.
Check Step 3 and confirm:
```bash
echo $GAZEBO_MODEL_PATH
```

### "Service /start_paint_task not available"
The `paint_task` launch hasn't started or failed to start.
Check Terminal 4 for errors. Most common cause: missing `numpy`:
```bash
pip3 install numpy --break-system-packages
```

### PX4 and ROS 2 topics not connected
The micro-XRCE-DDS agent (Terminal 2) must be running **before** core
nodes (Terminal 3). Restart Terminal 3 after Terminal 2 is up.

Check connection:
```bash
ros2 topic list | grep fmu
```
You should see `/fmu/out/vehicle_status_v1` and `/fmu/in/trajectory_setpoint`.

### Drone doesn't arm
PX4 requires 50+ setpoints streamed before accepting offboard mode.
This happens automatically — wait ~5 seconds after the task starts.
Watch Terminal 3 for:
```
[offboard_control] 50 setpoints sent — ready to accept ARM/OFFBOARD commands.
[offboard_control] Sending ARM command...
[offboard_control] Requesting OFFBOARD mode...
```

### Wall scan finds 0 walls
The laser scan plugin may not be active. Check:
```bash
ros2 topic echo /scan --once
```
If no output: Gazebo sensor plugins are not publishing.
Confirm `GAZEBO_PLUGIN_PATH` is set (Step 3).

### State stuck at AWAITING_SELECTION
The drone is waiting for your color selection. Either:
- Use the task_ui (press 3)
- Or publish manually (see CLI section above)

---

## Simulation Parameters You Can Tune

All key numbers are in one file:

```
src/paint_task/config/paint_task_params.yaml
```

Key parameters:

```yaml
wall_identifier:
  scan_complete_after_sec: 14.0   # longer = more wall readings, slower start
  wall_min_length: 0.80           # smaller = detect shorter walls

paint_task_executor:
  takeoff_altitude_m: 1.5         # AGL flight height
  spray_standoff_m: 1.2           # distance from wall face when painting
  spray_row_height_m: 0.40        # spacing between paint rows
  spray_wall_height: 2.5          # how tall a section of wall to paint
```

Shared drone parameters are in:
```
src/paint_drone_bringup/config/params.yaml
```

---

## Topic Reference

### Topics you can monitor

```bash
# Current task state (JSON)
ros2 topic echo /task_state

# All discovered walls (JSON list)
ros2 topic echo /wall_map

# Wall scan phase (IDLE / SCANNING / DONE)
ros2 topic echo /wall_id_status

# PTU angles — Model B only
ros2 topic echo /joint_states

# Spray events log
ros2 topic echo /spray_events

# Raw laser scan
ros2 topic echo /scan

# Drone position
ros2 topic echo /drone_odometry
```

### Topics you can publish to

```bash
# Start a wall identification scan manually
ros2 topic pub --once /wall_id_command std_msgs/msg/String '{"data": "start"}'

# Reset the wall map
ros2 topic pub --once /wall_id_command std_msgs/msg/String '{"data": "reset"}'

# Override PTU pan angle (Model B, radians)
ros2 topic pub --once /ptu_pan_cmd std_msgs/msg/Float64 '{"data": 0.5}'

# Override PTU tilt angle (Model B, radians)
ros2 topic pub --once /ptu_tilt_cmd std_msgs/msg/Float64 '{"data": -0.3}'
```

---

## Choosing Between Model A and Model B

### Model A — Commercial Hexarotor (simpler, faster to get running)
```bash
ros2 launch paint_drone_gazebo gazebo_full.launch.py model:=A
```
- 6-arm hexarotor
- Fixed forward spray nozzle (no PTU)
- Good for flat wall painting
- Lower compute requirements

### Model B — Academic Quadrotor with PTU (more realistic, more complex)
```bash
ros2 launch paint_drone_gazebo gazebo_full.launch.py model:=B
```
- 4-arm quadrotor (DJI Matrice 100 class)
- 2-axis Pan-Tilt Unit: pan ±90°, tilt ±45°
- Nozzle always aligned to wall surface normal
- Depth camera + stereo camera available
- PTU controller node handles nozzle aiming automatically

> For the paint task, either model works. The task nodes are model-agnostic.

---

## Complete File Reference

```
paint_drone_complete/
│
├── scripts/
│   ├── setup_env.sh              Clone PX4, build XRCE agent, install deps
│   ├── run_sitl.sh               Launch PX4 SITL + Gazebo with paint_wall world
│   └── run_xrce_agent.sh         Start micro-XRCE-DDS UDP bridge on port 8888
│
└── src/
    │
    ├── paint_drone_msgs/          [ament_cmake — C++ message generation]
    │   ├── msg/SprayEvent.msg     Spray record: wall, position, duration, color
    │   ├── srv/StartMission.srv   User service: target_wall + color → accepted
    │   ├── CMakeLists.txt
    │   └── package.xml
    │
    ├── paint_drone_core/          [ament_python]
    │   └── paint_drone_core/
    │       ├── offboard_control.py   PX4 bridge: streams setpoints, arm/offboard/land
    │       ├── mission_manager.py    Basic state machine (IDLE→TAKEOFF→…→LAND)
    │       └── spray_controller.py  Virtual spray: logs events, publishes SprayEvent
    │
    ├── paint_drone_vision/        [ament_python]
    │   └── paint_drone_vision/
    │       └── wall_detector.py   LaserScan → wall distance/angle → /wall_info JSON
    │
    ├── paint_drone_bringup/       [ament_python]
    │   ├── launch/
    │   │   ├── sim.launch.py         Starts all 4 core nodes together
    │   │   └── nodes_only.launch.py  Same but without Gazebo spawn
    │   ├── config/params.yaml        All core node parameters
    │   └── worlds/paint_wall.world   Basic SDF world (backup / PX4 direct use)
    │
    ├── paint_drone_gazebo/        [ament_python — simulation layer]
    │   ├── worlds/
    │   │   └── paint_wall.world      Full SDF world: 4 walls, lighting, ground unit
    │   ├── models/
    │   │   ├── model_A_commercial/
    │   │   │   ├── model.config      Gazebo model manifest (required)
    │   │   │   └── model.sdf         Hexarotor SDF: 6 motors, sensors, plugins
    │   │   └── model_B_academic/
    │   │       ├── model.config      Gazebo model manifest
    │   │       └── model.sdf         Quadrotor SDF: 4 motors + PTU joints + sensors
    │   ├── config/ros_gz_bridge.yaml Maps Gazebo topics → ROS 2 topics
    │   └── launch/gazebo_full.launch.py  Master launch: Gazebo + spawn + bridge
    │
    └── paint_task/                [ament_python — the main task]
        ├── src/paint_task/nodes/
        │   ├── wall_identifier.py       360° sweep → detects/maps all walls
        │   ├── paint_task_executor.py   Full state machine for the painting task
        │   ├── visual_spray_painter.py  Renders colored tiles on wall faces in RViz
        │   └── task_ui.py               Interactive CLI: wall list + color selector
        ├── launch/paint_task.launch.py  Starts all 4 task nodes
        └── config/paint_task_params.yaml  Task tuning parameters
```

---

## What Is and Is Not Simulated

| Component | Simulated | How |
|-----------|-----------|-----|
| Drone physics (thrust, drag, gravity) | ✅ Yes | Gazebo ODE + PX4 motor model plugin |
| IMU noise and bias | ✅ Yes | Gaussian noise in SDF sensor definition |
| Laser scan (wall detection) | ✅ Yes | Gazebo ray sensor → `/scan` topic |
| GPS position | ✅ Yes | Gazebo GPS plugin |
| Barometer + magnetometer | ✅ Yes | PX4 Gazebo plugins |
| Depth camera (Model B) | ✅ Yes | Gazebo depth camera plugin |
| Flight control (attitude, position) | ✅ Yes | PX4 SITL flight controller |
| Offboard control via ROS 2 | ✅ Yes | micro-XRCE-DDS → uORB |
| Pan-Tilt Unit movement (Model B) | ✅ Yes | Gazebo revolute joints |
| Spray paint physics (droplets, drips) | ❌ No | Virtual: RViz colored tile markers |
| Paint on wall texture (Gazebo visual) | ❌ No | RViz markers only (future: Gazebo plugin) |
| Wind disturbance | ❌ No | Future: Gazebo wind plugin |
| Tether cable dynamics | ❌ No | Visual only |
| Battery depletion | ❌ No | Tether-powered in simulation |

---

## Next Steps After Getting It Running

Once the simulation is working, these are the natural next improvements:

1. **Gazebo wall texture marking** — write a Gazebo visual plugin that actually changes
   the wall material color when spray events are received

2. **Depth-camera wall detection** — replace the 2D laser wall_identifier with a
   pointcloud + RANSAC plane fitter using the RealSense D435i depth data (Model B)

3. **Spray path planning** — compute optimal coverage paths that minimize overlaps
   and guarantee full wall coverage given the spray cone geometry

4. **ESP32 hardware bridge** — add a bridge node that forwards `/spray_trigger` → UART
   → ESP32 PWM valve driver for a real physical prototype

5. **SLAM localization** — replace fixed-frame navigation with a SLAM system
   (RTAB-Map or ORB-SLAM3) for operation in unknown environments

6. **Multi-wall mission planning** — optimize the order in which walls are visited
   to minimize total flight distance

7. **Wind simulation** — add the Gazebo wind plugin and test control robustness
