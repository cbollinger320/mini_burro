// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mini_burro_msgs:msg/MotorPower.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__STRUCT_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__mini_burro_msgs__msg__MotorPower __attribute__((deprecated))
#else
# define DEPRECATED__mini_burro_msgs__msg__MotorPower __declspec(deprecated)
#endif

namespace mini_burro_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MotorPower_
{
  using Type = MotorPower_<ContainerAllocator>;

  explicit MotorPower_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->left = 0;
      this->right = 0;
    }
  }

  explicit MotorPower_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->left = 0;
      this->right = 0;
    }
  }

  // field types and members
  using _left_type =
    int16_t;
  _left_type left;
  using _right_type =
    int16_t;
  _right_type right;

  // setters for named parameter idiom
  Type & set__left(
    const int16_t & _arg)
  {
    this->left = _arg;
    return *this;
  }
  Type & set__right(
    const int16_t & _arg)
  {
    this->right = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mini_burro_msgs::msg::MotorPower_<ContainerAllocator> *;
  using ConstRawPtr =
    const mini_burro_msgs::msg::MotorPower_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mini_burro_msgs::msg::MotorPower_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mini_burro_msgs::msg::MotorPower_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mini_burro_msgs__msg__MotorPower
    std::shared_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mini_burro_msgs__msg__MotorPower
    std::shared_ptr<mini_burro_msgs::msg::MotorPower_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MotorPower_ & other) const
  {
    if (this->left != other.left) {
      return false;
    }
    if (this->right != other.right) {
      return false;
    }
    return true;
  }
  bool operator!=(const MotorPower_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MotorPower_

// alias to use template instance with default allocator
using MotorPower =
  mini_burro_msgs::msg::MotorPower_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__STRUCT_HPP_
