# Mini Burro

A tracked robot built around a Pololu Zumo 32U4, a Raspberry Pi 4 and ROS 2 Humble. My goal is to teach it a route by driving it once, then have it retrace that route autonomously.

**Working on hardware** — keyboard driving, motor control, encoder and IMU streaming at about 50 Hz, and wheel odometry in RViz.

**In development** — a local extended Kalman filter (EKF) on the Pi and monocular ORB-SLAM3 on a laptop. The integration code is on [slam-ekf](https://github.com/cbollinger320/mini_burro/tree/slam-ekf). Camera tracking, metric alignment and autonomous route replay still need hardware validation or implementation.

## Why a forward command produced a curve

![RViz wheel odometry arrows start to the right and bend upward during a forward drive.](docs/Mini-burro_linear_displacement_calibration.webp)

The red arrows are successive poses from `/wheel/odom`. They show what the encoders estimated. I measured the physical displacement separately on hardwood. A straight drive raised two different questions.

| Question | Experiment | Finding |
| --- | --- | --- |
| How far does one tick move the robot? | Push the unpowered tracks through three measured 1 m runs. | The original model reported 0.752, 0.767 and 0.775 m of displacement, a mean shortfall of 23.56%. |
| Do both tracks turn equally under power? | Send equal commands in three forward runs. | The right encoder led in all three, with 8,664 ticks versus 8,434 on the left in total. |

Averaging the two tracks gives 22,558 ticks over 3 m, or **0.133 mm per tick**. With a 39 mm effective diameter and 12 counts per motor revolution, a 75.81:1 reduction fits the data better than 100.37:1. The ratio is inferred. The revised model predicts 1.013 m per measured meter on the same data. A fresh run is needed to check it independently.

The pooled counts suggest an initial right motor multiplier of `8434 / 8664 ≈ 0.9735`. Next I’ll compare lateral error with and without trim over the same distance. I’ll also check the provisional 104.8 mm effective track separation against measured turns before replacing the 85 mm setting.

[Raw measurements and calculations](https://github.com/cbollinger320/mini_burro/blob/slam-ekf/docs/initial_displacement_calibrations)

## From the tracks to RViz

| Component | Responsibility |
| --- | --- |
| [Zumo firmware](firmware/mini_burro_firmware/mini_burro_firmware.ino) | Read sensors, apply motor commands and stop the motors after about 250 ms without a command. |
| Pi serial bridge | Send motor requests over USB and publish encoder, IMU and proximity packets on `/zumo/enc_raw`, `/zumo/imu_raw` and `/zumo/prx_raw`. |
| Sensor processing | Convert tick differences to forward motion and yaw, then publish `/wheel/odom` and `/imu/data_raw`. |
| Local EKF | Publish `/odometry/filtered` and the transform from `odom` to `base_link`. Start with wheel velocities. Enable gyro Z after calibration. |
| Laptop visual tracker | Consume compressed camera frames and publish `/visual/state`, `/visual/pose` and `/visual/path`. |

Monocular tracking has arbitrary scale. The visual trajectory stays in its own frame until scale, camera mounting, timing and loop closures are accounted for. The wheel-only EKF cannot correct slip on its own.

## Try the filter without moving the robot

Use Ubuntu 22.04 with ROS 2 Humble, colcon and Cyclone DDS installed. These commands assume a fresh checkout and an existing `~/cyclonedds.xml` for the Pi setup script. The [integration guide](https://github.com/cbollinger320/mini_burro/blob/slam-ekf/integration/README.md) covers live hardware, gyro calibration and laptop setup.

```bash
git clone -b slam-ekf https://github.com/cbollinger320/mini_burro.git ~/mini_burro
source /opt/ros/humble/setup.bash
sudo apt update
sudo apt install ros-humble-robot-localization ros-humble-tf2-ros python3-yaml
cd ~/mini_burro/ros2_ws
colcon build --symlink-install --executor sequential --packages-up-to mini_burro_bridge mini_burro_processing
```

Run this setup in **both** test terminals to isolate the synthetic messages.

```bash
source ~/mini_burro/setup_robot.sh
unset CYCLONEDDS_URI
export ROS_DOMAIN_ID=87 ROS_LOCALHOST_ONLY=1
```

Terminal 1 starts the processor and EKF with the serial bridge disabled.

```bash
ros2 launch ~/mini_burro/integration/robot.launch.py bridge:=false
```

Terminal 2 supplies synthetic sensor data.

```bash
python3 ~/mini_burro/integration/smoke_ekf.py
```

At 1,000 ticks/s on each track, expect about **0.135 m/s** forward speed. Close both test shells before starting a live run.

