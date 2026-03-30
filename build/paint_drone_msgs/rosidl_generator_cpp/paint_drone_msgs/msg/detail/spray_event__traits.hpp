// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/msg/spray_event.hpp"


#ifndef PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__TRAITS_HPP_
#define PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "paint_drone_msgs/msg/detail/spray_event__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace paint_drone_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const SprayEvent & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: wall_id
  {
    out << "wall_id: ";
    rosidl_generator_traits::value_to_yaml(msg.wall_id, out);
    out << ", ";
  }

  // member: pos_x
  {
    out << "pos_x: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_x, out);
    out << ", ";
  }

  // member: pos_y
  {
    out << "pos_y: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_y, out);
    out << ", ";
  }

  // member: pos_z
  {
    out << "pos_z: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_z, out);
    out << ", ";
  }

  // member: duration_sec
  {
    out << "duration_sec: ";
    rosidl_generator_traits::value_to_yaml(msg.duration_sec, out);
    out << ", ";
  }

  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: notes
  {
    out << "notes: ";
    rosidl_generator_traits::value_to_yaml(msg.notes, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const SprayEvent & msg,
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

  // member: wall_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "wall_id: ";
    rosidl_generator_traits::value_to_yaml(msg.wall_id, out);
    out << "\n";
  }

  // member: pos_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pos_x: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_x, out);
    out << "\n";
  }

  // member: pos_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pos_y: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_y, out);
    out << "\n";
  }

  // member: pos_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pos_z: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_z, out);
    out << "\n";
  }

  // member: duration_sec
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "duration_sec: ";
    rosidl_generator_traits::value_to_yaml(msg.duration_sec, out);
    out << "\n";
  }

  // member: success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << "\n";
  }

  // member: notes
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "notes: ";
    rosidl_generator_traits::value_to_yaml(msg.notes, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const SprayEvent & msg, bool use_flow_style = false)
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

}  // namespace paint_drone_msgs

namespace rosidl_generator_traits
{

[[deprecated("use paint_drone_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const paint_drone_msgs::msg::SprayEvent & msg,
  std::ostream & out, size_t indentation = 0)
{
  paint_drone_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use paint_drone_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const paint_drone_msgs::msg::SprayEvent & msg)
{
  return paint_drone_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<paint_drone_msgs::msg::SprayEvent>()
{
  return "paint_drone_msgs::msg::SprayEvent";
}

template<>
inline const char * name<paint_drone_msgs::msg::SprayEvent>()
{
  return "paint_drone_msgs/msg/SprayEvent";
}

template<>
struct has_fixed_size<paint_drone_msgs::msg::SprayEvent>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<paint_drone_msgs::msg::SprayEvent>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<paint_drone_msgs::msg::SprayEvent>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__TRAITS_HPP_
