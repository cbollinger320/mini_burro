// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mini_burro_msgs:msg/MotorPower.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__STRUCT_H_
#define MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/MotorPower in the package mini_burro_msgs.
/**
  * Signed motor power, not velocity
 */
typedef struct mini_burro_msgs__msg__MotorPower
{
  int16_t left;
  int16_t right;
} mini_burro_msgs__msg__MotorPower;

// Struct for a sequence of mini_burro_msgs__msg__MotorPower.
typedef struct mini_burro_msgs__msg__MotorPower__Sequence
{
  mini_burro_msgs__msg__MotorPower * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mini_burro_msgs__msg__MotorPower__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__STRUCT_H_
