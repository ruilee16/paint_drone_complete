// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from paint_drone_msgs:srv/StartMission.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/srv/start_mission.hpp"


#ifndef PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__BUILDER_HPP_
#define PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "paint_drone_msgs/srv/detail/start_mission__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace paint_drone_msgs
{

namespace srv
{

namespace builder
{

class Init_StartMission_Request_color
{
public:
  explicit Init_StartMission_Request_color(::paint_drone_msgs::srv::StartMission_Request & msg)
  : msg_(msg)
  {}
  ::paint_drone_msgs::srv::StartMission_Request color(::paint_drone_msgs::srv::StartMission_Request::_color_type arg)
  {
    msg_.color = std::move(arg);
    return std::move(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Request msg_;
};

class Init_StartMission_Request_spray_duration
{
public:
  explicit Init_StartMission_Request_spray_duration(::paint_drone_msgs::srv::StartMission_Request & msg)
  : msg_(msg)
  {}
  Init_StartMission_Request_color spray_duration(::paint_drone_msgs::srv::StartMission_Request::_spray_duration_type arg)
  {
    msg_.spray_duration = std::move(arg);
    return Init_StartMission_Request_color(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Request msg_;
};

class Init_StartMission_Request_target_wall
{
public:
  Init_StartMission_Request_target_wall()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StartMission_Request_spray_duration target_wall(::paint_drone_msgs::srv::StartMission_Request::_target_wall_type arg)
  {
    msg_.target_wall = std::move(arg);
    return Init_StartMission_Request_spray_duration(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::paint_drone_msgs::srv::StartMission_Request>()
{
  return paint_drone_msgs::srv::builder::Init_StartMission_Request_target_wall();
}

}  // namespace paint_drone_msgs


namespace paint_drone_msgs
{

namespace srv
{

namespace builder
{

class Init_StartMission_Response_message
{
public:
  explicit Init_StartMission_Response_message(::paint_drone_msgs::srv::StartMission_Response & msg)
  : msg_(msg)
  {}
  ::paint_drone_msgs::srv::StartMission_Response message(::paint_drone_msgs::srv::StartMission_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Response msg_;
};

class Init_StartMission_Response_accepted
{
public:
  Init_StartMission_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StartMission_Response_message accepted(::paint_drone_msgs::srv::StartMission_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_StartMission_Response_message(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::paint_drone_msgs::srv::StartMission_Response>()
{
  return paint_drone_msgs::srv::builder::Init_StartMission_Response_accepted();
}

}  // namespace paint_drone_msgs


namespace paint_drone_msgs
{

namespace srv
{

namespace builder
{

class Init_StartMission_Event_response
{
public:
  explicit Init_StartMission_Event_response(::paint_drone_msgs::srv::StartMission_Event & msg)
  : msg_(msg)
  {}
  ::paint_drone_msgs::srv::StartMission_Event response(::paint_drone_msgs::srv::StartMission_Event::_response_type arg)
  {
    msg_.response = std::move(arg);
    return std::move(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Event msg_;
};

class Init_StartMission_Event_request
{
public:
  explicit Init_StartMission_Event_request(::paint_drone_msgs::srv::StartMission_Event & msg)
  : msg_(msg)
  {}
  Init_StartMission_Event_response request(::paint_drone_msgs::srv::StartMission_Event::_request_type arg)
  {
    msg_.request = std::move(arg);
    return Init_StartMission_Event_response(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Event msg_;
};

class Init_StartMission_Event_info
{
public:
  Init_StartMission_Event_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_StartMission_Event_request info(::paint_drone_msgs::srv::StartMission_Event::_info_type arg)
  {
    msg_.info = std::move(arg);
    return Init_StartMission_Event_request(msg_);
  }

private:
  ::paint_drone_msgs::srv::StartMission_Event msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::paint_drone_msgs::srv::StartMission_Event>()
{
  return paint_drone_msgs::srv::builder::Init_StartMission_Event_info();
}

}  // namespace paint_drone_msgs

#endif  // PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__BUILDER_HPP_
