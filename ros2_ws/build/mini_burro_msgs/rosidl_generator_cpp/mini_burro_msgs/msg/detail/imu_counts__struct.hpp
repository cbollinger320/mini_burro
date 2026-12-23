// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mini_burro_msgs:msg/ImuCounts.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__STRUCT_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__STRUCT_HPP_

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
# define DEPRECATED__mini_burro_msgs__msg__ImuCounts __attribute__((deprecated))
#else
# define DEPRECATED__mini_burro_msgs__msg__ImuCounts __declspec(deprecated)
#endif

namespace mini_burro_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ImuCounts_
{
  using Type = ImuCounts_<ContainerAllocator>;

  explicit ImuCounts_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->zumo_us = 0ul;
      this->ax = 0;
      this->ay = 0;
      this->az = 0;
      this->gx = 0;
      this->gy = 0;
      this->gz = 0;
    }
  }

  explicit ImuCounts_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->zumo_us = 0ul;
      this->ax = 0;
      this->ay = 0;
      this->az = 0;
      this->gx = 0;
      this->gy = 0;
      this->gz = 0;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _zumo_us_type =
    uint32_t;
  _zumo_us_type zumo_us;
  using _ax_type =
    int16_t;
  _ax_type ax;
  using _ay_type =
    int16_t;
  _ay_type ay;
  using _az_type =
    int16_t;
  _az_type az;
  using _gx_type =
    int16_t;
  _gx_type gx;
  using _gy_type =
    int16_t;
  _gy_type gy;
  using _gz_type =
    int16_t;
  _gz_type gz;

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
  Type & set__ax(
    const int16_t & _arg)
  {
    this->ax = _arg;
    return *this;
  }
  Type & set__ay(
    const int16_t & _arg)
  {
    this->ay = _arg;
    return *this;
  }
  Type & set__az(
    const int16_t & _arg)
  {
    this->az = _arg;
    return *this;
  }
  Type & set__gx(
    const int16_t & _arg)
  {
    this->gx = _arg;
    return *this;
  }
  Type & set__gy(
    const int16_t & _arg)
  {
    this->gy = _arg;
    return *this;
  }
  Type & set__gz(
    const int16_t & _arg)
  {
    this->gz = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mini_burro_msgs::msg::ImuCounts_<ContainerAllocator> *;
  using ConstRawPtr =
    const mini_burro_msgs::msg::ImuCounts_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mini_burro_msgs::msg::ImuCounts_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mini_burro_msgs::msg::ImuCounts_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mini_burro_msgs__msg__ImuCounts
    std::shared_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mini_burro_msgs__msg__ImuCounts
    std::shared_ptr<mini_burro_msgs::msg::ImuCounts_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ImuCounts_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->zumo_us != other.zumo_us) {
      return false;
    }
    if (this->ax != other.ax) {
      return false;
    }
    if (this->ay != other.ay) {
      return false;
    }
    if (this->az != other.az) {
      return false;
    }
    if (this->gx != other.gx) {
      return false;
    }
    if (this->gy != other.gy) {
      return false;
    }
    if (this->gz != other.gz) {
      return false;
    }
    return true;
  }
  bool operator!=(const ImuCounts_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ImuCounts_

// alias to use template instance with default allocator
using ImuCounts =
  mini_burro_msgs::msg::ImuCounts_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__STRUCT_HPP_
