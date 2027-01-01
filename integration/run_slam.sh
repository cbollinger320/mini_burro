#!/usr/bin/env bash
set -eo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
deps="${MINI_BURRO_DEPS:-/ros2_ws/mini_burro_deps}"
orb="$deps/ORB_SLAM3"
source /opt/ros/humble/setup.bash
source "$root/laptop_ws/install/setup.bash"
export LD_LIBRARY_PATH="$deps/prefix/lib:$orb/lib:$orb/Thirdparty/DBoW2/lib:$orb/Thirdparty/g2o/lib:${LD_LIBRARY_PATH:-}"
exec ros2 run mini_burro_slam mono --ros-args \
    -p vocabulary:="$orb/Vocabulary/ORBvoc.txt" \
    -p settings:="${1:?Supply a calibrated ORB settings file}"
