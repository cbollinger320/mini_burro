// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mini_burro_msgs:msg/Proximity.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY__BUILDER_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mini_burro_msgs/msg/detail/proximity__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace mini_burro_msgs
{

namespace msg
{

namespace builder
{

class Init_Proximity_right
{
public:
  explicit Init_Proximity_right(::mini_burro_msgs::msg::Proximity & msg)
  : msg_(msg)
  {}
  ::mini_burro_msgs::msg::Proximity right(::mini_burro_msgs::msg::Proximity::_right_type arg)
  {
    msg_.right = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mini_burro_msgs::msg::Proximity msg_;
};

class Init_Proximity_front_right
{
public:
  explicit Init_Proximity_front_right(::mini_burro_msgs::msg::Proximity & msg)
  : msg_(msg)
  {}
  Init_Proximity_right front_right(::mini_burro_msgs::msg::Proximity::_front_right_type arg)
  {
    msg_.front_right = std::move(arg);
    return Init_Proximity_right(msg_);
  }

private:
  ::mini_burro_msgs::msg::Proximity msg_;
};

class Init_Proximity_front_left
{
public:
  explicit Init_Proximity_front_left(::mini_burro_msgs::msg::Proximity & msg)
  : msg_(msg)
  {}
  Init_Proximity_front_right front_left(::mini_burro_msgs::msg::Proximity::_front_left_type arg)
  {
    msg_.front_left = std::move(arg);
    return Init_Proximity_front_right(msg_);
  }

private:
  ::mini_burro_msgs::msg::Proximity msg_;
};

class Init_Proximity_left
{
public:
  explicit Init_Proximity_left(::mini_burro_msgs::msg::Proximity & msg)
  : msg_(msg)
  {}
  Init_Proximity_front_left left(::mini_burro_msgs::msg::Proximity::_left_type arg)
  {
    msg_.left = std::move(arg);
    return Init_Proximity_front_left(msg_);
  }

private:
  ::mini_burro_msgs::msg::Proximity msg_;
};

class Init_Proximity_zumo_us
{
public:
  explicit Init_Proximity_zumo_us(::mini_burro_msgs::msg::Proximity & msg)
  : msg_(msg)
  {}
  Init_Proximity_left zumo_us(::mini_burro_msgs::msg::Proximity::_zumo_us_type arg)
  {
    msg_.zumo_us = std::move(arg);
    return Init_Proximity_left(msg_);
  }

private:
  ::mini_burro_msgs::msg::Proximity msg_;
};

class Init_Proximity_header
{
public:
  Init_Proximity_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Proximity_zumo_us header(::mini_burro_msgs::msg::Proximity::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_Proximity_zumo_us(msg_);
  }

private:
  ::mini_burro_msgs::msg::Proximity msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mini_burro_msgs::msg::Proximity>()
{
  return mini_burro_msgs::msg::builder::Init_Proximity_header();
}

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY__BUILDER_HPP_
