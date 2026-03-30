// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice

#include "paint_drone_msgs/msg/detail/spray_event__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_type_hash_t *
paint_drone_msgs__msg__SprayEvent__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x8d, 0x83, 0xa6, 0x08, 0xcc, 0x04, 0xc3, 0xf2,
      0xf3, 0xc3, 0x14, 0xbf, 0xc2, 0x6f, 0xc4, 0xa4,
      0xad, 0xc3, 0xb2, 0xb4, 0x27, 0x4c, 0x9b, 0x17,
      0x60, 0xe7, 0x3d, 0x74, 0xab, 0xe8, 0xfb, 0xb9,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types
#include "builtin_interfaces/msg/detail/time__functions.h"
#include "std_msgs/msg/detail/header__functions.h"

// Hashes for external referenced types
#ifndef NDEBUG
static const rosidl_type_hash_t builtin_interfaces__msg__Time__EXPECTED_HASH = {1, {
    0xb1, 0x06, 0x23, 0x5e, 0x25, 0xa4, 0xc5, 0xed,
    0x35, 0x09, 0x8a, 0xa0, 0xa6, 0x1a, 0x3e, 0xe9,
    0xc9, 0xb1, 0x8d, 0x19, 0x7f, 0x39, 0x8b, 0x0e,
    0x42, 0x06, 0xce, 0xa9, 0xac, 0xf9, 0xc1, 0x97,
  }};
static const rosidl_type_hash_t std_msgs__msg__Header__EXPECTED_HASH = {1, {
    0xf4, 0x9f, 0xb3, 0xae, 0x2c, 0xf0, 0x70, 0xf7,
    0x93, 0x64, 0x5f, 0xf7, 0x49, 0x68, 0x3a, 0xc6,
    0xb0, 0x62, 0x03, 0xe4, 0x1c, 0x89, 0x1e, 0x17,
    0x70, 0x1b, 0x1c, 0xb5, 0x97, 0xce, 0x6a, 0x01,
  }};
#endif

static char paint_drone_msgs__msg__SprayEvent__TYPE_NAME[] = "paint_drone_msgs/msg/SprayEvent";
static char builtin_interfaces__msg__Time__TYPE_NAME[] = "builtin_interfaces/msg/Time";
static char std_msgs__msg__Header__TYPE_NAME[] = "std_msgs/msg/Header";

// Define type names, field names, and default values
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__header[] = "header";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__wall_id[] = "wall_id";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__pos_x[] = "pos_x";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__pos_y[] = "pos_y";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__pos_z[] = "pos_z";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__duration_sec[] = "duration_sec";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__success[] = "success";
static char paint_drone_msgs__msg__SprayEvent__FIELD_NAME__notes[] = "notes";

static rosidl_runtime_c__type_description__Field paint_drone_msgs__msg__SprayEvent__FIELDS[] = {
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__header, 6, 6},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {std_msgs__msg__Header__TYPE_NAME, 19, 19},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__wall_id, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_STRING,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__pos_x, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__pos_y, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__pos_z, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__duration_sec, 12, 12},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__success, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_BOOLEAN,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {paint_drone_msgs__msg__SprayEvent__FIELD_NAME__notes, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_STRING,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription paint_drone_msgs__msg__SprayEvent__REFERENCED_TYPE_DESCRIPTIONS[] = {
  {
    {builtin_interfaces__msg__Time__TYPE_NAME, 27, 27},
    {NULL, 0, 0},
  },
  {
    {std_msgs__msg__Header__TYPE_NAME, 19, 19},
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
paint_drone_msgs__msg__SprayEvent__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {paint_drone_msgs__msg__SprayEvent__TYPE_NAME, 31, 31},
      {paint_drone_msgs__msg__SprayEvent__FIELDS, 8, 8},
    },
    {paint_drone_msgs__msg__SprayEvent__REFERENCED_TYPE_DESCRIPTIONS, 2, 2},
  };
  if (!constructed) {
    assert(0 == memcmp(&builtin_interfaces__msg__Time__EXPECTED_HASH, builtin_interfaces__msg__Time__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[0].fields = builtin_interfaces__msg__Time__get_type_description(NULL)->type_description.fields;
    assert(0 == memcmp(&std_msgs__msg__Header__EXPECTED_HASH, std_msgs__msg__Header__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[1].fields = std_msgs__msg__Header__get_type_description(NULL)->type_description.fields;
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# paint_drone_msgs/msg/SprayEvent.msg\n"
  "# Published each time the drone completes a spray action.\n"
  "\n"
  "std_msgs/Header header   # timestamp + frame_id\n"
  "\n"
  "string wall_id           # identifier for the wall that was sprayed\n"
  "float32 pos_x            # drone X position at spray time (meters, NED local)\n"
  "float32 pos_y            # drone Y position at spray time\n"
  "float32 pos_z            # drone Z position at spray time\n"
  "float32 duration_sec     # how long the spray was active\n"
  "bool success             # true if spray completed without abort\n"
  "string notes             # optional free-text (color, pattern, etc.)";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
paint_drone_msgs__msg__SprayEvent__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {paint_drone_msgs__msg__SprayEvent__TYPE_NAME, 31, 31},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 599, 599},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
paint_drone_msgs__msg__SprayEvent__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[3];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 3, 3};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *paint_drone_msgs__msg__SprayEvent__get_individual_type_description_source(NULL),
    sources[1] = *builtin_interfaces__msg__Time__get_individual_type_description_source(NULL);
    sources[2] = *std_msgs__msg__Header__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}
