# Mini-Burro sensor node

Written by ChatGPT from Coltin's processing design. One ROS 2 Humble process runs three independent subscription callbacks. Read sensor_node.py first, then follow each call into its processor.

| Bridge topic | Output topic | Meaning |
|---|---|---|
| /zumo/encoder_ticks | /wheel/odom | Planar wheel pose and body velocities, odom and base_link |
| /zumo/imu_counts | /imu/data_raw | Acceleration including gravity in m/s² and angular rate in rad/s, native imu_link axes |
| /zumo/proximity | /proximity/strength | Four fractions of brightness levels detected, in [0,1] |

Use the bridge header for ROS receipt time. Encoder integration uses the Zumo clock. A gap of at least 200 ms resets the encoder baseline on the next packet and preserves accumulated pose. Motion during the gap is lost. The node publishes no TF, motor commands or fused estimates.

## First run

From ros2_ws on the Pi, stop previous bridge processes and build the new message alongside the node.

```bash
source /opt/ros/humble/setup.bash
colcon build --symlink-install --packages-select mini_burro_msgs mini_burro_bridge mini_burro_processing
source install/setup.bash
colcon test --packages-select mini_burro_processing
colcon test-result --verbose
ros2 run mini_burro_bridge serial_bridge
```

Keep motors disabled. In another terminal in ros2_ws run

```bash
source install/setup.bash
ros2 run mini_burro_processing sensor_node
```

In a third terminal in ros2_ws run

```bash
source install/setup.bash
ros2 topic echo /wheel/odom --once
ros2 topic echo /imu/data_raw --once
ros2 topic echo /proximity/strength --once
```

## Bench checks before fusion

- With tracks still, twist should be zero. Measure track separation and verify the speed bound. Calibrate effective diameter against a known straight distance, then effective separation against a known turn.
- On a level, stationary robot check acceleration magnitude near 9.81 m/s². Average raw stationary gyro counts per axis for gyro_bias_counts. Keep gravity in the acceleration measurement. Check a left turn gives positive yaw rate in base_link after applying the mounting transform. Verify the IMU mounting and supply the correct base_link to imu_link TF before fusion.
- Move a target near each receiver and compare against the open-space baseline. The two front channels use one receiver. Reflectivity, angle and interference affect readings. Do not infer metric distance or use these values as a safety stop.
- The defaults assume Pololu Zumo32U4IMU enableDefault() and six proximity levels. Check the installed firmware. Pose and twist variances are examples. IMU variance is unknown and orientation is unavailable. Measure noise before tuning an EKF. Avoid double counting wheel pose and twist.
- Parameters are read at startup. Copy config/sensors.yaml to a local file and pass --ros-args --params-file /path/to/local.yaml to sensor_node for calibration overrides. Restart after changes.
