// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/msg/spray_event.h"


#ifndef PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__STRUCT_H_
#define PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'wall_id'
// Member 'notes'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/SprayEvent in the package paint_drone_msgs.
/**
  * paint_drone_msgs/msg/SprayEvent.msg
  * Published each time the drone completes a spray action.
 */
typedef struct paint_drone_msgs__msg__SprayEvent
{
  /// timestamp + frame_id
  std_msgs__msg__Header header;
  /// identifier for the wall that was sprayed
  rosidl_runtime_c__String wall_id;
  /// drone X position at spray time (meters, NED local)
  float pos_x;
  /// drone Y position at spray time
  float pos_y;
  /// drone Z position at spray time
  float pos_z;
  /// how long the spray was active
  float duration_sec;
  /// true if spray completed without abort
  bool success;
  /// optional free-text (color, pattern, etc.)
  rosidl_runtime_c__String notes;
} paint_drone_msgs__msg__SprayEvent;

// Struct for a sequence of paint_drone_msgs__msg__SprayEvent.
typedef struct paint_drone_msgs__msg__SprayEvent__Sequence
{
  paint_drone_msgs__msg__SprayEvent * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} paint_drone_msgs__msg__SprayEvent__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__STRUCT_H_
