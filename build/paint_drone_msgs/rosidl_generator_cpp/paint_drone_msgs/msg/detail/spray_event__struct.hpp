// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/msg/spray_event.hpp"


#ifndef PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__STRUCT_HPP_
#define PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__paint_drone_msgs__msg__SprayEvent __attribute__((deprecated))
#else
# define DEPRECATED__paint_drone_msgs__msg__SprayEvent __declspec(deprecated)
#endif

namespace paint_drone_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct SprayEvent_
{
  using Type = SprayEvent_<ContainerAllocator>;

  explicit SprayEvent_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->wall_id = "";
      this->pos_x = 0.0f;
      this->pos_y = 0.0f;
      this->pos_z = 0.0f;
      this->duration_sec = 0.0f;
      this->success = false;
      this->notes = "";
    }
  }

  explicit SprayEvent_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    wall_id(_alloc),
    notes(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->wall_id = "";
      this->pos_x = 0.0f;
      this->pos_y = 0.0f;
      this->pos_z = 0.0f;
      this->duration_sec = 0.0f;
      this->success = false;
      this->notes = "";
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _wall_id_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _wall_id_type wall_id;
  using _pos_x_type =
    float;
  _pos_x_type pos_x;
  using _pos_y_type =
    float;
  _pos_y_type pos_y;
  using _pos_z_type =
    float;
  _pos_z_type pos_z;
  using _duration_sec_type =
    float;
  _duration_sec_type duration_sec;
  using _success_type =
    bool;
  _success_type success;
  using _notes_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _notes_type notes;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__wall_id(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->wall_id = _arg;
    return *this;
  }
  Type & set__pos_x(
    const float & _arg)
  {
    this->pos_x = _arg;
    return *this;
  }
  Type & set__pos_y(
    const float & _arg)
  {
    this->pos_y = _arg;
    return *this;
  }
  Type & set__pos_z(
    const float & _arg)
  {
    this->pos_z = _arg;
    return *this;
  }
  Type & set__duration_sec(
    const float & _arg)
  {
    this->duration_sec = _arg;
    return *this;
  }
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__notes(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->notes = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    paint_drone_msgs::msg::SprayEvent_<ContainerAllocator> *;
  using ConstRawPtr =
    const paint_drone_msgs::msg::SprayEvent_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      paint_drone_msgs::msg::SprayEvent_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      paint_drone_msgs::msg::SprayEvent_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__paint_drone_msgs__msg__SprayEvent
    std::shared_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__paint_drone_msgs__msg__SprayEvent
    std::shared_ptr<paint_drone_msgs::msg::SprayEvent_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SprayEvent_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->wall_id != other.wall_id) {
      return false;
    }
    if (this->pos_x != other.pos_x) {
      return false;
    }
    if (this->pos_y != other.pos_y) {
      return false;
    }
    if (this->pos_z != other.pos_z) {
      return false;
    }
    if (this->duration_sec != other.duration_sec) {
      return false;
    }
    if (this->success != other.success) {
      return false;
    }
    if (this->notes != other.notes) {
      return false;
    }
    return true;
  }
  bool operator!=(const SprayEvent_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SprayEvent_

// alias to use template instance with default allocator
using SprayEvent =
  paint_drone_msgs::msg::SprayEvent_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace paint_drone_msgs

#endif  // PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__STRUCT_HPP_
