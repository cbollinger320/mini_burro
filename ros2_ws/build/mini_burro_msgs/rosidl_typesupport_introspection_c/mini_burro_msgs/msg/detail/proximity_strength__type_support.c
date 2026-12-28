// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from mini_burro_msgs:msg/ProximityStrength.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "mini_burro_msgs/msg/detail/proximity_strength__rosidl_typesupport_introspection_c.h"
#include "mini_burro_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "mini_burro_msgs/msg/detail/proximity_strength__functions.h"
#include "mini_burro_msgs/msg/detail/proximity_strength__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  mini_burro_msgs__msg__ProximityStrength__init(message_memory);
}

void mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_fini_function(void * message_memory)
{
  mini_burro_msgs__msg__ProximityStrength__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_member_array[6] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ProximityStrength, header),  // bytes offset in struct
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
    offsetof(mini_burro_msgs__msg__ProximityStrength, zumo_us),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "left",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ProximityStrength, left),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "front_left",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ProximityStrength, front_left),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "front_right",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ProximityStrength, front_right),  // bytes offset in struct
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
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mini_burro_msgs__msg__ProximityStrength, right),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_members = {
  "mini_burro_msgs__msg",  // message namespace
  "ProximityStrength",  // message name
  6,  // number of fields
  sizeof(mini_burro_msgs__msg__ProximityStrength),
  mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_member_array,  // message members
  mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_init_function,  // function to initialize message memory (memory has to be allocated)
  mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_type_support_handle = {
  0,
  &mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_mini_burro_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, mini_burro_msgs, msg, ProximityStrength)() {
  mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_type_support_handle.typesupport_identifier) {
    mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &mini_burro_msgs__msg__ProximityStrength__rosidl_typesupport_introspection_c__ProximityStrength_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
