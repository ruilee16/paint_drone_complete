// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from paint_drone_msgs:srv/StartMission.idl
// generated code does not contain a copyright notice

#include "paint_drone_msgs/srv/detail/start_mission__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_type_hash_t *
paint_drone_msgs__srv__StartMission__get_type_hash(
  const rosidl_service_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xeb, 0xee, 0x69, 0xa3, 0xa1, 0x01, 0x52, 0xd5,
      0xc0, 0x89, 0x45, 0x3d, 0x06, 0x54, 0xf4, 0x34,
      0xc3, 0xad, 0x36, 0x69, 0xc5, 0x8f, 0x5f, 0x85,
      0x57, 0x0f, 0xc9, 0xf4, 0x49, 0xea, 0x84, 0x43,
    }};
  return &hash;
}

ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_type_hash_t *
paint_drone_msgs__srv__StartMission_Request__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xaf, 0x39, 0x26, 0x0c, 0xa6, 0xfd, 0x5e, 0xb8,
      0x85, 0x3b, 0x6f, 0xf7, 0x0c, 0xff, 0xa9, 0x3d,
      0xa9, 0x43, 0x3b, 0xef, 0x56, 0xea, 0x40, 0x94,
      0xe5, 0x04, 0xe3, 0xa3, 0x89, 0x11, 0x4c, 0x56,
    }};
  return &hash;
}

ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_type_hash_t *
paint_drone_msgs__srv__StartMission_Response__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xc8, 0x48, 0xa5, 0x53, 0x36, 0xbc, 0xfe, 0xd4,
      0x48, 0x4b, 0xe1, 0x97, 0x43, 0xde, 0xe4, 0x1b,
      0x7d, 0x85, 0xa8, 0xbb, 0x2f, 0xca, 0xb5, 0x7b,
      0x5f, 0x77, 0x11, 0x8d, 0x1e, 0x09, 0x84, 0x8b,
    }};
  return &hash;
}

ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_type_hash_t *
paint_drone_msgs__srv__StartMission_Event__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xd5, 0x93, 0x65, 0xf5, 0x79, 0xf0, 0xb2, 0x63,
      0x35, 0x99, 0x01, 0xb1, 0x3c, 0xc3, 0x40, 0xe2,
      0xef, 0x05, 0xf7, 0x8e, 0x99, 0xba, 0xec, 0x24,
      0x70, 0x7e, 0xfd, 0x16, 0x18, 0x79, 0xb3, 0x85,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types
#include "builtin_interfaces/msg/detail/time__functions.h"
#include "service_msgs/msg/detail/service_event_info__functions.h"

// Hashes for external referenced types
#ifndef NDEBUG
static const rosidl_type_hash_t builtin_interfaces__msg__Time__EXPECTED_HASH = {1, {
    0xb1, 0x06, 0x23, 0x5e, 0x25, 0xa4, 0xc5, 0xed,
    0x35, 0x09, 0x8a, 0xa0, 0xa6, 0x1a, 0x3e, 0xe9,
    0xc9, 0xb1, 0x8d, 0x19, 0x7f, 0x39, 0x8b, 0x0e,
    0x42, 0x06, 0xce, 0xa9, 0xac, 0xf9, 0xc1, 0x97,
  }};
static const rosidl_type_hash_t service_msgs__msg__ServiceEventInfo__EXPECTED_HASH = {1, {
    0x41, 0xbc, 0xbb, 0xe0, 0x7a, 0x75, 0xc9, 0xb5,
    0x2b, 0xc9, 0x6b, 0xfd, 0x5c, 0x24, 0xd7, 0xf0,
    0xfc, 0x0a, 0x08, 0xc0, 0xcb, 0x79, 0x21, 0xb3,
    0x37, 0x3c, 0x57, 0x32, 0x34, 0x5a, 0x6f, 0x45,
  }};
#endif

static char paint_drone_msgs__srv__StartMission__TYPE_NAME[] = "paint_drone_msgs/srv/StartMission";
static char builtin_interfaces__msg__Time__TYPE_NAME[] = "builtin_interfaces/msg/Time";
static char paint_drone_msgs__srv__StartMission_Event__TYPE_NAME[] = "paint_drone_msgs/srv/StartMission_Event";
static char paint_drone_msgs__srv__StartMission_Request__TYPE_NAME[] = "paint_drone_msgs/srv/StartMission_Request";
static char paint_drone_msgs__srv__StartMission_Response__TYPE_NAME[] = "paint_drone_msgs/srv/StartMission_Response";
static char service_msgs__msg__ServiceEventInfo__TYPE_NAME[] = "service_msgs/msg/ServiceEventInfo";

// Define type names, field names, and default values
static char paint_drone_msgs__srv__StartMission__FIELD_NAME__request_message[] = "request_message";
static char paint_drone_msgs__srv__StartMission__FIELD_NAME__response_message[] = "response_message";
static char paint_drone_msgs__srv__StartMission__FIELD_NAME__event_message[] = "event_message";

static rosidl_runtime_c__type_description__Field paint_drone_msgs__srv__StartMission__FIELDS[] = {
  {
    {paint_drone_msgs__srv__StartMission__FIELD_NAME__request_message, 15, 15},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {paint_drone_msgs__srv__StartMission_Request__TYPE_NAME, 41, 41},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission__FIELD_NAME__response_message, 16, 16},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {paint_drone_msgs__srv__StartMission_Response__TYPE_NAME, 42, 42},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission__FIELD_NAME__event_message, 13, 13},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {paint_drone_msgs__srv__StartMission_Event__TYPE_NAME, 39, 39},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription paint_drone_msgs__srv__StartMission__REFERENCED_TYPE_DESCRIPTIONS[] = {
  {
    {builtin_interfaces__msg__Time__TYPE_NAME, 27, 27},
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Event__TYPE_NAME, 39, 39},
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Request__TYPE_NAME, 41, 41},
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Response__TYPE_NAME, 42, 42},
    {NULL, 0, 0},
  },
  {
    {service_msgs__msg__ServiceEventInfo__TYPE_NAME, 33, 33},
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
paint_drone_msgs__srv__StartMission__get_type_description(
  const rosidl_service_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {paint_drone_msgs__srv__StartMission__TYPE_NAME, 33, 33},
      {paint_drone_msgs__srv__StartMission__FIELDS, 3, 3},
    },
    {paint_drone_msgs__srv__StartMission__REFERENCED_TYPE_DESCRIPTIONS, 5, 5},
  };
  if (!constructed) {
    assert(0 == memcmp(&builtin_interfaces__msg__Time__EXPECTED_HASH, builtin_interfaces__msg__Time__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[0].fields = builtin_interfaces__msg__Time__get_type_description(NULL)->type_description.fields;
    description.referenced_type_descriptions.data[1].fields = paint_drone_msgs__srv__StartMission_Event__get_type_description(NULL)->type_description.fields;
    description.referenced_type_descriptions.data[2].fields = paint_drone_msgs__srv__StartMission_Request__get_type_description(NULL)->type_description.fields;
    description.referenced_type_descriptions.data[3].fields = paint_drone_msgs__srv__StartMission_Response__get_type_description(NULL)->type_description.fields;
    assert(0 == memcmp(&service_msgs__msg__ServiceEventInfo__EXPECTED_HASH, service_msgs__msg__ServiceEventInfo__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[4].fields = service_msgs__msg__ServiceEventInfo__get_type_description(NULL)->type_description.fields;
    constructed = true;
  }
  return &description;
}
// Define type names, field names, and default values
static char paint_drone_msgs__srv__StartMission_Request__FIELD_NAME__target_wall[] = "target_wall";
static char paint_drone_msgs__srv__StartMission_Request__FIELD_NAME__spray_duration[] = "spray_duration";
static char paint_drone_msgs__srv__StartMission_Request__FIELD_NAME__color[] = "color";

static rosidl_runtime_c__type_description__Field paint_drone_msgs__srv__StartMission_Request__FIELDS[] = {
  {
    {paint_drone_msgs__srv__StartMission_Request__FIELD_NAME__target_wall, 11, 11},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_STRING,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Request__FIELD_NAME__spray_duration, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Request__FIELD_NAME__color, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_STRING,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
paint_drone_msgs__srv__StartMission_Request__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {paint_drone_msgs__srv__StartMission_Request__TYPE_NAME, 41, 41},
      {paint_drone_msgs__srv__StartMission_Request__FIELDS, 3, 3},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}
// Define type names, field names, and default values
static char paint_drone_msgs__srv__StartMission_Response__FIELD_NAME__accepted[] = "accepted";
static char paint_drone_msgs__srv__StartMission_Response__FIELD_NAME__message[] = "message";

static rosidl_runtime_c__type_description__Field paint_drone_msgs__srv__StartMission_Response__FIELDS[] = {
  {
    {paint_drone_msgs__srv__StartMission_Response__FIELD_NAME__accepted, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Response__FIELD_NAME__message, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_STRING,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
paint_drone_msgs__srv__StartMission_Response__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {paint_drone_msgs__srv__StartMission_Response__TYPE_NAME, 42, 42},
      {paint_drone_msgs__srv__StartMission_Response__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}
// Define type names, field names, and default values
static char paint_drone_msgs__srv__StartMission_Event__FIELD_NAME__info[] = "info";
static char paint_drone_msgs__srv__StartMission_Event__FIELD_NAME__request[] = "request";
static char paint_drone_msgs__srv__StartMission_Event__FIELD_NAME__response[] = "response";

static rosidl_runtime_c__type_description__Field paint_drone_msgs__srv__StartMission_Event__FIELDS[] = {
  {
    {paint_drone_msgs__srv__StartMission_Event__FIELD_NAME__info, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {service_msgs__msg__ServiceEventInfo__TYPE_NAME, 33, 33},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Event__FIELD_NAME__request, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE_BOUNDED_SEQUENCE,
      1,
      0,
      {paint_drone_msgs__srv__StartMission_Request__TYPE_NAME, 41, 41},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Event__FIELD_NAME__response, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE_BOUNDED_SEQUENCE,
      1,
      0,
      {paint_drone_msgs__srv__StartMission_Response__TYPE_NAME, 42, 42},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription paint_drone_msgs__srv__StartMission_Event__REFERENCED_TYPE_DESCRIPTIONS[] = {
  {
    {builtin_interfaces__msg__Time__TYPE_NAME, 27, 27},
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Request__TYPE_NAME, 41, 41},
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__srv__StartMission_Response__TYPE_NAME, 42, 42},
    {NULL, 0, 0},
  },
  {
    {service_msgs__msg__ServiceEventInfo__TYPE_NAME, 33, 33},
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
paint_drone_msgs__srv__StartMission_Event__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {paint_drone_msgs__srv__StartMission_Event__TYPE_NAME, 39, 39},
      {paint_drone_msgs__srv__StartMission_Event__FIELDS, 3, 3},
    },
    {paint_drone_msgs__srv__StartMission_Event__REFERENCED_TYPE_DESCRIPTIONS, 4, 4},
  };
  if (!constructed) {
    assert(0 == memcmp(&builtin_interfaces__msg__Time__EXPECTED_HASH, builtin_interfaces__msg__Time__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[0].fields = builtin_interfaces__msg__Time__get_type_description(NULL)->type_description.fields;
    description.referenced_type_descriptions.data[1].fields = paint_drone_msgs__srv__StartMission_Request__get_type_description(NULL)->type_description.fields;
    description.referenced_type_descriptions.data[2].fields = paint_drone_msgs__srv__StartMission_Response__get_type_description(NULL)->type_description.fields;
    assert(0 == memcmp(&service_msgs__msg__ServiceEventInfo__EXPECTED_HASH, service_msgs__msg__ServiceEventInfo__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[3].fields = service_msgs__msg__ServiceEventInfo__get_type_description(NULL)->type_description.fields;
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# paint_drone_msgs/srv/StartMission.srv\n"
  "# Called by the user (CLI or GUI) to kick off an autonomous painting mission.\n"
  "\n"
  "string target_wall       # logical wall name: 'north', 'south', 'east', 'west'\n"
  "float32 spray_duration   # seconds to spray (0 = use default from params)\n"
  "string color             # optional: color label for logging (e.g. 'red')\n"
  "---\n"
  "bool accepted            # true if mission was queued\n"
  "string message           # human-readable status message";

static char srv_encoding[] = "srv";
static char implicit_encoding[] = "implicit";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
paint_drone_msgs__srv__StartMission__get_individual_type_description_source(
  const rosidl_service_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {paint_drone_msgs__srv__StartMission__TYPE_NAME, 33, 33},
    {srv_encoding, 3, 3},
    {toplevel_type_raw_source, 461, 461},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource *
paint_drone_msgs__srv__StartMission_Request__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {paint_drone_msgs__srv__StartMission_Request__TYPE_NAME, 41, 41},
    {implicit_encoding, 8, 8},
    {NULL, 0, 0},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource *
paint_drone_msgs__srv__StartMission_Response__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {paint_drone_msgs__srv__StartMission_Response__TYPE_NAME, 42, 42},
    {implicit_encoding, 8, 8},
    {NULL, 0, 0},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource *
paint_drone_msgs__srv__StartMission_Event__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {paint_drone_msgs__srv__StartMission_Event__TYPE_NAME, 39, 39},
    {implicit_encoding, 8, 8},
    {NULL, 0, 0},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
paint_drone_msgs__srv__StartMission__get_type_description_sources(
  const rosidl_service_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[6];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 6, 6};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *paint_drone_msgs__srv__StartMission__get_individual_type_description_source(NULL),
    sources[1] = *builtin_interfaces__msg__Time__get_individual_type_description_source(NULL);
    sources[2] = *paint_drone_msgs__srv__StartMission_Event__get_individual_type_description_source(NULL);
    sources[3] = *paint_drone_msgs__srv__StartMission_Request__get_individual_type_description_source(NULL);
    sources[4] = *paint_drone_msgs__srv__StartMission_Response__get_individual_type_description_source(NULL);
    sources[5] = *service_msgs__msg__ServiceEventInfo__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
paint_drone_msgs__srv__StartMission_Request__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *paint_drone_msgs__srv__StartMission_Request__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
paint_drone_msgs__srv__StartMission_Response__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *paint_drone_msgs__srv__StartMission_Response__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
paint_drone_msgs__srv__StartMission_Event__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[5];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 5, 5};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *paint_drone_msgs__srv__StartMission_Event__get_individual_type_description_source(NULL),
    sources[1] = *builtin_interfaces__msg__Time__get_individual_type_description_source(NULL);
    sources[2] = *paint_drone_msgs__srv__StartMission_Request__get_individual_type_description_source(NULL);
    sources[3] = *paint_drone_msgs__srv__StartMission_Response__get_individual_type_description_source(NULL);
    sources[4] = *service_msgs__msg__ServiceEventInfo__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}
