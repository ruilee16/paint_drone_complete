// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/msg/spray_event.hpp"


#ifndef PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__BUILDER_HPP_
#define PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "paint_drone_msgs/msg/detail/spray_event__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace paint_drone_msgs
{

namespace msg
{

namespace builder
{

class Init_SprayEvent_notes
{
public:
  explicit Init_SprayEvent_notes(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  ::paint_drone_msgs::msg::SprayEvent notes(::paint_drone_msgs::msg::SprayEvent::_notes_type arg)
  {
    msg_.notes = std::move(arg);
    return std::move(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_success
{
public:
  explicit Init_SprayEvent_success(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  Init_SprayEvent_notes success(::paint_drone_msgs::msg::SprayEvent::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_SprayEvent_notes(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_duration_sec
{
public:
  explicit Init_SprayEvent_duration_sec(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  Init_SprayEvent_success duration_sec(::paint_drone_msgs::msg::SprayEvent::_duration_sec_type arg)
  {
    msg_.duration_sec = std::move(arg);
    return Init_SprayEvent_success(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_pos_z
{
public:
  explicit Init_SprayEvent_pos_z(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  Init_SprayEvent_duration_sec pos_z(::paint_drone_msgs::msg::SprayEvent::_pos_z_type arg)
  {
    msg_.pos_z = std::move(arg);
    return Init_SprayEvent_duration_sec(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_pos_y
{
public:
  explicit Init_SprayEvent_pos_y(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  Init_SprayEvent_pos_z pos_y(::paint_drone_msgs::msg::SprayEvent::_pos_y_type arg)
  {
    msg_.pos_y = std::move(arg);
    return Init_SprayEvent_pos_z(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_pos_x
{
public:
  explicit Init_SprayEvent_pos_x(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  Init_SprayEvent_pos_y pos_x(::paint_drone_msgs::msg::SprayEvent::_pos_x_type arg)
  {
    msg_.pos_x = std::move(arg);
    return Init_SprayEvent_pos_y(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_wall_id
{
public:
  explicit Init_SprayEvent_wall_id(::paint_drone_msgs::msg::SprayEvent & msg)
  : msg_(msg)
  {}
  Init_SprayEvent_pos_x wall_id(::paint_drone_msgs::msg::SprayEvent::_wall_id_type arg)
  {
    msg_.wall_id = std::move(arg);
    return Init_SprayEvent_pos_x(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

class Init_SprayEvent_header
{
public:
  Init_SprayEvent_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SprayEvent_wall_id header(::paint_drone_msgs::msg::SprayEvent::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_SprayEvent_wall_id(msg_);
  }

private:
  ::paint_drone_msgs::msg::SprayEvent msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::paint_drone_msgs::msg::SprayEvent>()
{
  return paint_drone_msgs::msg::builder::Init_SprayEvent_header();
}

}  // namespace paint_drone_msgs

#endif  // PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__BUILDER_HPP_
