// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from mini_burro_msgs:msg/ImuCounts.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "mini_burro_msgs/msg/detail/imu_counts__rosidl_typesupport_introspection_c.h"
#include "mini_burro_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "mini_burro_msgs/msg/detail/imu_counts__functions.h"
#include "mini_burro_msgs/msg/detail/imu_counts__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  mini_burro_msgs__msg__ImuCounts__init(message_memory);
}

void mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_fini_function(void * message_memory)
{
  mini_burro_msgs__msg__ImuCounts__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_member_array[8] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "zumo_us",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, zumo_us),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "ax",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, ax),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "ay",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, ay),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "az",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, az),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "gx",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, gx),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "gy",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, gy),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "gz",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT16,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ImuCounts, gz),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_members = {
  "mini_burro_msgs__msg",  // message namespace
  "ImuCounts",  // message name
  8,  // number of fields
  sizeof(mini_burro_msgs__msg__ImuCounts),
  mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_member_array,  // message members
  mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_init_function,  // function to initialize message memory (memory has to be allocated)
  mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_type_support_handle = {
  0,
  &mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_mini_burro_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, mini_burro_msgs, msg, ImuCounts)() {
  mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_type_support_handle.typesupport_identifier) {
    mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &mini_burro_msgs__msg__ImuCounts__rosidl_typesupport_introspection_c__ImuCounts_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
