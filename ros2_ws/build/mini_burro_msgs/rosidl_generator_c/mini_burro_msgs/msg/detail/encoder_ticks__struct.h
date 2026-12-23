// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mini_burro_msgs:msg/EncoderTicks.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__ENCODER_TICKS__STRUCT_H_
#define MINI_BURRO_MSGS__MSG__DETAIL__ENCODER_TICKS__STRUCT_H_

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

/// Struct defined in msg/EncoderTicks in the package mini_burro_msgs.
/**
  * ROS receipt time, followed by the original wrapping micros() value.
 */
typedef struct mini_burro_msgs__msg__EncoderTicks
{
  std_msgs__msg__Header header;
  uint32_t zumo_us;
  int32_t left;
  int32_t right;
} mini_burro_msgs__msg__EncoderTicks;

// Struct for a sequence of mini_burro_msgs__msg__EncoderTicks.
typedef struct mini_burro_msgs__msg__EncoderTicks__Sequence
{
  mini_burro_msgs__msg__EncoderTicks * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mini_burro_msgs__msg__EncoderTicks__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__ENCODER_TICKS__STRUCT_H_
