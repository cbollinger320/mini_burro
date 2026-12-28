// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from mini_burro_msgs:msg/ProximityStrength.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__FUNCTIONS_H_
#define MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "mini_burro_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "mini_burro_msgs/msg/detail/proximity_strength__struct.h"

/// Initialize msg/ProximityStrength message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * mini_burro_msgs__msg__ProximityStrength
 * )) before or use
 * mini_burro_msgs__msg__ProximityStrength__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
bool
mini_burro_msgs__msg__ProximityStrength__init(mini_burro_msgs__msg__ProximityStrength * msg);

/// Finalize msg/ProximityStrength message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
void
mini_burro_msgs__msg__ProximityStrength__fini(mini_burro_msgs__msg__ProximityStrength * msg);

/// Create msg/ProximityStrength message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * mini_burro_msgs__msg__ProximityStrength__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
mini_burro_msgs__msg__ProximityStrength *
mini_burro_msgs__msg__ProximityStrength__create();

/// Destroy msg/ProximityStrength message.
/**
 * It calls
 * mini_burro_msgs__msg__ProximityStrength__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
void
mini_burro_msgs__msg__ProximityStrength__destroy(mini_burro_msgs__msg__ProximityStrength * msg);

/// Check for msg/ProximityStrength message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
bool
mini_burro_msgs__msg__ProximityStrength__are_equal(const mini_burro_msgs__msg__ProximityStrength * lhs, const mini_burro_msgs__msg__ProximityStrength * rhs);

/// Copy a msg/ProximityStrength message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
bool
mini_burro_msgs__msg__ProximityStrength__copy(
  const mini_burro_msgs__msg__ProximityStrength * input,
  mini_burro_msgs__msg__ProximityStrength * output);

/// Initialize array of msg/ProximityStrength messages.
/**
 * It allocates the memory for the number of elements and calls
 * mini_burro_msgs__msg__ProximityStrength__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
bool
mini_burro_msgs__msg__ProximityStrength__Sequence__init(mini_burro_msgs__msg__ProximityStrength__Sequence * array, size_t size);

/// Finalize array of msg/ProximityStrength messages.
/**
 * It calls
 * mini_burro_msgs__msg__ProximityStrength__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
void
mini_burro_msgs__msg__ProximityStrength__Sequence__fini(mini_burro_msgs__msg__ProximityStrength__Sequence * array);

/// Create array of msg/ProximityStrength messages.
/**
 * It allocates the memory for the array and calls
 * mini_burro_msgs__msg__ProximityStrength__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
mini_burro_msgs__msg__ProximityStrength__Sequence *
mini_burro_msgs__msg__ProximityStrength__Sequence__create(size_t size);

/// Destroy array of msg/ProximityStrength messages.
/**
 * It calls
 * mini_burro_msgs__msg__ProximityStrength__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
void
mini_burro_msgs__msg__ProximityStrength__Sequence__destroy(mini_burro_msgs__msg__ProximityStrength__Sequence * array);

/// Check for msg/ProximityStrength message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
bool
mini_burro_msgs__msg__ProximityStrength__Sequence__are_equal(const mini_burro_msgs__msg__ProximityStrength__Sequence * lhs, const mini_burro_msgs__msg__ProximityStrength__Sequence * rhs);

/// Copy an array of msg/ProximityStrength messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_mini_burro_msgs
bool
mini_burro_msgs__msg__ProximityStrength__Sequence__copy(
  const mini_burro_msgs__msg__ProximityStrength__Sequence * input,
  mini_burro_msgs__msg__ProximityStrength__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__FUNCTIONS_H_
