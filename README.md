# 🤖 Swarm Robots

A ROS 2-based **multi-robot swarm robotics project** developed as a college final-year project.

The project focuses on coordinating multiple mobile robots using **ROS 2, Nav2, SLAM, frontier-based exploration, and multi-robot map merging**. It also includes Gazebo simulation, custom robot hardware interfaces, and micro-ROS firmware for embedded controllers and sensors.

---

## 🛠️ Prerequisites

Ensure your development environment meets the following requirements:

* **OS:** Ubuntu 24.04
* **Framework:** ROS 2 Jazzy
* **Simulation:** Gazebo Sim
* **Build System:** `colcon`
* **Embedded Development:** PlatformIO / Arduino
* **Middleware:** micro-ROS

### ROS 2 Dependencies

The project uses several ROS 2 packages, including:

* `ros_gz_sim`
* `ros2_control`
* `controller_manager`
* `robot_state_publisher`
* `rviz2`
* `nav2`
* `slam_toolbox`
* `robot_localization`
* `explore_lite`
* `multirobot_map_merge`

Install the common dependencies using:

```bash
sudo apt update

sudo apt install \
ros-jazzy-ros-gz-sim \
ros-jazzy-ros2-control \
ros-jazzy-ros2-controllers \
ros-jazzy-controller-manager \
ros-jazzy-robot-state-publisher \
ros-jazzy-rviz2 \
ros-jazzy-navigation2 \
ros-jazzy-nav2-bringup \
ros-jazzy-slam-toolbox \
ros-jazzy-robot-localization \
ros-jazzy-xacro \
ros-jazzy-joy
```

---

## 📁 Project Structure

The repository is organized into the following major components:

```text
swarm_robots/
├── micro_ros/
│   ├── Arduino current sensor test/
│   ├── battery voltage test/
│   ├── black pill encoder test/
│   ├── black pill LED strip test/
│   └── ...
│
└── ros2_ws/
    ├── src/
    │   ├── swarm_bringup/
    │   ├── swarm_description/
    │   ├── swarm_hardware/
    │   └── m-explore-ros2/
    │       ├── explore/
    │       ├── explore_lite_msgs/
    │       └── map_merge/
    │
    ├── map.pgm
    ├── map.yaml
    ├── map_full.pgm
    └── map_full.yaml
```

### `swarm_description`

Contains the robot's:

* URDF/Xacro description
* Gazebo configuration
* Robot meshes
* Wheel models
* IMU-related nodes
* `ros2_control` configuration

### `swarm_hardware`

Contains the custom ROS 2 hardware interface used to communicate with the robot hardware and control the drive system.

### `swarm_bringup`

Contains the main:

* Launch files
* Navigation configuration
* SLAM configuration
* EKF configuration
* Joystick control
* Gazebo worlds
* RViz configurations
* Robot and multi-robot simulation setups

### `m-explore-ros2`

Contains ROS 2 implementations for:

* Frontier-based autonomous exploration
* Multi-robot map merging
* Multi-robot exploration

### `micro_ros`

Contains PlatformIO-based firmware projects for testing and interfacing with embedded hardware such as:

* Encoders
* Battery voltage sensors
* Current sensors
* LED strips
* micro-ROS nodes

---

## ⚙️ Building the Workspace

1. Clone the repository:

```bash
git clone https://github.com/1402nikhil/swarm_robots.git
cd swarm_robots/ros2_ws
```

2. Install any missing ROS 2 dependencies using `rosdep`:

```bash
rosdep install --from-paths src --ignore-src -r -y
```

3. Build the workspace:

```bash
colcon build --symlink-install
```

4. Source the workspace:

```bash
source install/setup.bash
```

---

## 💡 Usage

### Visualizing the Robot

To visualize the robot model in RViz:

```bash
ros2 launch swarm_bringup display.launch.xml
```

---

### 🎮 Joystick Control

Launch the joystick interface:

```bash
ros2 launch swarm_bringup joystick.launch.py
```

---

### 🌎 Gazebo Simulation

Launch the robot in the Gazebo simulation environment:

```bash
ros2 launch swarm_bringup gazebo.launch.xml
```

For the complete simulation setup:

```bash
ros2 launch swarm_bringup complete_sim.launch.py
```

---

## 🗺️ SLAM

The project supports SLAM-based mapping using `slam_toolbox`.

For the individual robots, SLAM can be launched using:

```bash
ros2 launch swarm_bringup adi_slam.launch.py
```

or:

```bash
ros2 launch swarm_bringup manav_slam.launch.py
```

---

## 🤖 Multi-Robot Simulation

The project includes support for simulating multiple robots simultaneously in Gazebo.

Launch the multi-robot simulation using:

```bash
ros2 launch swarm_bringup multi_robot_gazebo.launch.py
```

Multi-robot SLAM can be started using:

```bash
ros2 launch swarm_bringup multi_slam.launch.py
```

---

## 🗺️ Multi-Robot Map Merging

The `multirobot_map_merge` package is used to combine maps generated independently by multiple robots into a common map.

A map merge launch file is provided:

```bash
ros2 launch multirobot_map_merge map_merge.launch.py
```

The repository also contains configurations and simulation launch files for multi-robot map merging.

---

## 🧠 Localization

The project includes EKF-based state estimation using `robot_localization`.

The EKF filter can be launched using:

```bash
ros2 launch swarm_bringup ekf_filter.launch.py
```

Configuration files for the different robots are available under:

```text
swarm_bringup/config/
```

---

## 🔌 micro-ROS

The `micro_ros` directory contains firmware projects intended for embedded controllers.

Individual projects can be opened using **PlatformIO** and uploaded to the respective microcontroller.

The projects include tests for:

* Encoder feedback
* Battery voltage measurement
* Current measurement
* LED control
* micro-ROS communication

---

## 🏗️ Main Technologies

* **ROS 2 Jazzy**
* **C++**
* **Python**
* **Gazebo Sim**
* **RViz2**
* **Nav2**
* **SLAM Toolbox**
* **Robot Localization / EKF**
* **ros2_control**
* **micro-ROS**
* **PlatformIO**
* **Multi-Robot SLAM**
* **Frontier Exploration**
* **Multi-Robot Map Merging**

---

## 🚀 Project Goals

The primary objective of this project is to develop a multi-robot system capable of:

1. Operating multiple mobile robots simultaneously.
2. Localizing robots within an environment.
3. Building maps using SLAM.
4. Autonomously exploring unknown environments.
5. Sharing and merging maps between robots.
6. Navigating using Nav2.
7. Integrating embedded hardware through micro-ROS.
8. Supporting both simulation and real-robot deployment.
