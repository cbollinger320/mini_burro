#!/usr/bin/env bash
# Load Mini-Burro in the current Pi terminal. No nodes or motors are started.
if [[ ${BASH_SOURCE[0]} == "$0" ]]; then
    echo 'Use source ~/mini_burro/setup_robot.sh so the settings stay in your shell.' >&2
    exit 1
fi

_mini_burro_setup_robot() {
    local mb_root mb_file
    local mb_ros=/opt/ros/humble/setup.bash
    local mb_xml="$HOME/cyclonedds.xml"
    mb_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)" || return 1
    local mb_overlay="$mb_root/ros2_ws/install/setup.bash"

    for mb_file in "$mb_xml" "$mb_ros" "$mb_overlay"; do
        if [[ ! -f "$mb_file" || ! -r "$mb_file" || ! -s "$mb_file" ]]; then
            printf 'Mini-Burro needs a readable, nonempty file at %s\n' "$mb_file" >&2
            if [[ "$mb_file" == "$mb_overlay" ]]; then
                printf 'Build the workspace in %s/ros2_ws first.\n' "$mb_root" >&2
            fi
            return 1
        fi
    done

    source "$mb_ros" || return 1
    source "$mb_overlay" || return 1
    export ROS_DOMAIN_ID=42
    export ROS_LOCALHOST_ONLY=0
    export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
    export CYCLONEDDS_URI="file://$mb_xml"
    printf 'Mini-Burro | ROS 2 Humble | domain %s | %s | %s\n' \
        "$ROS_DOMAIN_ID" "$RMW_IMPLEMENTATION" "$CYCLONEDDS_URI"
}

if _mini_burro_setup_robot; then
    unset -f _mini_burro_setup_robot
else
    unset -f _mini_burro_setup_robot
    return 1
fi
