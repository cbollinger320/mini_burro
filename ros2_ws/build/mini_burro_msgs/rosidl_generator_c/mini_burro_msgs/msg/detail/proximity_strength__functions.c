// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from mini_burro_msgs:msg/ProximityStrength.idl
// generated code does not contain a copyright notice
#include "mini_burro_msgs/msg/detail/proximity_strength__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
mini_burro_msgs__msg__ProximityStrength__init(mini_burro_msgs__msg__ProximityStrength * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    mini_burro_msgs__msg__ProximityStrength__fini(msg);
    return false;
  }
  // zumo_us
  // left
  // front_left
  // front_right
  // right
  return true;
}

void
mini_burro_msgs__msg__ProximityStrength__fini(mini_burro_msgs__msg__ProximityStrength * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // zumo_us
  // left
  // front_left
  // front_right
  // right
}

bool
mini_burro_msgs__msg__ProximityStrength__are_equal(const mini_burro_msgs__msg__ProximityStrength * lhs, const mini_burro_msgs__msg__ProximityStrength * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // zumo_us
  if (lhs->zumo_us != rhs->zumo_us) {
    return false;
  }
  // left
  if (lhs->left != rhs->left) {
    return false;
  }
  // front_left
  if (lhs->front_left != rhs->front_left) {
    return false;
  }
  // front_right
  if (lhs->front_right != rhs->front_right) {
    return false;
  }
  // right
  if (lhs->right != rhs->right) {
    return false;
  }
  return true;
}

bool
mini_burro_msgs__msg__ProximityStrength__copy(
  const mini_burro_msgs__msg__ProximityStrength * input,
  mini_burro_msgs__msg__ProximityStrength * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // zumo_us
  output->zumo_us = input->zumo_us;
  // left
  output->left = input->left;
  // front_left
  output->front_left = input->front_left;
  // front_right
  output->front_right = input->front_right;
  // right
  output->right = input->right;
  return true;
}

mini_burro_msgs__msg__ProximityStrength *
mini_burro_msgs__msg__ProximityStrength__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mini_burro_msgs__msg__ProximityStrength * msg = (mini_burro_msgs__msg__ProximityStrength *)allocator.allocate(sizeof(mini_burro_msgs__msg__ProximityStrength), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(mini_burro_msgs__msg__ProximityStrength));
  bool success = mini_burro_msgs__msg__ProximityStrength__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
mini_burro_msgs__msg__ProximityStrength__destroy(mini_burro_msgs__msg__ProximityStrength * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    mini_burro_msgs__msg__ProximityStrength__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
mini_burro_msgs__msg__ProximityStrength__Sequence__init(mini_burro_msgs__msg__ProximityStrength__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mini_burro_msgs__msg__ProximityStrength * data = NULL;

  if (size) {
    data = (mini_burro_msgs__msg__ProximityStrength *)allocator.zero_allocate(size, sizeof(mini_burro_msgs__msg__ProximityStrength), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = mini_burro_msgs__msg__ProximityStrength__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        mini_burro_msgs__msg__ProximityStrength__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
mini_burro_msgs__msg__ProximityStrength__Sequence__fini(mini_burro_msgs__msg__ProximityStrength__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      mini_burro_msgs__msg__ProximityStrength__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

mini_burro_msgs__msg__ProximityStrength__Sequence *
mini_burro_msgs__msg__ProximityStrength__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mini_burro_msgs__msg__ProximityStrength__Sequence * array = (mini_burro_msgs__msg__ProximityStrength__Sequence *)allocator.allocate(sizeof(mini_burro_msgs__msg__ProximityStrength__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = mini_burro_msgs__msg__ProximityStrength__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
mini_burro_msgs__msg__ProximityStrength__Sequence__destroy(mini_burro_msgs__msg__ProximityStrength__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    mini_burro_msgs__msg__ProximityStrength__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
mini_burro_msgs__msg__ProximityStrength__Sequence__are_equal(const mini_burro_msgs__msg__ProximityStrength__Sequence * lhs, const mini_burro_msgs__msg__ProximityStrength__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!mini_burro_msgs__msg__ProximityStrength__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
mini_burro_msgs__msg__ProximityStrength__Sequence__copy(
  const mini_burro_msgs__msg__ProximityStrength__Sequence * input,
  mini_burro_msgs__msg__ProximityStrength__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(mini_burro_msgs__msg__ProximityStrength);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    mini_burro_msgs__msg__ProximityStrength * data =
      (mini_burro_msgs__msg__ProximityStrength *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!mini_burro_msgs__msg__ProximityStrength__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          mini_burro_msgs__msg__ProximityStrength__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!mini_burro_msgs__msg__ProximityStrength__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
