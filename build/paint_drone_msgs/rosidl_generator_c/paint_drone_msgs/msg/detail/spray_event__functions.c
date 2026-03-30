// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from paint_drone_msgs:msg/SprayEvent.idl
// generated code does not contain a copyright notice
#include "paint_drone_msgs/msg/detail/spray_event__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `wall_id`
// Member `notes`
#include "rosidl_runtime_c/string_functions.h"

bool
paint_drone_msgs__msg__SprayEvent__init(paint_drone_msgs__msg__SprayEvent * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    paint_drone_msgs__msg__SprayEvent__fini(msg);
    return false;
  }
  // wall_id
  if (!rosidl_runtime_c__String__init(&msg->wall_id)) {
    paint_drone_msgs__msg__SprayEvent__fini(msg);
    return false;
  }
  // pos_x
  // pos_y
  // pos_z
  // duration_sec
  // success
  // notes
  if (!rosidl_runtime_c__String__init(&msg->notes)) {
    paint_drone_msgs__msg__SprayEvent__fini(msg);
    return false;
  }
  return true;
}

void
paint_drone_msgs__msg__SprayEvent__fini(paint_drone_msgs__msg__SprayEvent * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // wall_id
  rosidl_runtime_c__String__fini(&msg->wall_id);
  // pos_x
  // pos_y
  // pos_z
  // duration_sec
  // success
  // notes
  rosidl_runtime_c__String__fini(&msg->notes);
}

bool
paint_drone_msgs__msg__SprayEvent__are_equal(const paint_drone_msgs__msg__SprayEvent * lhs, const paint_drone_msgs__msg__SprayEvent * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // wall_id
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->wall_id), &(rhs->wall_id)))
  {
    return false;
  }
  // pos_x
  if (lhs->pos_x != rhs->pos_x) {
    return false;
  }
  // pos_y
  if (lhs->pos_y != rhs->pos_y) {
    return false;
  }
  // pos_z
  if (lhs->pos_z != rhs->pos_z) {
    return false;
  }
  // duration_sec
  if (lhs->duration_sec != rhs->duration_sec) {
    return false;
  }
  // success
  if (lhs->success != rhs->success) {
    return false;
  }
  // notes
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->notes), &(rhs->notes)))
  {
    return false;
  }
  return true;
}

bool
paint_drone_msgs__msg__SprayEvent__copy(
  const paint_drone_msgs__msg__SprayEvent * input,
  paint_drone_msgs__msg__SprayEvent * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // wall_id
  if (!rosidl_runtime_c__String__copy(
      &(input->wall_id), &(output->wall_id)))
  {
    return false;
  }
  // pos_x
  output->pos_x = input->pos_x;
  // pos_y
  output->pos_y = input->pos_y;
  // pos_z
  output->pos_z = input->pos_z;
  // duration_sec
  output->duration_sec = input->duration_sec;
  // success
  output->success = input->success;
  // notes
  if (!rosidl_runtime_c__String__copy(
      &(input->notes), &(output->notes)))
  {
    return false;
  }
  return true;
}

paint_drone_msgs__msg__SprayEvent *
paint_drone_msgs__msg__SprayEvent__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__msg__SprayEvent * msg = (paint_drone_msgs__msg__SprayEvent *)allocator.allocate(sizeof(paint_drone_msgs__msg__SprayEvent), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(paint_drone_msgs__msg__SprayEvent));
  bool success = paint_drone_msgs__msg__SprayEvent__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
paint_drone_msgs__msg__SprayEvent__destroy(paint_drone_msgs__msg__SprayEvent * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    paint_drone_msgs__msg__SprayEvent__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
paint_drone_msgs__msg__SprayEvent__Sequence__init(paint_drone_msgs__msg__SprayEvent__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__msg__SprayEvent * data = NULL;

  if (size) {
    data = (paint_drone_msgs__msg__SprayEvent *)allocator.zero_allocate(size, sizeof(paint_drone_msgs__msg__SprayEvent), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = paint_drone_msgs__msg__SprayEvent__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        paint_drone_msgs__msg__SprayEvent__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
paint_drone_msgs__msg__SprayEvent__Sequence__fini(paint_drone_msgs__msg__SprayEvent__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      paint_drone_msgs__msg__SprayEvent__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

paint_drone_msgs__msg__SprayEvent__Sequence *
paint_drone_msgs__msg__SprayEvent__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__msg__SprayEvent__Sequence * array = (paint_drone_msgs__msg__SprayEvent__Sequence *)allocator.allocate(sizeof(paint_drone_msgs__msg__SprayEvent__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = paint_drone_msgs__msg__SprayEvent__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
paint_drone_msgs__msg__SprayEvent__Sequence__destroy(paint_drone_msgs__msg__SprayEvent__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    paint_drone_msgs__msg__SprayEvent__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
paint_drone_msgs__msg__SprayEvent__Sequence__are_equal(const paint_drone_msgs__msg__SprayEvent__Sequence * lhs, const paint_drone_msgs__msg__SprayEvent__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!paint_drone_msgs__msg__SprayEvent__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
paint_drone_msgs__msg__SprayEvent__Sequence__copy(
  const paint_drone_msgs__msg__SprayEvent__Sequence * input,
  paint_drone_msgs__msg__SprayEvent__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(paint_drone_msgs__msg__SprayEvent);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    paint_drone_msgs__msg__SprayEvent * data =
      (paint_drone_msgs__msg__SprayEvent *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!paint_drone_msgs__msg__SprayEvent__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          paint_drone_msgs__msg__SprayEvent__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!paint_drone_msgs__msg__SprayEvent__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
