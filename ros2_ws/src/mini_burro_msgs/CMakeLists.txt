cmake_minimum_required(VERSION 3.8)
project(mini_burro_msgs)
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/ImuCounts.msg" "msg/EncoderTicks.msg"
  "msg/Proximity.msg" "msg/MotorPower.msg"
  "msg/ProximityStrength.msg"
  DEPENDENCIES std_msgs)
ament_export_dependencies(rosidl_default_runtime)
ament_package()
