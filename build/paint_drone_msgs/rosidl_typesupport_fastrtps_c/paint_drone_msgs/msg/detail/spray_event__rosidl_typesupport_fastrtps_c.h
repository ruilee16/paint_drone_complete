// generated from rosidl_typesupport_fastrtps_c/resource/idl__rosidl_typesupport_fastrtps_c.h.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice
#ifndef PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
#define PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_


#include <stddef.h>
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "paint_drone_msgs/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "paint_drone_msgs/msg/detail/spray_event__struct.h"
#include "fastcdr/Cdr.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
bool cdr_serialize_paint_drone_msgs__msg__SprayEvent(
  const paint_drone_msgs__msg__SprayEvent * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
bool cdr_deserialize_paint_drone_msgs__msg__SprayEvent(
  eprosima::fastcdr::Cdr &,
  paint_drone_msgs__msg__SprayEvent * ros_message);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
size_t get_serialized_size_paint_drone_msgs__msg__SprayEvent(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
size_t max_serialized_size_paint_drone_msgs__msg__SprayEvent(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
bool cdr_serialize_key_paint_drone_msgs__msg__SprayEvent(
  const paint_drone_msgs__msg__SprayEvent * ros_message,
  eprosima::fastcdr::Cdr & cdr);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
size_t get_serialized_size_key_paint_drone_msgs__msg__SprayEvent(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
size_t max_serialized_size_key_paint_drone_msgs__msg__SprayEvent(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_paint_drone_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, paint_drone_msgs, msg, SprayEvent)();

#ifdef __cplusplus
}
#endif

#endif  // PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__ROSIDL_TYPESUPPORT_FASTRTPS_C_H_
