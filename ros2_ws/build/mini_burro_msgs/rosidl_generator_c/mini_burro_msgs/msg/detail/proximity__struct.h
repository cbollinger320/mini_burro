// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mini_burro_msgs:msg/Proximity.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY__STRUCT_H_
#define MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY__STRUCT_H_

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

/// Struct defined in msg/Proximity in the package mini_burro_msgs.
/**
  * ROS receipt time, followed by the original wrapping micros() value.
 */
typedef struct mini_burro_msgs__msg__Proximity
{
  std_msgs__msg__Header header;
  uint32_t zumo_us;
  uint8_t left;
  uint8_t front_left;
  uint8_t front_right;
  uint8_t right;
} mini_burro_msgs__msg__Proximity;

// Struct for a sequence of mini_burro_msgs__msg__Proximity.
typedef struct mini_burro_msgs__msg__Proximity__Sequence
{
  mini_burro_msgs__msg__Proximity * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mini_burro_msgs__msg__Proximity__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY__STRUCT_H_
