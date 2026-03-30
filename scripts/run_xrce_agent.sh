#!/usr/bin/env bash
# =============================================================================
# scripts/run_xrce_agent.sh
# Starts the micro-XRCE-DDS agent that bridges PX4 uORB topics to ROS 2 DDS.
# Must be running BEFORE any ROS 2 nodes try to talk to PX4.
# =============================================================================

echo "============================================================"
echo " Starting micro-XRCE-DDS Agent"
echo " Listening on UDP port 8888"
echo "============================================================"

# PX4 SITL uses UDP on port 8888 by default
MicroXRCEAgent udp4 -p 8888

# If MicroXRCEAgent is not in PATH, try:
# $HOME/Micro-XRCE-DDS-Agent/build/MicroXRCEAgent udp4 -p 8888
