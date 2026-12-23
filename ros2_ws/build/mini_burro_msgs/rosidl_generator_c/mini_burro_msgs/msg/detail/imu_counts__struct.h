// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mini_burro_msgs:msg/ImuCounts.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__STRUCT_H_
#define MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"

/// Struct defined in msg/ImuCounts in the package mini_burro_msgs.
/**
  * ROS receipt time, followed by the original wrapping micros() value.
 */
typedef struct mini_burro_msgs__msg__ImuCounts
{
  std_msgs__msg__Header header;
  uint32_t zumo_us;
  int16_t ax;
  int16_t ay;
  int16_t az;
  int16_t gx;
  int16_t gy;
  int16_t gz;
} mini_burro_msgs__msg__ImuCounts;

// Struct for a sequence of mini_burro_msgs__msg__ImuCounts.
typedef struct mini_burro_msgs__msg__ImuCounts__Sequence
{
  mini_burro_msgs__msg__ImuCounts * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mini_burro_msgs__msg__ImuCounts__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__STRUCT_H_
