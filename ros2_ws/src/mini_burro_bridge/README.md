# Mini-Burro • USB to ROS 2 Humble

Extract both packages under ~/mini_burro_ws/src. Use Ubuntu 22.04 with ROS 2 Humble and Python 3.10. Stop zumo_serial.py, miniterm and any other serial reader first. The bridge includes the transport from the standalone script. No firmware changes are required for the IMU, ENC, PRX and CMD protocol.

## Build on the Pi

    source /opt/ros/humble/setup.bash
    sudo apt install python3-serial python3-colcon-common-extensions ros-humble-rosidl-default-generators
    cd ~/mini_burro_ws
    colcon build --symlink-install --executor sequential --packages-up-to mini_burro_bridge
    source install/setup.bash
    ROS_DOMAIN_ID=87 ROS_LOCALHOST_ONLY=1 python3 -m unittest discover -s src/mini_burro_bridge/test -v

The test uses a Linux pseudo-terminal and a separate ROS namespace. No Zumo required. Source both setup files in each new shell. Use the same ROS domain on all participating terminals. Use ROS_LOCALHOST_ONLY=1 in both terminals for Pi-only bench tests.

## Observe first

    ros2 run mini_burro_bridge serial_bridge
    # In a second sourced shell
    ros2 topic list
    ros2 topic echo /zumo/encoder_ticks --once
    ros2 topic hz /zumo/imu_counts
    ros2 topic hz /zumo/encoder_ticks
    ros2 topic hz /zumo/proximity

Run each rate check separately and exit with Ctrl+C. Expect roughly 50, 50 and 10 Hz. To select another port append --ros-args -p port:=/dev/ttyACM1 to the bridge command. Prefer a stable /dev/serial/by-id/ path when available. If USB fails the bridge exits. Check the cable, stop old command publishers and restart in monitor mode.

## Drive with tracks lifted

Verify the firmware has a working independent command timeout. Stop the monitor with Ctrl+C. Keep the power switch accessible.

    ros2 run mini_burro_bridge serial_bridge --ros-args -p enable_motors:=true
    # In a second sourced shell
    ros2 run mini_burro_bridge keyboard

Tap W/S for forward/reverse, A/D for pivot, space to stop, Q to quit. Each key event publishes one request. A held key relies on terminal repeat, so movement can pause before repeats begin. Check both encoder signs and the stop on release. The keyboard can use --ros-args -p power:=75. Use only one command publisher. The bridge checks power_limit (default 100, range 1–400) at startup. Restart to change settings. The motor topic only exists in enabled mode unless an external publisher creates it.

## Motor trim

The bridge reads `left_motor_trim` (1.0) and `right_motor_trim` (0.97345) at startup. Each multiplier must be greater than zero and at most 1.0. Control.request checks the original power against the limit before scaling and rounding to integer motor power. The timer repeats the stored result. An input of (100, 100) sends (100, 97). The ROS topic shows the original request.

Only forward travel was measured. Check reverse and turns separately. To compare with the untrimmed baseline, start the bridge with

    ros2 run mini_burro_bridge serial_bridge --ros-args -p enable_motors:=true -p right_motor_trim:=1.0

## Contract

All topic names are relative to the node namespace. Sensor messages have a ROS receipt header and uint32 zumo_us. For consecutive samples from one stream compute (new - old) & 0xffffffff in Python. Restart integration on reboot or implausible gaps. A serial timestamp is not a ROS epoch stamp.

* zumo/imu_counts • ImuCounts • ax ay az gx gy gz in raw sensor counts. Confirm IMU revision, scale, axes and stationary bias before creating sensor_msgs/Imu.
* zumo/encoder_ticks • EncoderTicks • left and right cumulative signed counts. Calibrate distance per tick and effective track spacing before odometry.
* zumo/proximity • Proximity • left, front_left, front_right, right in IR response counts, not meters.
* zumo/motor_power • MotorPower • left and right signed power. A 5 ms steady timer polls USB. Valid commands repeat approximately every 50 ms. A 150 ms gap in received commands or encoder packets cancels motion. Zero and over-limit commands cancel pending motion. Expiration uses Pi receipt time, so buffered messages can still arrive late. This is bench control, not a hardware emergency stop. Keep the Zumo watchdog enabled. No automatic reconnect or motion resume.

For a single test pulse with the keyboard closed and tracks lifted:

    ros2 topic pub --once /zumo/motor_power mini_burro_msgs/msg/MotorPower "{left: 75, right: 75}"

Read bridge.py first, then control.py and zumo_serial.py. The package metadata uses a placeholder maintainer address. Update it and choose a license before distributing.
