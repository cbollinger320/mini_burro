// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mini_burro_msgs:msg/ProximityStrength.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__STRUCT_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__mini_burro_msgs__msg__ProximityStrength __attribute__((deprecated))
#else
# define DEPRECATED__mini_burro_msgs__msg__ProximityStrength __declspec(deprecated)
#endif

namespace mini_burro_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ProximityStrength_
{
  using Type = ProximityStrength_<ContainerAllocator>;

  explicit ProximityStrength_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->zumo_us = 0ul;
      this->left = 0.0f;
      this->front_left = 0.0f;
      this->front_right = 0.0f;
      this->right = 0.0f;
    }
  }

  explicit ProximityStrength_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->zumo_us = 0ul;
      this->left = 0.0f;
      this->front_left = 0.0f;
      this->front_right = 0.0f;
      this->right = 0.0f;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _zumo_us_type =
    uint32_t;
  _zumo_us_type zumo_us;
  using _left_type =
    float;
  _left_type left;
  using _front_left_type =
    float;
  _front_left_type front_left;
  using _front_right_type =
    float;
  _front_right_type front_right;
  using _right_type =
    float;
  _right_type right;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__zumo_us(
    const uint32_t & _arg)
  {
    this->zumo_us = _arg;
    return *this;
  }
  Type & set__left(
    const float & _arg)
  {
    this->left = _arg;
    return *this;
  }
  Type & set__front_left(
    const float & _arg)
  {
    this->front_left = _arg;
    return *this;
  }
  Type & set__front_right(
    const float & _arg)
  {
    this->front_right = _arg;
    return *this;
  }
  Type & set__right(
    const float & _arg)
  {
    this->right = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator> *;
  using ConstRawPtr =
    const mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mini_burro_msgs__msg__ProximityStrength
    std::shared_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mini_burro_msgs__msg__ProximityStrength
    std::shared_ptr<mini_burro_msgs::msg::ProximityStrength_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ProximityStrength_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->zumo_us != other.zumo_us) {
      return false;
    }
    if (this->left != other.left) {
      return false;
    }
    if (this->front_left != other.front_left) {
      return false;
    }
    if (this->front_right != other.front_right) {
      return false;
    }
    if (this->right != other.right) {
      return false;
    }
    return true;
  }
  bool operator!=(const ProximityStrength_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ProximityStrength_

// alias to use template instance with default allocator
using ProximityStrength =
  mini_burro_msgs::msg::ProximityStrength_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__STRUCT_HPP_
