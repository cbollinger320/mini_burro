# Mini-Burro · local odometry and monocular SLAM

Start with the wheels. The Pi can run the EKF even if camera capture is still being diagnosed. The laptop can build ORB-SLAM3 while the robot is off.

| Host | Input | Output |
|---|---|---|
| Pi, sensor_node | Zumo counts | /wheel/odom and /imu/data_raw |
| Pi, robot_localization | wheel forward speed and yaw rate, optional gyro Z | /odometry/filtered and odom → base_link |
| Pi, camera_ros | CSI camera | /camera/image_raw/compressed and /camera/camera_info |
| Laptop, mini_burro_slam | compressed raw camera frames | /visual/state, /visual/pose, /visual/path |

The local EKF owns odom → base_link. Monocular tracking uses an independent visual_world with arbitrary scale. Never feed this pose directly into a metric filter. A future alignment step needs scale, axis conversion, camera mounting geometry, timing and a policy for loop closures. No map → odom transform is published.

## Pi · Humble on Ubuntu 22.04

Stop previous bridge, sensor and keyboard nodes before using this launch. From ~/mini_burro on the sensor-processing branch with a clean working tree:

    git fetch origin
    git switch slam-ekf
    source /opt/ros/humble/setup.bash
    sudo apt update
    sudo apt install ros-humble-robot-localization ros-humble-tf2-ros python3-yaml
    cd ~/mini_burro/ros2_ws
    colcon build --symlink-install --executor sequential --packages-up-to mini_burro_bridge mini_burro_processing
    source ~/mini_burro/setup_robot.sh
    python3 -c "import os; print(os.environ['CYCLONEDDS_URI'])"

The setup script expects your existing ~/cyclonedds.xml. Update the peers on both hosts if the Wi-Fi addresses changed. The launch file runs directly from the checkout, outside the installed packages.

### Optional hardware-free EKF test

In two new Pi shells run the following first. Close both shells after the test.

    source ~/mini_burro/setup_robot.sh
    unset CYCLONEDDS_URI
    export ROS_DOMAIN_ID=87 ROS_LOCALHOST_ONLY=1

First shell:

    ros2 launch ~/mini_burro/integration/robot.launch.py bridge:=false

Second shell:

    python3 ~/mini_burro/integration/smoke_ekf.py

Equal tick deltas at 1000 ticks/s should give approximately 0.135 m/s with the 75.81 gearing. This tests real ROS message delivery through the sensor processor and EKF. It sends no motor commands. Stop the launch before continuing.

### Live wheel odometry

In a fresh Pi terminal:

    source ~/mini_burro/setup_robot.sh
    ros2 launch ~/mini_burro/integration/robot.launch.py

In a second Pi shell:

    source ~/mini_burro/setup_robot.sh
    ros2 topic hz /odometry/filtered
    # Ctrl+C, then
    ros2 run tf2_ros tf2_echo odom base_link

Expect roughly 30 Hz after the first valid measurements. In RViz set Fixed Frame to odom, add TF, and compare Odometry displays for /wheel/odom and /odometry/filtered. Disable covariance overlays during initial checks. The wheel-only filter is a wiring check. It cannot remove wheel slip. The filter can continue predicting after a sensor outage, so monitor input freshness separately.

### Enable gyro fusion after calibration

With the monitor bridge running, leave the warmed-up robot stationary for 10 seconds. Run in a sourced Pi shell:

    python3 ~/mini_burro/integration/gyro_bias.py

This replaces ~/.ros/mini_burro_gyro.yaml with raw count means and provisional variances. It assumes 8.75 mdps/count and cannot distinguish steady rotation from bias. Stop the launch and restart with:

    ros2 launch ~/mini_burro/integration/robot.launch.py gyro:=true

Check /imu/data_raw angular_velocity.z near zero at rest and positive during a left turn. This assumes aligned IMU and robot axes and publishes an identity base_link → imu_link for rate-only fusion. If axes differ or another node owns this transform, correct the launch first. No IMU orientation, acceleration, or integrated wheel pose enters the EKF. Compare turns before tuning covariance. The filter does not estimate gyro bias.

### Camera

Install separately so camera dependency issues cannot block the wheel test.

    sudo apt install ros-humble-camera-ros ros-humble-compressed-image-transport
    source ~/mini_burro/setup_robot.sh
    ros2 run camera_ros camera_node --ros-args -r __node:=camera -p width:=640 -p height:=480 -p frame_id:=camera_optical_frame -p 'FrameDurationLimits:=[66667,66667]'

Use this standalone command for initial capture. If exposure controls fail, remove FrameDurationLimits and measure the actual rate. OV5647 detection alone does not guarantee the Jammy camera stack streams. Check camera startup logs before troubleshooting SLAM. Stop the standalone camera and previous launch before combining them:

    ros2 launch ~/mini_burro/integration/robot.launch.py gyro:=true camera:=true

Omit gyro:=true until calibrated. For keyboard driving, launch with bridge:=false and run your existing motor-enabled bridge and keyboard separately in sourced Pi shells. Never open the same serial port twice. This launch never enables motors.

## Laptop · existing Humble Docker container

Use the existing persistent /ros2_ws mount. Clone into a fresh location once. Keep this separate laptop workspace away from the Pi build.

    cd /ros2_ws
    git clone --branch slam-ekf --single-branch https://github.com/cbollinger320/mini_burro.git mini_burro
    cd /ros2_ws/mini_burro
    source /opt/ros/humble/setup.bash
    apt-get update
    apt-get install -y git build-essential cmake pkg-config libopencv-dev libeigen3-dev libssl-dev libboost-serialization-dev libglew-dev libgl1-mesa-dev libegl1-mesa-dev libepoxy-dev libx11-dev libxrandr-dev libxi-dev libjpeg-dev libpng-dev python3-colcon-common-extensions python3-yaml python3-opencv ros-humble-camera-calibration ros-humble-compressed-image-transport
    python3 -m unittest discover -s integration -v
    bash integration/build_slam.sh

The build fetches pinned [Pangolin](https://github.com/stevenlovegrove/Pangolin) and [ORB-SLAM3](https://github.com/UZ-SLAMLab/ORB_SLAM3) sources, sets C++17 in the dependency checkout, and extracts the vocabulary. Third-party sources stay in /ros2_ws/mini_burro_deps. Use JOBS=1 if compilation runs short of memory. The adapter links GPLv3 ORB-SLAM3. Review its license before redistributing binaries. No graphical viewer is required for tracking.

### Camera calibration and replay

Check both hosts are using domain 42 and the working Cyclone DDS peer files. In the laptop container:

    ros2 topic hz /camera/image_raw/compressed
    ros2 topic echo /camera/camera_info --once

Use a rigid checkerboard. Example for 8 by 6 INNER corners and 25 mm squares, adjusted to your actual board:

    ros2 run camera_calibration cameracalibrator --size 8x6 --square 0.025 --no-service-check --ros-args -r image:=/camera/image_raw

This temporary raw subscription uses extra bandwidth. Move the board across the full image, vary distance and tilt, then choose CALIBRATE and SAVE. Close the calibrator. Use the same lens, crop, resolution and orientation for tracking. Convert the saved ROS pinhole calibration in the container:

    cd /ros2_ws/mini_burro
    mkdir -p /ros2_ws/calibration
    tar -xOf /tmp/calibrationdata.tar.gz ost.yaml > /ros2_ws/calibration/camera.yaml
    python3 integration/camera_settings.py /ros2_ws/calibration/camera.yaml /ros2_ws/calibration/orb.yaml --fps 15

Use the measured frame rate. The converter expects plumb_bob coefficients in OpenCV order. It does not calibrate the camera or modify CameraInfo. Use the saved calibration directly for ORB. Run:

    bash integration/run_slam.sh /ros2_ws/calibration/orb.yaml

In a second laptop shell:

    ros2 topic echo /visual/state
    # After tracking reaches 2, Ctrl+C and inspect
    ros2 topic echo /visual/pose --once

Translate slowly past textured, stationary objects to initialize. Pure rotation provides too little parallax. State 1 is initializing, 2 is tracking, 3 is recently lost, 4 is lost. Pose is the camera in visual_world with optical axes and arbitrary units. For RViz set Fixed Frame to visual_world manually, add a Pose and Path display, and switch to an orbit view. The last 500 subscribed tracking poses form a live trail. It clears on loss and does not retroactively update after loop closure. ORB builds its sparse map internally. This version does not export landmarks or save the map.

Capture a repeatable test on the laptop while driving:

    cd /ros2_ws
    ros2 bag record -o first_drive /camera/image_raw/compressed /camera/camera_info /wheel/odom /imu/data_raw /odometry/filtered

Stop recording with Ctrl+C. Stop the live camera and restart the SLAM process before replaying each run. Wait for vocabulary loading, then use:

    ros2 bag play /ros2_ws/first_drive --rate 0.5

The adapter uses source timestamps and drops old frames when processing falls behind. A backward time jump requires a restart. Keep recorded images and build products out of Git.
