// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from mini_burro_msgs:msg/ProximityStrength.idl
// generated code does not contain a copyright notice

#ifndef MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__TRAITS_HPP_
#define MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "mini_burro_msgs/msg/detail/proximity_strength__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace mini_burro_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const ProximityStrength & msg,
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

  // member: left
  {
    out << "left: ";
    rosidl_generator_traits::value_to_yaml(msg.left, out);
    out << ", ";
  }

  // member: front_left
  {
    out << "front_left: ";
    rosidl_generator_traits::value_to_yaml(msg.front_left, out);
    out << ", ";
  }

  // member: front_right
  {
    out << "front_right: ";
    rosidl_generator_traits::value_to_yaml(msg.front_right, out);
    out << ", ";
  }

  // member: right
  {
    out << "right: ";
    rosidl_generator_traits::value_to_yaml(msg.right, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ProximityStrength & msg,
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

  // member: left
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "left: ";
    rosidl_generator_traits::value_to_yaml(msg.left, out);
    out << "\n";
  }

  // member: front_left
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "front_left: ";
    rosidl_generator_traits::value_to_yaml(msg.front_left, out);
    out << "\n";
  }

  // member: front_right
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "front_right: ";
    rosidl_generator_traits::value_to_yaml(msg.front_right, out);
    out << "\n";
  }

  // member: right
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "right: ";
    rosidl_generator_traits::value_to_yaml(msg.right, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ProximityStrength & msg, bool use_flow_style = false)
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
  const mini_burro_msgs::msg::ProximityStrength & msg,
  std::ostream & out, size_t indentation = 0)
{
  mini_burro_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mini_burro_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const mini_burro_msgs::msg::ProximityStrength & msg)
{
  return mini_burro_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<mini_burro_msgs::msg::ProximityStrength>()
{
  return "mini_burro_msgs::msg::ProximityStrength";
}

template<>
inline const char * name<mini_burro_msgs::msg::ProximityStrength>()
{
  return "mini_burro_msgs/msg/ProximityStrength";
}

template<>
struct has_fixed_size<mini_burro_msgs::msg::ProximityStrength>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<mini_burro_msgs::msg::ProximityStrength>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<mini_burro_msgs::msg::ProximityStrength>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MINI_BURRO_MSGS__MSG__DETAIL__PROXIMITY_STRENGTH__TRAITS_HPP_
