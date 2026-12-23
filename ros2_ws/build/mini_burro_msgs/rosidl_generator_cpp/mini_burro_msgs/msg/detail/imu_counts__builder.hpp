// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mini_burro_msgs:msg/ImuCounts.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__BUILDER_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mini_burro_msgs/msg/detail/imu_counts__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace mini_burro_msgs
{

namespace msg
{

namespace builder
{

class Init_ImuCounts_gz
{
public:
  explicit Init_ImuCounts_gz(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  ::mini_burro_msgs::msg::ImuCounts gz(::mini_burro_msgs::msg::ImuCounts::_gz_type arg)
  {
    msg_.gz = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_gy
{
public:
  explicit Init_ImuCounts_gy(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  Init_ImuCounts_gz gy(::mini_burro_msgs::msg::ImuCounts::_gy_type arg)
  {
    msg_.gy = std::move(arg);
    return Init_ImuCounts_gz(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_gx
{
public:
  explicit Init_ImuCounts_gx(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  Init_ImuCounts_gy gx(::mini_burro_msgs::msg::ImuCounts::_gx_type arg)
  {
    msg_.gx = std::move(arg);
    return Init_ImuCounts_gy(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_az
{
public:
  explicit Init_ImuCounts_az(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  Init_ImuCounts_gx az(::mini_burro_msgs::msg::ImuCounts::_az_type arg)
  {
    msg_.az = std::move(arg);
    return Init_ImuCounts_gx(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_ay
{
public:
  explicit Init_ImuCounts_ay(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  Init_ImuCounts_az ay(::mini_burro_msgs::msg::ImuCounts::_ay_type arg)
  {
    msg_.ay = std::move(arg);
    return Init_ImuCounts_az(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_ax
{
public:
  explicit Init_ImuCounts_ax(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  Init_ImuCounts_ay ax(::mini_burro_msgs::msg::ImuCounts::_ax_type arg)
  {
    msg_.ax = std::move(arg);
    return Init_ImuCounts_ay(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_zumo_us
{
public:
  explicit Init_ImuCounts_zumo_us(::mini_burro_msgs::msg::ImuCounts & msg)
  : msg_(msg)
  {}
  Init_ImuCounts_ax zumo_us(::mini_burro_msgs::msg::ImuCounts::_zumo_us_type arg)
  {
    msg_.zumo_us = std::move(arg);
    return Init_ImuCounts_ax(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

class Init_ImuCounts_header
{
public:
  Init_ImuCounts_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ImuCounts_zumo_us header(::mini_burro_msgs::msg::ImuCounts::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_ImuCounts_zumo_us(msg_);
  }

private:
  ::mini_burro_msgs::msg::ImuCounts msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mini_burro_msgs::msg::ImuCounts>()
{
  return mini_burro_msgs::msg::builder::Init_ImuCounts_header();
}

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__BUILDER_HPP_
