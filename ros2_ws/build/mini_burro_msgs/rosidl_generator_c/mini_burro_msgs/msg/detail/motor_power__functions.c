// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from mini_burro_msgs:msg/MotorPower.idl
// generated code does not contain a copyright notice
#include "mini_burro_msgs/msg/detail/motor_power__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
mini_burro_msgs__msg__MotorPower__init(mini_burro_msgs__msg__MotorPower * msg)
{
  if (!msg) {
    return false;
  }
  // left
  // right
  return true;
}

void
mini_burro_msgs__msg__MotorPower__fini(mini_burro_msgs__msg__MotorPower * msg)
{
  if (!msg) {
    return;
  }
  // left
  // right
}

bool
mini_burro_msgs__msg__MotorPower__are_equal(const mini_burro_msgs__msg__MotorPower * lhs, const mini_burro_msgs__msg__MotorPower * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // left
  if (lhs->left != rhs->left) {
    return false;
  }
  // right
  if (lhs->right != rhs->right) {
    return false;
  }
  return true;
}

bool
mini_burro_msgs__msg__MotorPower__copy(
  const mini_burro_msgs__msg__MotorPower * input,
  mini_burro_msgs__msg__MotorPower * output)
{
  if (!input || !output) {
    return false;
  }
  // left
  output->left = input->left;
  // right
  output->right = input->right;
  return true;
}

mini_burro_msgs__msg__MotorPower *
mini_burro_msgs__msg__MotorPower__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mini_burro_msgs__msg__MotorPower * msg = (mini_burro_msgs__msg__MotorPower *)allocator.allocate(sizeof(mini_burro_msgs__msg__MotorPower), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(mini_burro_msgs__msg__MotorPower));
  bool success = mini_burro_msgs__msg__MotorPower__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
mini_burro_msgs__msg__MotorPower__destroy(mini_burro_msgs__msg__MotorPower * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    mini_burro_msgs__msg__MotorPower__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
mini_burro_msgs__msg__MotorPower__Sequence__init(mini_burro_msgs__msg__MotorPower__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mini_burro_msgs__msg__MotorPower * data = NULL;

  if (size) {
    data = (mini_burro_msgs__msg__MotorPower *)allocator.zero_allocate(size, sizeof(mini_burro_msgs__msg__MotorPower), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = mini_burro_msgs__msg__MotorPower__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        mini_burro_msgs__msg__MotorPower__fini(&data[i - 1]);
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
mini_burro_msgs__msg__MotorPower__Sequence__fini(mini_burro_msgs__msg__MotorPower__Sequence * array)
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
      mini_burro_msgs__msg__MotorPower__fini(&array->data[i]);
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

mini_burro_msgs__msg__MotorPower__Sequence *
mini_burro_msgs__msg__MotorPower__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mini_burro_msgs__msg__MotorPower__Sequence * array = (mini_burro_msgs__msg__MotorPower__Sequence *)allocator.allocate(sizeof(mini_burro_msgs__msg__MotorPower__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = mini_burro_msgs__msg__MotorPower__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
mini_burro_msgs__msg__MotorPower__Sequence__destroy(mini_burro_msgs__msg__MotorPower__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    mini_burro_msgs__msg__MotorPower__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
mini_burro_msgs__msg__MotorPower__Sequence__are_equal(const mini_burro_msgs__msg__MotorPower__Sequence * lhs, const mini_burro_msgs__msg__MotorPower__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!mini_burro_msgs__msg__MotorPower__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
mini_burro_msgs__msg__MotorPower__Sequence__copy(
  const mini_burro_msgs__msg__MotorPower__Sequence * input,
  mini_burro_msgs__msg__MotorPower__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(mini_burro_msgs__msg__MotorPower);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    mini_burro_msgs__msg__MotorPower * data =
      (mini_burro_msgs__msg__MotorPower *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!mini_burro_msgs__msg__MotorPower__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          mini_burro_msgs__msg__MotorPower__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!mini_burro_msgs__msg__MotorPower__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
