// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from paint_drone_msgs:srv/StartMission.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/srv/start_mission.hpp"


#ifndef PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__TRAITS_HPP_
#define PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "paint_drone_msgs/srv/detail/start_mission__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace paint_drone_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const StartMission_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: target_wall
  {
    out << "target_wall: ";
    rosidl_generator_traits::value_to_yaml(msg.target_wall, out);
    out << ", ";
  }

  // member: spray_duration
  {
    out << "spray_duration: ";
    rosidl_generator_traits::value_to_yaml(msg.spray_duration, out);
    out << ", ";
  }

  // member: color
  {
    out << "color: ";
    rosidl_generator_traits::value_to_yaml(msg.color, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StartMission_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: target_wall
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_wall: ";
    rosidl_generator_traits::value_to_yaml(msg.target_wall, out);
    out << "\n";
  }

  // member: spray_duration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "spray_duration: ";
    rosidl_generator_traits::value_to_yaml(msg.spray_duration, out);
    out << "\n";
  }

  // member: color
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "color: ";
    rosidl_generator_traits::value_to_yaml(msg.color, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StartMission_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_generator_traits
{

[[deprecated("use paint_drone_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const paint_drone_msgs::srv::StartMission_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  paint_drone_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use paint_drone_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const paint_drone_msgs::srv::StartMission_Request & msg)
{
  return paint_drone_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<paint_drone_msgs::srv::StartMission_Request>()
{
  return "paint_drone_msgs::srv::StartMission_Request";
}

template<>
inline const char * name<paint_drone_msgs::srv::StartMission_Request>()
{
  return "paint_drone_msgs/srv/StartMission_Request";
}

template<>
struct has_fixed_size<paint_drone_msgs::srv::StartMission_Request>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<paint_drone_msgs::srv::StartMission_Request>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<paint_drone_msgs::srv::StartMission_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace paint_drone_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const StartMission_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: accepted
  {
    out << "accepted: ";
    rosidl_generator_traits::value_to_yaml(msg.accepted, out);
    out << ", ";
  }

  // member: message
  {
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StartMission_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: accepted
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "accepted: ";
    rosidl_generator_traits::value_to_yaml(msg.accepted, out);
    out << "\n";
  }

  // member: message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StartMission_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_generator_traits
{

[[deprecated("use paint_drone_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const paint_drone_msgs::srv::StartMission_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  paint_drone_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use paint_drone_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const paint_drone_msgs::srv::StartMission_Response & msg)
{
  return paint_drone_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<paint_drone_msgs::srv::StartMission_Response>()
{
  return "paint_drone_msgs::srv::StartMission_Response";
}

template<>
inline const char * name<paint_drone_msgs::srv::StartMission_Response>()
{
  return "paint_drone_msgs/srv/StartMission_Response";
}

template<>
struct has_fixed_size<paint_drone_msgs::srv::StartMission_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<paint_drone_msgs::srv::StartMission_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<paint_drone_msgs::srv::StartMission_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'info'
#include "service_msgs/msg/detail/service_event_info__traits.hpp"

namespace paint_drone_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const StartMission_Event & msg,
  std::ostream & out)
{
  out << "{";
  // member: info
  {
    out << "info: ";
    to_flow_style_yaml(msg.info, out);
    out << ", ";
  }

  // member: request
  {
    if (msg.request.size() == 0) {
      out << "request: []";
    } else {
      out << "request: [";
      size_t pending_items = msg.request.size();
      for (auto item : msg.request) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: response
  {
    if (msg.response.size() == 0) {
      out << "response: []";
    } else {
      out << "response: [";
      size_t pending_items = msg.response.size();
      for (auto item : msg.response) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const StartMission_Event & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: info
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "info:\n";
    to_block_style_yaml(msg.info, out, indentation + 2);
  }

  // member: request
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.request.size() == 0) {
      out << "request: []\n";
    } else {
      out << "request:\n";
      for (auto item : msg.request) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: response
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.response.size() == 0) {
      out << "response: []\n";
    } else {
      out << "response:\n";
      for (auto item : msg.response) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const StartMission_Event & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_generator_traits
{

[[deprecated("use paint_drone_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const paint_drone_msgs::srv::StartMission_Event & msg,
  std::ostream & out, size_t indentation = 0)
{
  paint_drone_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use paint_drone_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const paint_drone_msgs::srv::StartMission_Event & msg)
{
  return paint_drone_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<paint_drone_msgs::srv::StartMission_Event>()
{
  return "paint_drone_msgs::srv::StartMission_Event";
}

template<>
inline const char * name<paint_drone_msgs::srv::StartMission_Event>()
{
  return "paint_drone_msgs/srv/StartMission_Event";
}

template<>
struct has_fixed_size<paint_drone_msgs::srv::StartMission_Event>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<paint_drone_msgs::srv::StartMission_Event>
  : std::integral_constant<bool, has_bounded_size<paint_drone_msgs::srv::StartMission_Request>::value && has_bounded_size<paint_drone_msgs::srv::StartMission_Response>::value && has_bounded_size<service_msgs::msg::ServiceEventInfo>::value> {};

template<>
struct is_message<paint_drone_msgs::srv::StartMission_Event>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<paint_drone_msgs::srv::StartMission>()
{
  return "paint_drone_msgs::srv::StartMission";
}

template<>
inline const char * name<paint_drone_msgs::srv::StartMission>()
{
  return "paint_drone_msgs/srv/StartMission";
}

template<>
struct has_fixed_size<paint_drone_msgs::srv::StartMission>
  : std::integral_constant<
    bool,
    has_fixed_size<paint_drone_msgs::srv::StartMission_Request>::value &&
    has_fixed_size<paint_drone_msgs::srv::StartMission_Response>::value
  >
{
};

template<>
struct has_bounded_size<paint_drone_msgs::srv::StartMission>
  : std::integral_constant<
    bool,
    has_bounded_size<paint_drone_msgs::srv::StartMission_Request>::value &&
    has_bounded_size<paint_drone_msgs::srv::StartMission_Response>::value
  >
{
};

template<>
struct is_service<paint_drone_msgs::srv::StartMission>
  : std::true_type
{
};

template<>
struct is_service_request<paint_drone_msgs::srv::StartMission_Request>
  : std::true_type
{
};

template<>
struct is_service_response<paint_drone_msgs::srv::StartMission_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__TRAITS_HPP_
