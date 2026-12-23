// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from mini_burro_msgs:msg/ImuCounts.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__TRAITS_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "mini_burro_msgs/msg/detail/imu_counts__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace mini_burro_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const ImuCounts & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: zumo_us
  {
    out << "zumo_us: ";
    rosidl_generator_traits::value_to_yaml(msg.zumo_us, out);
    out << ", ";
  }

  // member: ax
  {
    out << "ax: ";
    rosidl_generator_traits::value_to_yaml(msg.ax, out);
    out << ", ";
  }

  // member: ay
  {
    out << "ay: ";
    rosidl_generator_traits::value_to_yaml(msg.ay, out);
    out << ", ";
  }

  // member: az
  {
    out << "az: ";
    rosidl_generator_traits::value_to_yaml(msg.az, out);
    out << ", ";
  }

  // member: gx
  {
    out << "gx: ";
    rosidl_generator_traits::value_to_yaml(msg.gx, out);
    out << ", ";
  }

  // member: gy
  {
    out << "gy: ";
    rosidl_generator_traits::value_to_yaml(msg.gy, out);
    out << ", ";
  }

  // member: gz
  {
    out << "gz: ";
    rosidl_generator_traits::value_to_yaml(msg.gz, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ImuCounts & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: zumo_us
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "zumo_us: ";
    rosidl_generator_traits::value_to_yaml(msg.zumo_us, out);
    out << "\n";
  }

  // member: ax
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ax: ";
    rosidl_generator_traits::value_to_yaml(msg.ax, out);
    out << "\n";
  }

  // member: ay
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ay: ";
    rosidl_generator_traits::value_to_yaml(msg.ay, out);
    out << "\n";
  }

  // member: az
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "az: ";
    rosidl_generator_traits::value_to_yaml(msg.az, out);
    out << "\n";
  }

  // member: gx
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "gx: ";
    rosidl_generator_traits::value_to_yaml(msg.gx, out);
    out << "\n";
  }

  // member: gy
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "gy: ";
    rosidl_generator_traits::value_to_yaml(msg.gy, out);
    out << "\n";
  }

  // member: gz
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "gz: ";
    rosidl_generator_traits::value_to_yaml(msg.gz, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ImuCounts & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace mini_burro_msgs

namespace rosidl_generator_traits
{

[[deprecated("use mini_burro_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const mini_burro_msgs::msg::ImuCounts & msg,
  std::ostream & out, size_t indentation = 0)
{
  mini_burro_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mini_burro_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const mini_burro_msgs::msg::ImuCounts & msg)
{
  return mini_burro_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<mini_burro_msgs::msg::ImuCounts>()
{
  return "mini_burro_msgs::msg::ImuCounts";
}

template<>
inline const char * name<mini_burro_msgs::msg::ImuCounts>()
{
  return "mini_burro_msgs/msg/ImuCounts";
}

template<>
struct has_fixed_size<mini_burro_msgs::msg::ImuCounts>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<mini_burro_msgs::msg::ImuCounts>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<mini_burro_msgs::msg::ImuCounts>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__IMU_COUNTS__TRAITS_HPP_
