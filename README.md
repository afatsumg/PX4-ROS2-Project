# ROS2 PX4 UAV Autonomy Stack (Dockerized, Headless)

This repository demonstrates a **containerized ROS 2 + PX4 offboard control stack**
designed for autonomous UAV development and simulation.

The project focuses on:
- Control algorithm development (PID)
- ROS 2 (Humble) offboard control
- PX4 SITL integration via DDS (Micro XRCE-DDS)
- Headless Gazebo (gz-sim) simulation
- Docker-first workflow (no native Linux required)

---

## ✈️ Features

- ✅ ROS 2 Humble (C++)
- ✅ PX4 SITL (v1.17)
- ✅ Offboard control via `px4_msgs`
- ✅ Trajectory-based position control
- ✅ PID controller package
- ✅ Headless Gazebo simulation
- ✅ Fully Dockerized development environment

---

## Getting Started
```bash
docker compose build
docker compose up -d
```

Start MicroXRCEAgent
```bash
MicroXRCEAgent udp4 -p 8888
```


Start PX4 SITL (Headless)

Inside the container:
```bash
cd /opt/PX4-Autopilot
HEADLESS=1 make px4_sitl_default gz_x500
```

Build ROS 2 Workspace
```bash
cd /ros2_ws
colcon build
source install/setup.bash
ros2 run px4_offboard_control offboard_node
```
