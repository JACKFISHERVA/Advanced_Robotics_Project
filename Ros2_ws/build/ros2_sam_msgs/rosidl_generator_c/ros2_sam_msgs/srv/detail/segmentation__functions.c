// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from ros2_sam_msgs:srv/Segmentation.idl
// generated code does not contain a copyright notice
#include "ros2_sam_msgs/srv/detail/segmentation__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

// Include directives for member types
// Member `image`
#include "sensor_msgs/msg/detail/image__functions.h"
// Member `query_points`
#include "geometry_msgs/msg/detail/point__functions.h"
// Member `query_labels`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `boxes`
#include "std_msgs/msg/detail/int32_multi_array__functions.h"

bool
ros2_sam_msgs__srv__Segmentation_Request__init(ros2_sam_msgs__srv__Segmentation_Request * msg)
{
  if (!msg) {
    return false;
  }
  // image
  if (!sensor_msgs__msg__Image__init(&msg->image)) {
    ros2_sam_msgs__srv__Segmentation_Request__fini(msg);
    return false;
  }
  // query_points
  if (!geometry_msgs__msg__Point__Sequence__init(&msg->query_points, 0)) {
    ros2_sam_msgs__srv__Segmentation_Request__fini(msg);
    return false;
  }
  // query_labels
  if (!rosidl_runtime_c__int32__Sequence__init(&msg->query_labels, 0)) {
    ros2_sam_msgs__srv__Segmentation_Request__fini(msg);
    return false;
  }
  // boxes
  if (!std_msgs__msg__Int32MultiArray__init(&msg->boxes)) {
    ros2_sam_msgs__srv__Segmentation_Request__fini(msg);
    return false;
  }
  // multimask
  // logits
  return true;
}

void
ros2_sam_msgs__srv__Segmentation_Request__fini(ros2_sam_msgs__srv__Segmentation_Request * msg)
{
  if (!msg) {
    return;
  }
  // image
  sensor_msgs__msg__Image__fini(&msg->image);
  // query_points
  geometry_msgs__msg__Point__Sequence__fini(&msg->query_points);
  // query_labels
  rosidl_runtime_c__int32__Sequence__fini(&msg->query_labels);
  // boxes
  std_msgs__msg__Int32MultiArray__fini(&msg->boxes);
  // multimask
  // logits
}

bool
ros2_sam_msgs__srv__Segmentation_Request__are_equal(const ros2_sam_msgs__srv__Segmentation_Request * lhs, const ros2_sam_msgs__srv__Segmentation_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // image
  if (!sensor_msgs__msg__Image__are_equal(
      &(lhs->image), &(rhs->image)))
  {
    return false;
  }
  // query_points
  if (!geometry_msgs__msg__Point__Sequence__are_equal(
      &(lhs->query_points), &(rhs->query_points)))
  {
    return false;
  }
  // query_labels
  if (!rosidl_runtime_c__int32__Sequence__are_equal(
      &(lhs->query_labels), &(rhs->query_labels)))
  {
    return false;
  }
  // boxes
  if (!std_msgs__msg__Int32MultiArray__are_equal(
      &(lhs->boxes), &(rhs->boxes)))
  {
    return false;
  }
  // multimask
  if (lhs->multimask != rhs->multimask) {
    return false;
  }
  // logits
  if (lhs->logits != rhs->logits) {
    return false;
  }
  return true;
}

bool
ros2_sam_msgs__srv__Segmentation_Request__copy(
  const ros2_sam_msgs__srv__Segmentation_Request * input,
  ros2_sam_msgs__srv__Segmentation_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // image
  if (!sensor_msgs__msg__Image__copy(
      &(input->image), &(output->image)))
  {
    return false;
  }
  // query_points
  if (!geometry_msgs__msg__Point__Sequence__copy(
      &(input->query_points), &(output->query_points)))
  {
    return false;
  }
  // query_labels
  if (!rosidl_runtime_c__int32__Sequence__copy(
      &(input->query_labels), &(output->query_labels)))
  {
    return false;
  }
  // boxes
  if (!std_msgs__msg__Int32MultiArray__copy(
      &(input->boxes), &(output->boxes)))
  {
    return false;
  }
  // multimask
  output->multimask = input->multimask;
  // logits
  output->logits = input->logits;
  return true;
}

ros2_sam_msgs__srv__Segmentation_Request *
ros2_sam_msgs__srv__Segmentation_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ros2_sam_msgs__srv__Segmentation_Request * msg = (ros2_sam_msgs__srv__Segmentation_Request *)allocator.allocate(sizeof(ros2_sam_msgs__srv__Segmentation_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(ros2_sam_msgs__srv__Segmentation_Request));
  bool success = ros2_sam_msgs__srv__Segmentation_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
ros2_sam_msgs__srv__Segmentation_Request__destroy(ros2_sam_msgs__srv__Segmentation_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    ros2_sam_msgs__srv__Segmentation_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
ros2_sam_msgs__srv__Segmentation_Request__Sequence__init(ros2_sam_msgs__srv__Segmentation_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ros2_sam_msgs__srv__Segmentation_Request * data = NULL;

  if (size) {
    data = (ros2_sam_msgs__srv__Segmentation_Request *)allocator.zero_allocate(size, sizeof(ros2_sam_msgs__srv__Segmentation_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = ros2_sam_msgs__srv__Segmentation_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        ros2_sam_msgs__srv__Segmentation_Request__fini(&data[i - 1]);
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
ros2_sam_msgs__srv__Segmentation_Request__Sequence__fini(ros2_sam_msgs__srv__Segmentation_Request__Sequence * array)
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
      ros2_sam_msgs__srv__Segmentation_Request__fini(&array->data[i]);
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

ros2_sam_msgs__srv__Segmentation_Request__Sequence *
ros2_sam_msgs__srv__Segmentation_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ros2_sam_msgs__srv__Segmentation_Request__Sequence * array = (ros2_sam_msgs__srv__Segmentation_Request__Sequence *)allocator.allocate(sizeof(ros2_sam_msgs__srv__Segmentation_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = ros2_sam_msgs__srv__Segmentation_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
ros2_sam_msgs__srv__Segmentation_Request__Sequence__destroy(ros2_sam_msgs__srv__Segmentation_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    ros2_sam_msgs__srv__Segmentation_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
ros2_sam_msgs__srv__Segmentation_Request__Sequence__are_equal(const ros2_sam_msgs__srv__Segmentation_Request__Sequence * lhs, const ros2_sam_msgs__srv__Segmentation_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!ros2_sam_msgs__srv__Segmentation_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
ros2_sam_msgs__srv__Segmentation_Request__Sequence__copy(
  const ros2_sam_msgs__srv__Segmentation_Request__Sequence * input,
  ros2_sam_msgs__srv__Segmentation_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(ros2_sam_msgs__srv__Segmentation_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    ros2_sam_msgs__srv__Segmentation_Request * data =
      (ros2_sam_msgs__srv__Segmentation_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!ros2_sam_msgs__srv__Segmentation_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          ros2_sam_msgs__srv__Segmentation_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!ros2_sam_msgs__srv__Segmentation_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `masks`
// Member `logits`
// already included above
// #include "sensor_msgs/msg/detail/image__functions.h"
// Member `scores`
// already included above
// #include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
ros2_sam_msgs__srv__Segmentation_Response__init(ros2_sam_msgs__srv__Segmentation_Response * msg)
{
  if (!msg) {
    return false;
  }
  // masks
  if (!sensor_msgs__msg__Image__Sequence__init(&msg->masks, 0)) {
    ros2_sam_msgs__srv__Segmentation_Response__fini(msg);
    return false;
  }
  // scores
  if (!rosidl_runtime_c__float__Sequence__init(&msg->scores, 0)) {
    ros2_sam_msgs__srv__Segmentation_Response__fini(msg);
    return false;
  }
  // logits
  if (!sensor_msgs__msg__Image__Sequence__init(&msg->logits, 0)) {
    ros2_sam_msgs__srv__Segmentation_Response__fini(msg);
    return false;
  }
  return true;
}

void
ros2_sam_msgs__srv__Segmentation_Response__fini(ros2_sam_msgs__srv__Segmentation_Response * msg)
{
  if (!msg) {
    return;
  }
  // masks
  sensor_msgs__msg__Image__Sequence__fini(&msg->masks);
  // scores
  rosidl_runtime_c__float__Sequence__fini(&msg->scores);
  // logits
  sensor_msgs__msg__Image__Sequence__fini(&msg->logits);
}

bool
ros2_sam_msgs__srv__Segmentation_Response__are_equal(const ros2_sam_msgs__srv__Segmentation_Response * lhs, const ros2_sam_msgs__srv__Segmentation_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // masks
  if (!sensor_msgs__msg__Image__Sequence__are_equal(
      &(lhs->masks), &(rhs->masks)))
  {
    return false;
  }
  // scores
  if (!rosidl_runtime_c__float__Sequence__are_equal(
      &(lhs->scores), &(rhs->scores)))
  {
    return false;
  }
  // logits
  if (!sensor_msgs__msg__Image__Sequence__are_equal(
      &(lhs->logits), &(rhs->logits)))
  {
    return false;
  }
  return true;
}

bool
ros2_sam_msgs__srv__Segmentation_Response__copy(
  const ros2_sam_msgs__srv__Segmentation_Response * input,
  ros2_sam_msgs__srv__Segmentation_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // masks
  if (!sensor_msgs__msg__Image__Sequence__copy(
      &(input->masks), &(output->masks)))
  {
    return false;
  }
  // scores
  if (!rosidl_runtime_c__float__Sequence__copy(
      &(input->scores), &(output->scores)))
  {
    return false;
  }
  // logits
  if (!sensor_msgs__msg__Image__Sequence__copy(
      &(input->logits), &(output->logits)))
  {
    return false;
  }
  return true;
}

ros2_sam_msgs__srv__Segmentation_Response *
ros2_sam_msgs__srv__Segmentation_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ros2_sam_msgs__srv__Segmentation_Response * msg = (ros2_sam_msgs__srv__Segmentation_Response *)allocator.allocate(sizeof(ros2_sam_msgs__srv__Segmentation_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(ros2_sam_msgs__srv__Segmentation_Response));
  bool success = ros2_sam_msgs__srv__Segmentation_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
ros2_sam_msgs__srv__Segmentation_Response__destroy(ros2_sam_msgs__srv__Segmentation_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    ros2_sam_msgs__srv__Segmentation_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
ros2_sam_msgs__srv__Segmentation_Response__Sequence__init(ros2_sam_msgs__srv__Segmentation_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ros2_sam_msgs__srv__Segmentation_Response * data = NULL;

  if (size) {
    data = (ros2_sam_msgs__srv__Segmentation_Response *)allocator.zero_allocate(size, sizeof(ros2_sam_msgs__srv__Segmentation_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = ros2_sam_msgs__srv__Segmentation_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        ros2_sam_msgs__srv__Segmentation_Response__fini(&data[i - 1]);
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
ros2_sam_msgs__srv__Segmentation_Response__Sequence__fini(ros2_sam_msgs__srv__Segmentation_Response__Sequence * array)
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
      ros2_sam_msgs__srv__Segmentation_Response__fini(&array->data[i]);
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

ros2_sam_msgs__srv__Segmentation_Response__Sequence *
ros2_sam_msgs__srv__Segmentation_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ros2_sam_msgs__srv__Segmentation_Response__Sequence * array = (ros2_sam_msgs__srv__Segmentation_Response__Sequence *)allocator.allocate(sizeof(ros2_sam_msgs__srv__Segmentation_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = ros2_sam_msgs__srv__Segmentation_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
ros2_sam_msgs__srv__Segmentation_Response__Sequence__destroy(ros2_sam_msgs__srv__Segmentation_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    ros2_sam_msgs__srv__Segmentation_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
ros2_sam_msgs__srv__Segmentation_Response__Sequence__are_equal(const ros2_sam_msgs__srv__Segmentation_Response__Sequence * lhs, const ros2_sam_msgs__srv__Segmentation_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!ros2_sam_msgs__srv__Segmentation_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
ros2_sam_msgs__srv__Segmentation_Response__Sequence__copy(
  const ros2_sam_msgs__srv__Segmentation_Response__Sequence * input,
  ros2_sam_msgs__srv__Segmentation_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(ros2_sam_msgs__srv__Segmentation_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    ros2_sam_msgs__srv__Segmentation_Response * data =
      (ros2_sam_msgs__srv__Segmentation_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!ros2_sam_msgs__srv__Segmentation_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          ros2_sam_msgs__srv__Segmentation_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!ros2_sam_msgs__srv__Segmentation_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
