// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from paint_drone_msgs:srv/StartMission.idl
// generated code does not contain a copyright notice
#include "paint_drone_msgs/srv/detail/start_mission__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

// Include directives for member types
// Member `target_wall`
// Member `color`
#include "rosidl_runtime_c/string_functions.h"

bool
paint_drone_msgs__srv__StartMission_Request__init(paint_drone_msgs__srv__StartMission_Request * msg)
{
  if (!msg) {
    return false;
  }
  // target_wall
  if (!rosidl_runtime_c__String__init(&msg->target_wall)) {
    paint_drone_msgs__srv__StartMission_Request__fini(msg);
    return false;
  }
  // spray_duration
  // color
  if (!rosidl_runtime_c__String__init(&msg->color)) {
    paint_drone_msgs__srv__StartMission_Request__fini(msg);
    return false;
  }
  return true;
}

void
paint_drone_msgs__srv__StartMission_Request__fini(paint_drone_msgs__srv__StartMission_Request * msg)
{
  if (!msg) {
    return;
  }
  // target_wall
  rosidl_runtime_c__String__fini(&msg->target_wall);
  // spray_duration
  // color
  rosidl_runtime_c__String__fini(&msg->color);
}

bool
paint_drone_msgs__srv__StartMission_Request__are_equal(const paint_drone_msgs__srv__StartMission_Request * lhs, const paint_drone_msgs__srv__StartMission_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // target_wall
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->target_wall), &(rhs->target_wall)))
  {
    return false;
  }
  // spray_duration
  if (lhs->spray_duration != rhs->spray_duration) {
    return false;
  }
  // color
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->color), &(rhs->color)))
  {
    return false;
  }
  return true;
}

bool
paint_drone_msgs__srv__StartMission_Request__copy(
  const paint_drone_msgs__srv__StartMission_Request * input,
  paint_drone_msgs__srv__StartMission_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // target_wall
  if (!rosidl_runtime_c__String__copy(
      &(input->target_wall), &(output->target_wall)))
  {
    return false;
  }
  // spray_duration
  output->spray_duration = input->spray_duration;
  // color
  if (!rosidl_runtime_c__String__copy(
      &(input->color), &(output->color)))
  {
    return false;
  }
  return true;
}

paint_drone_msgs__srv__StartMission_Request *
paint_drone_msgs__srv__StartMission_Request__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Request * msg = (paint_drone_msgs__srv__StartMission_Request *)allocator.allocate(sizeof(paint_drone_msgs__srv__StartMission_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(paint_drone_msgs__srv__StartMission_Request));
  bool success = paint_drone_msgs__srv__StartMission_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
paint_drone_msgs__srv__StartMission_Request__destroy(paint_drone_msgs__srv__StartMission_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    paint_drone_msgs__srv__StartMission_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
paint_drone_msgs__srv__StartMission_Request__Sequence__init(paint_drone_msgs__srv__StartMission_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Request * data = NULL;

  if (size) {
    data = (paint_drone_msgs__srv__StartMission_Request *)allocator.zero_allocate(size, sizeof(paint_drone_msgs__srv__StartMission_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = paint_drone_msgs__srv__StartMission_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        paint_drone_msgs__srv__StartMission_Request__fini(&data[i - 1]);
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
paint_drone_msgs__srv__StartMission_Request__Sequence__fini(paint_drone_msgs__srv__StartMission_Request__Sequence * array)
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
      paint_drone_msgs__srv__StartMission_Request__fini(&array->data[i]);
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

paint_drone_msgs__srv__StartMission_Request__Sequence *
paint_drone_msgs__srv__StartMission_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Request__Sequence * array = (paint_drone_msgs__srv__StartMission_Request__Sequence *)allocator.allocate(sizeof(paint_drone_msgs__srv__StartMission_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = paint_drone_msgs__srv__StartMission_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
paint_drone_msgs__srv__StartMission_Request__Sequence__destroy(paint_drone_msgs__srv__StartMission_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    paint_drone_msgs__srv__StartMission_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
paint_drone_msgs__srv__StartMission_Request__Sequence__are_equal(const paint_drone_msgs__srv__StartMission_Request__Sequence * lhs, const paint_drone_msgs__srv__StartMission_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!paint_drone_msgs__srv__StartMission_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
paint_drone_msgs__srv__StartMission_Request__Sequence__copy(
  const paint_drone_msgs__srv__StartMission_Request__Sequence * input,
  paint_drone_msgs__srv__StartMission_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(paint_drone_msgs__srv__StartMission_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    paint_drone_msgs__srv__StartMission_Request * data =
      (paint_drone_msgs__srv__StartMission_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!paint_drone_msgs__srv__StartMission_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          paint_drone_msgs__srv__StartMission_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!paint_drone_msgs__srv__StartMission_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `message`
// already included above
// #include "rosidl_runtime_c/string_functions.h"

bool
paint_drone_msgs__srv__StartMission_Response__init(paint_drone_msgs__srv__StartMission_Response * msg)
{
  if (!msg) {
    return false;
  }
  // accepted
  // message
  if (!rosidl_runtime_c__String__init(&msg->message)) {
    paint_drone_msgs__srv__StartMission_Response__fini(msg);
    return false;
  }
  return true;
}

void
paint_drone_msgs__srv__StartMission_Response__fini(paint_drone_msgs__srv__StartMission_Response * msg)
{
  if (!msg) {
    return;
  }
  // accepted
  // message
  rosidl_runtime_c__String__fini(&msg->message);
}

bool
paint_drone_msgs__srv__StartMission_Response__are_equal(const paint_drone_msgs__srv__StartMission_Response * lhs, const paint_drone_msgs__srv__StartMission_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // accepted
  if (lhs->accepted != rhs->accepted) {
    return false;
  }
  // message
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->message), &(rhs->message)))
  {
    return false;
  }
  return true;
}

bool
paint_drone_msgs__srv__StartMission_Response__copy(
  const paint_drone_msgs__srv__StartMission_Response * input,
  paint_drone_msgs__srv__StartMission_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // accepted
  output->accepted = input->accepted;
  // message
  if (!rosidl_runtime_c__String__copy(
      &(input->message), &(output->message)))
  {
    return false;
  }
  return true;
}

paint_drone_msgs__srv__StartMission_Response *
paint_drone_msgs__srv__StartMission_Response__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Response * msg = (paint_drone_msgs__srv__StartMission_Response *)allocator.allocate(sizeof(paint_drone_msgs__srv__StartMission_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(paint_drone_msgs__srv__StartMission_Response));
  bool success = paint_drone_msgs__srv__StartMission_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
paint_drone_msgs__srv__StartMission_Response__destroy(paint_drone_msgs__srv__StartMission_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    paint_drone_msgs__srv__StartMission_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
paint_drone_msgs__srv__StartMission_Response__Sequence__init(paint_drone_msgs__srv__StartMission_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Response * data = NULL;

  if (size) {
    data = (paint_drone_msgs__srv__StartMission_Response *)allocator.zero_allocate(size, sizeof(paint_drone_msgs__srv__StartMission_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = paint_drone_msgs__srv__StartMission_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        paint_drone_msgs__srv__StartMission_Response__fini(&data[i - 1]);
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
paint_drone_msgs__srv__StartMission_Response__Sequence__fini(paint_drone_msgs__srv__StartMission_Response__Sequence * array)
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
      paint_drone_msgs__srv__StartMission_Response__fini(&array->data[i]);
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

paint_drone_msgs__srv__StartMission_Response__Sequence *
paint_drone_msgs__srv__StartMission_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Response__Sequence * array = (paint_drone_msgs__srv__StartMission_Response__Sequence *)allocator.allocate(sizeof(paint_drone_msgs__srv__StartMission_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = paint_drone_msgs__srv__StartMission_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
paint_drone_msgs__srv__StartMission_Response__Sequence__destroy(paint_drone_msgs__srv__StartMission_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    paint_drone_msgs__srv__StartMission_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
paint_drone_msgs__srv__StartMission_Response__Sequence__are_equal(const paint_drone_msgs__srv__StartMission_Response__Sequence * lhs, const paint_drone_msgs__srv__StartMission_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!paint_drone_msgs__srv__StartMission_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
paint_drone_msgs__srv__StartMission_Response__Sequence__copy(
  const paint_drone_msgs__srv__StartMission_Response__Sequence * input,
  paint_drone_msgs__srv__StartMission_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(paint_drone_msgs__srv__StartMission_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    paint_drone_msgs__srv__StartMission_Response * data =
      (paint_drone_msgs__srv__StartMission_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!paint_drone_msgs__srv__StartMission_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          paint_drone_msgs__srv__StartMission_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!paint_drone_msgs__srv__StartMission_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `info`
#include "service_msgs/msg/detail/service_event_info__functions.h"
// Member `request`
// Member `response`
// already included above
// #include "paint_drone_msgs/srv/detail/start_mission__functions.h"

bool
paint_drone_msgs__srv__StartMission_Event__init(paint_drone_msgs__srv__StartMission_Event * msg)
{
  if (!msg) {
    return false;
  }
  // info
  if (!service_msgs__msg__ServiceEventInfo__init(&msg->info)) {
    paint_drone_msgs__srv__StartMission_Event__fini(msg);
    return false;
  }
  // request
  if (!paint_drone_msgs__srv__StartMission_Request__Sequence__init(&msg->request, 0)) {
    paint_drone_msgs__srv__StartMission_Event__fini(msg);
    return false;
  }
  // response
  if (!paint_drone_msgs__srv__StartMission_Response__Sequence__init(&msg->response, 0)) {
    paint_drone_msgs__srv__StartMission_Event__fini(msg);
    return false;
  }
  return true;
}

void
paint_drone_msgs__srv__StartMission_Event__fini(paint_drone_msgs__srv__StartMission_Event * msg)
{
  if (!msg) {
    return;
  }
  // info
  service_msgs__msg__ServiceEventInfo__fini(&msg->info);
  // request
  paint_drone_msgs__srv__StartMission_Request__Sequence__fini(&msg->request);
  // response
  paint_drone_msgs__srv__StartMission_Response__Sequence__fini(&msg->response);
}

bool
paint_drone_msgs__srv__StartMission_Event__are_equal(const paint_drone_msgs__srv__StartMission_Event * lhs, const paint_drone_msgs__srv__StartMission_Event * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // info
  if (!service_msgs__msg__ServiceEventInfo__are_equal(
      &(lhs->info), &(rhs->info)))
  {
    return false;
  }
  // request
  if (!paint_drone_msgs__srv__StartMission_Request__Sequence__are_equal(
      &(lhs->request), &(rhs->request)))
  {
    return false;
  }
  // response
  if (!paint_drone_msgs__srv__StartMission_Response__Sequence__are_equal(
      &(lhs->response), &(rhs->response)))
  {
    return false;
  }
  return true;
}

bool
paint_drone_msgs__srv__StartMission_Event__copy(
  const paint_drone_msgs__srv__StartMission_Event * input,
  paint_drone_msgs__srv__StartMission_Event * output)
{
  if (!input || !output) {
    return false;
  }
  // info
  if (!service_msgs__msg__ServiceEventInfo__copy(
      &(input->info), &(output->info)))
  {
    return false;
  }
  // request
  if (!paint_drone_msgs__srv__StartMission_Request__Sequence__copy(
      &(input->request), &(output->request)))
  {
    return false;
  }
  // response
  if (!paint_drone_msgs__srv__StartMission_Response__Sequence__copy(
      &(input->response), &(output->response)))
  {
    return false;
  }
  return true;
}

paint_drone_msgs__srv__StartMission_Event *
paint_drone_msgs__srv__StartMission_Event__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Event * msg = (paint_drone_msgs__srv__StartMission_Event *)allocator.allocate(sizeof(paint_drone_msgs__srv__StartMission_Event), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(paint_drone_msgs__srv__StartMission_Event));
  bool success = paint_drone_msgs__srv__StartMission_Event__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
paint_drone_msgs__srv__StartMission_Event__destroy(paint_drone_msgs__srv__StartMission_Event * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    paint_drone_msgs__srv__StartMission_Event__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
paint_drone_msgs__srv__StartMission_Event__Sequence__init(paint_drone_msgs__srv__StartMission_Event__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Event * data = NULL;

  if (size) {
    data = (paint_drone_msgs__srv__StartMission_Event *)allocator.zero_allocate(size, sizeof(paint_drone_msgs__srv__StartMission_Event), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = paint_drone_msgs__srv__StartMission_Event__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        paint_drone_msgs__srv__StartMission_Event__fini(&data[i - 1]);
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
paint_drone_msgs__srv__StartMission_Event__Sequence__fini(paint_drone_msgs__srv__StartMission_Event__Sequence * array)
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
      paint_drone_msgs__srv__StartMission_Event__fini(&array->data[i]);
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

paint_drone_msgs__srv__StartMission_Event__Sequence *
paint_drone_msgs__srv__StartMission_Event__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  paint_drone_msgs__srv__StartMission_Event__Sequence * array = (paint_drone_msgs__srv__StartMission_Event__Sequence *)allocator.allocate(sizeof(paint_drone_msgs__srv__StartMission_Event__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = paint_drone_msgs__srv__StartMission_Event__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
paint_drone_msgs__srv__StartMission_Event__Sequence__destroy(paint_drone_msgs__srv__StartMission_Event__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    paint_drone_msgs__srv__StartMission_Event__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
paint_drone_msgs__srv__StartMission_Event__Sequence__are_equal(const paint_drone_msgs__srv__StartMission_Event__Sequence * lhs, const paint_drone_msgs__srv__StartMission_Event__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!paint_drone_msgs__srv__StartMission_Event__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
paint_drone_msgs__srv__StartMission_Event__Sequence__copy(
  const paint_drone_msgs__srv__StartMission_Event__Sequence * input,
  paint_drone_msgs__srv__StartMission_Event__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(paint_drone_msgs__srv__StartMission_Event);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    paint_drone_msgs__srv__StartMission_Event * data =
      (paint_drone_msgs__srv__StartMission_Event *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!paint_drone_msgs__srv__StartMission_Event__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          paint_drone_msgs__srv__StartMission_Event__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!paint_drone_msgs__srv__StartMission_Event__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
