// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mini_burro_msgs:msg/MotorPower.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__BUILDER_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mini_burro_msgs/msg/detail/motor_power__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace mini_burro_msgs
{

namespace msg
{

namespace builder
{

class Init_MotorPower_right
{
public:
  explicit Init_MotorPower_right(::mini_burro_msgs::msg::MotorPower & msg)
  : msg_(msg)
  {}
  ::mini_burro_msgs::msg::MotorPower right(::mini_burro_msgs::msg::MotorPower::_right_type arg)
  {
    msg_.right = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mini_burro_msgs::msg::MotorPower msg_;
};

class Init_MotorPower_left
{
public:
  Init_MotorPower_left()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MotorPower_right left(::mini_burro_msgs::msg::MotorPower::_left_type arg)
  {
    msg_.left = std::move(arg);
    return Init_MotorPower_right(msg_);
  }

private:
  ::mini_burro_msgs::msg::MotorPower msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mini_burro_msgs::msg::MotorPower>()
{
  return mini_burro_msgs::msg::builder::Init_MotorPower_left();
}

}  // namespace mini_burro_msgs

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__MOTOR_POWER__BUILDER_HPP_
