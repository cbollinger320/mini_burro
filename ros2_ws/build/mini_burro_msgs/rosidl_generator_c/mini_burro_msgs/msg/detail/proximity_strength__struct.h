// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mini_burro_msgs:msg/ProximityStrength.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__STRUCT_H_
#define MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__STRUCT_H_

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

/// Struct defined in msg/ProximityStrength in the package mini_burro_msgs.
/**
  * Fraction of brightness levels detected, [0, 1]. No distance calibration.
 */
typedef struct mini_burro_msgs__msg__ProximityStrength
{
  std_msgs__msg__Header header;
  uint32_t zumo_us;
  float left;
  float front_left;
  float front_right;
  float right;
} mini_burro_msgs__msg__ProximityStrength;

// Struct for a sequence of mini_burro_msgs__msg__ProximityStrength.
typedef struct mini_burro_msgs__msg__ProximityStrength__Sequence
{
  mini_burro_msgs__msg__ProximityStrength * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mini_burro_msgs__msg__ProximityStrength__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__STRUCT_H_
