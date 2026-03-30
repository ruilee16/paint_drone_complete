// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "paint_drone_msgs/msg/spray_event.h"


#ifndef PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__FUNCTIONS_H_
#define PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/action_type_support_struct.h"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_runtime_c/service_type_support_struct.h"
#include "rosidl_runtime_c/type_description/type_description__struct.h"
#include "rosidl_runtime_c/type_description/type_source__struct.h"
#include "rosidl_runtime_c/type_hash.h"
#include "rosidl_runtime_c/visibility_control.h"
#include "paint_drone_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "paint_drone_msgs/msg/detail/spray_event__struct.h"

/// Initialize msg/SprayEvent message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * paint_drone_msgs__msg__SprayEvent
 * )) before or use
 * paint_drone_msgs__msg__SprayEvent__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
bool
paint_drone_msgs__msg__SprayEvent__init(paint_drone_msgs__msg__SprayEvent * msg);

/// Finalize msg/SprayEvent message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
void
paint_drone_msgs__msg__SprayEvent__fini(paint_drone_msgs__msg__SprayEvent * msg);

/// Create msg/SprayEvent message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * paint_drone_msgs__msg__SprayEvent__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
paint_drone_msgs__msg__SprayEvent *
paint_drone_msgs__msg__SprayEvent__create(void);

/// Destroy msg/SprayEvent message.
/**
 * It calls
 * paint_drone_msgs__msg__SprayEvent__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
void
paint_drone_msgs__msg__SprayEvent__destroy(paint_drone_msgs__msg__SprayEvent * msg);

/// Check for msg/SprayEvent message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
bool
paint_drone_msgs__msg__SprayEvent__are_equal(const paint_drone_msgs__msg__SprayEvent * lhs, const paint_drone_msgs__msg__SprayEvent * rhs);

/// Copy a msg/SprayEvent message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
bool
paint_drone_msgs__msg__SprayEvent__copy(
  const paint_drone_msgs__msg__SprayEvent * input,
  paint_drone_msgs__msg__SprayEvent * output);

/// Retrieve pointer to the hash of the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_type_hash_t *
paint_drone_msgs__msg__SprayEvent__get_type_hash(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_runtime_c__type_description__TypeDescription *
paint_drone_msgs__msg__SprayEvent__get_type_description(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the single raw source text that defined this type.
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_runtime_c__type_description__TypeSource *
paint_drone_msgs__msg__SprayEvent__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support);

/// Retrieve pointer to the recursive raw sources that defined the description of this type.
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
const rosidl_runtime_c__type_description__TypeSource__Sequence *
paint_drone_msgs__msg__SprayEvent__get_type_description_sources(
  const rosidl_message_type_support_t * type_support);

/// Initialize array of msg/SprayEvent messages.
/**
 * It allocates the memory for the number of elements and calls
 * paint_drone_msgs__msg__SprayEvent__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
bool
paint_drone_msgs__msg__SprayEvent__Sequence__init(paint_drone_msgs__msg__SprayEvent__Sequence * array, size_t size);

/// Finalize array of msg/SprayEvent messages.
/**
 * It calls
 * paint_drone_msgs__msg__SprayEvent__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
void
paint_drone_msgs__msg__SprayEvent__Sequence__fini(paint_drone_msgs__msg__SprayEvent__Sequence * array);

/// Create array of msg/SprayEvent messages.
/**
 * It allocates the memory for the array and calls
 * paint_drone_msgs__msg__SprayEvent__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
paint_drone_msgs__msg__SprayEvent__Sequence *
paint_drone_msgs__msg__SprayEvent__Sequence__create(size_t size);

/// Destroy array of msg/SprayEvent messages.
/**
 * It calls
 * paint_drone_msgs__msg__SprayEvent__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
void
paint_drone_msgs__msg__SprayEvent__Sequence__destroy(paint_drone_msgs__msg__SprayEvent__Sequence * array);

/// Check for msg/SprayEvent message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
bool
paint_drone_msgs__msg__SprayEvent__Sequence__are_equal(const paint_drone_msgs__msg__SprayEvent__Sequence * lhs, const paint_drone_msgs__msg__SprayEvent__Sequence * rhs);

/// Copy an array of msg/SprayEvent messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_paint_drone_msgs
bool
paint_drone_msgs__msg__SprayEvent__Sequence__copy(
  const paint_drone_msgs__msg__SprayEvent__Sequence * input,
  paint_drone_msgs__msg__SprayEvent__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // PAINT_DRONE_MSGS__MSG__DETAIL__SPRAY_EVENT__FUNCTIONS_H_
