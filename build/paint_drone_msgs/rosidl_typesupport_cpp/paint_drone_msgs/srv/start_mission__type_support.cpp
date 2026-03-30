// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from paint_drone_msgs:srv/StartMission.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "paint_drone_msgs/srv/detail/start_mission__functions.h"
#include "paint_drone_msgs/srv/detail/start_mission__struct.hpp"
#include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace paint_drone_msgs
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _StartMission_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _StartMission_Request_type_support_ids_t;

static const _StartMission_Request_type_support_ids_t _StartMission_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _StartMission_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _StartMission_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _StartMission_Request_type_support_symbol_names_t _StartMission_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, paint_drone_msgs, srv, StartMission_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, paint_drone_msgs, srv, StartMission_Request)),
  }
};

typedef struct _StartMission_Request_type_support_data_t
{
  void * data[2];
} _StartMission_Request_type_support_data_t;

static _StartMission_Request_type_support_data_t _StartMission_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _StartMission_Request_message_typesupport_map = {
  2,
  "paint_drone_msgs",
  &_StartMission_Request_message_typesupport_ids.typesupport_identifier[0],
  &_StartMission_Request_message_typesupport_symbol_names.symbol_name[0],
  &_StartMission_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t StartMission_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_StartMission_Request_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
  &paint_drone_msgs__srv__StartMission_Request__get_type_hash,
  &paint_drone_msgs__srv__StartMission_Request__get_type_description,
  &paint_drone_msgs__srv__StartMission_Request__get_type_description_sources,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Request>()
{
  return &::paint_drone_msgs::srv::rosidl_typesupport_cpp::StartMission_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, paint_drone_msgs, srv, StartMission_Request)() {
  return get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Request>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "paint_drone_msgs/srv/detail/start_mission__functions.h"
// already included above
// #include "paint_drone_msgs/srv/detail/start_mission__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace paint_drone_msgs
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _StartMission_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _StartMission_Response_type_support_ids_t;

static const _StartMission_Response_type_support_ids_t _StartMission_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _StartMission_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _StartMission_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _StartMission_Response_type_support_symbol_names_t _StartMission_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, paint_drone_msgs, srv, StartMission_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, paint_drone_msgs, srv, StartMission_Response)),
  }
};

typedef struct _StartMission_Response_type_support_data_t
{
  void * data[2];
} _StartMission_Response_type_support_data_t;

static _StartMission_Response_type_support_data_t _StartMission_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _StartMission_Response_message_typesupport_map = {
  2,
  "paint_drone_msgs",
  &_StartMission_Response_message_typesupport_ids.typesupport_identifier[0],
  &_StartMission_Response_message_typesupport_symbol_names.symbol_name[0],
  &_StartMission_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t StartMission_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_StartMission_Response_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
  &paint_drone_msgs__srv__StartMission_Response__get_type_hash,
  &paint_drone_msgs__srv__StartMission_Response__get_type_description,
  &paint_drone_msgs__srv__StartMission_Response__get_type_description_sources,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Response>()
{
  return &::paint_drone_msgs::srv::rosidl_typesupport_cpp::StartMission_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, paint_drone_msgs, srv, StartMission_Response)() {
  return get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Response>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "paint_drone_msgs/srv/detail/start_mission__functions.h"
// already included above
// #include "paint_drone_msgs/srv/detail/start_mission__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace paint_drone_msgs
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _StartMission_Event_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _StartMission_Event_type_support_ids_t;

static const _StartMission_Event_type_support_ids_t _StartMission_Event_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _StartMission_Event_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _StartMission_Event_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _StartMission_Event_type_support_symbol_names_t _StartMission_Event_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, paint_drone_msgs, srv, StartMission_Event)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, paint_drone_msgs, srv, StartMission_Event)),
  }
};

typedef struct _StartMission_Event_type_support_data_t
{
  void * data[2];
} _StartMission_Event_type_support_data_t;

static _StartMission_Event_type_support_data_t _StartMission_Event_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _StartMission_Event_message_typesupport_map = {
  2,
  "paint_drone_msgs",
  &_StartMission_Event_message_typesupport_ids.typesupport_identifier[0],
  &_StartMission_Event_message_typesupport_symbol_names.symbol_name[0],
  &_StartMission_Event_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t StartMission_Event_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_StartMission_Event_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
  &paint_drone_msgs__srv__StartMission_Event__get_type_hash,
  &paint_drone_msgs__srv__StartMission_Event__get_type_description,
  &paint_drone_msgs__srv__StartMission_Event__get_type_description_sources,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Event>()
{
  return &::paint_drone_msgs::srv::rosidl_typesupport_cpp::StartMission_Event_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, paint_drone_msgs, srv, StartMission_Event)() {
  return get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Event>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
#include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "paint_drone_msgs/srv/detail/start_mission__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/service_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace paint_drone_msgs
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _StartMission_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _StartMission_type_support_ids_t;

static const _StartMission_type_support_ids_t _StartMission_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _StartMission_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _StartMission_type_support_symbol_names_t;
#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _StartMission_type_support_symbol_names_t _StartMission_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, paint_drone_msgs, srv, StartMission)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, paint_drone_msgs, srv, StartMission)),
  }
};

typedef struct _StartMission_type_support_data_t
{
  void * data[2];
} _StartMission_type_support_data_t;

static _StartMission_type_support_data_t _StartMission_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _StartMission_service_typesupport_map = {
  2,
  "paint_drone_msgs",
  &_StartMission_service_typesupport_ids.typesupport_identifier[0],
  &_StartMission_service_typesupport_symbol_names.symbol_name[0],
  &_StartMission_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t StartMission_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_StartMission_service_typesupport_map),
  ::rosidl_typesupport_cpp::get_service_typesupport_handle_function,
  ::rosidl_typesupport_cpp::get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Request>(),
  ::rosidl_typesupport_cpp::get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Response>(),
  ::rosidl_typesupport_cpp::get_message_type_support_handle<paint_drone_msgs::srv::StartMission_Event>(),
  &::rosidl_typesupport_cpp::service_create_event_message<paint_drone_msgs::srv::StartMission>,
  &::rosidl_typesupport_cpp::service_destroy_event_message<paint_drone_msgs::srv::StartMission>,
  &paint_drone_msgs__srv__StartMission__get_type_hash,
  &paint_drone_msgs__srv__StartMission__get_type_description,
  &paint_drone_msgs__srv__StartMission__get_type_description_sources,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace paint_drone_msgs

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
get_service_type_support_handle<paint_drone_msgs::srv::StartMission>()
{
  return &::paint_drone_msgs::srv::rosidl_typesupport_cpp::StartMission_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, paint_drone_msgs, srv, StartMission)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<paint_drone_msgs::srv::StartMission>();
}

#ifdef __cplusplus
}
#endif
