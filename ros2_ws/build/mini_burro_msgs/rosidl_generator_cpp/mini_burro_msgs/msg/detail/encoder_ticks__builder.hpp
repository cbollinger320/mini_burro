// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mini_burro_msgs:msg/EncoderTicks.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__ENCODER_TICKS__BUILDER_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__ENCODER_TICKS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mini_burro_msgs/msg/detail/encoder_ticks__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace mini_burro_msgs
{

namespace msg
{

namespace builder
{

class Init_EncoderTicks_right
{
public:
  explicit Init_EncoderTicks_right(::mini_burro_msgs::msg::EncoderTicks & msg)
  : msg_(msg)
  {}
  ::mini_burro_msgs::msg::EncoderTicks right(::mini_burro_msgs::msg::EncoderTicks::_right_type arg)
  {
    msg_.right = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mini_burro_msgs::msg::EncoderTicks msg_;
};

class Init_EncoderTicks_left
{
public:
  explicit Init_EncoderTicks_left(::mini_burro_msgs::msg::EncoderTicks & msg)
  : msg_(msg)
  {}
  Init_EncoderTicks_right left(::mini_burro_msgs::msg::EncoderTicks::_left_type arg)
  {
    msg_.left = std::move(arg);
    return Init_EncoderTicks_right(msg_);
  }

private:
  ::mini_burro_msgs::msg::EncoderTicks msg_;
};

class Init_EncoderTicks_zumo_us
{
public:
  explicit Init_EncoderTicks_zumo_us(::mini_burro_msgs::msg::EncoderTicks & msg)
  : msg_(msg)
  {}
  Init_EncoderTicks_left zumo_us(::mini_burro_msgs::msg::EncoderTicks::_zumo_us_type arg)
  {
    msg_.zumo_us = std::move(arg);
    return Init_EncoderTicks_left(msg_);
  }

private:
  ::mini_burro_msgs::msg::EncoderTicks msg_;
};

class Init_EncoderTicks_header
{
public:
  Init_EncoderTicks_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_EncoderTicks_zumo_us header(::mini_burro_msgs::msg::EncoderTicks::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_EncoderTicks_zumo_us(msg_);
  }

private:
  ::mini_burro_msgs::msg::EncoderTicks msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mini_burro_msgs::msg::EncoderTicks>()
{
  return mini_burro_msgs::msg::builder::Init_EncoderTicks_header();
}

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__ENCODER_TICKS__BUILDER_HPP_
