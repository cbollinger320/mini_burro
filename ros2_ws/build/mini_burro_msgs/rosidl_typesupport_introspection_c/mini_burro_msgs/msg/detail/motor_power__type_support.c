// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from mini_burro_msgs:msg/MotorPower.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "mini_burro_msgs/msg/detail/motor_power__rosidl_typesupport_introspection_c.h"
#include "mini_burro_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "mini_burro_msgs/msg/detail/motor_power__functions.h"
#include "mini_burro_msgs/msg/detail/motor_power__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  mini_burro_msgs__msg__MotorPower__init(message_memory);
}

void mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_fini_function(void * message_memory)
{
  mini_burro_msgs__msg__MotorPower__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_member_array[2] = {
  {
    "left",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__MotorPower, left),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "right",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__MotorPower, right),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_members = {
  "mini_burro_msgs__msg",  // message namespace
  "MotorPower",  // message name
  2,  // number of fields
  sizeof(mini_burro_msgs__msg__MotorPower),
  mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_member_array,  // message members
  mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_init_function,  // function to initialize message memory (memory has to be allocated)
  mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_type_support_handle = {
  0,
  &mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_mini_burro_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, mini_burro_msgs, msg, MotorPower)() {
  if (!mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_type_support_handle.typesupport_identifier) {
    mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &mini_burro_msgs__msg__MotorPower__rosidl_typesupport_introspection_c__MotorPower_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
