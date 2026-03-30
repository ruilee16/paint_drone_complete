// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from paint_drone_msgs:srv/StartMission.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/srv/start_mission.h"


#ifndef PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__STRUCT_H_
#define PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'target_wall'
// Member 'color'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/StartMission in the package paint_drone_msgs.
typedef struct paint_drone_msgs__srv__StartMission_Request
{
  /// logical wall name: 'north', 'south', 'east', 'west'
  rosidl_runtime_c__String target_wall;
  /// seconds to spray (0 = use default from params)
  float spray_duration;
  /// optional: color label for logging (e.g. 'red')
  rosidl_runtime_c__String color;
} paint_drone_msgs__srv__StartMission_Request;

// Struct for a sequence of paint_drone_msgs__srv__StartMission_Request.
typedef struct paint_drone_msgs__srv__StartMission_Request__Sequence
{
  paint_drone_msgs__srv__StartMission_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} paint_drone_msgs__srv__StartMission_Request__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'message'
// already included above
// #include "rosidl_runtime_c/string.h"

/// Struct defined in srv/StartMission in the package paint_drone_msgs.
typedef struct paint_drone_msgs__srv__StartMission_Response
{
  /// true if mission was queued
  bool accepted;
  /// human-readable status message
  rosidl_runtime_c__String message;
} paint_drone_msgs__srv__StartMission_Response;

// Struct for a sequence of paint_drone_msgs__srv__StartMission_Response.
typedef struct paint_drone_msgs__srv__StartMission_Response__Sequence
{
  paint_drone_msgs__srv__StartMission_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} paint_drone_msgs__srv__StartMission_Response__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'info'
#include "service_msgs/msg/detail/service_event_info__struct.h"

// constants for array fields with an upper bound
// request
enum
{
  paint_drone_msgs__srv__StartMission_Event__request__MAX_SIZE = 1
};
// response
enum
{
  paint_drone_msgs__srv__StartMission_Event__response__MAX_SIZE = 1
};

/// Struct defined in srv/StartMission in the package paint_drone_msgs.
typedef struct paint_drone_msgs__srv__StartMission_Event
{
  service_msgs__msg__ServiceEventInfo info;
  paint_drone_msgs__srv__StartMission_Request__Sequence request;
  paint_drone_msgs__srv__StartMission_Response__Sequence response;
} paint_drone_msgs__srv__StartMission_Event;

// Struct for a sequence of paint_drone_msgs__srv__StartMission_Event.
typedef struct paint_drone_msgs__srv__StartMission_Event__Sequence
{
  paint_drone_msgs__srv__StartMission_Event * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} paint_drone_msgs__srv__StartMission_Event__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // PAINT_DRONE_MSGS__SRV__DETAIL__START_MISSION__STRUCT_H_
