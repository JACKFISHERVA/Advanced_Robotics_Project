// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from ros2_sam_msgs:srv/Segmentation.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "ros2_sam_msgs/srv/detail/segmentation__rosidl_typesupport_introspection_c.h"
#include "ros2_sam_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "ros2_sam_msgs/srv/detail/segmentation__functions.h"
#include "ros2_sam_msgs/srv/detail/segmentation__struct.h"


// Include directives for member types
// Member `image`
#include "sensor_msgs/msg/image.h"
// Member `image`
#include "sensor_msgs/msg/detail/image__rosidl_typesupport_introspection_c.h"
// Member `query_points`
#include "geometry_msgs/msg/point.h"
// Member `query_points`
#include "geometry_msgs/msg/detail/point__rosidl_typesupport_introspection_c.h"
// Member `query_labels`
#include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `boxes`
#include "std_msgs/msg/int32_multi_array.h"
// Member `boxes`
#include "std_msgs/msg/detail/int32_multi_array__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  ros2_sam_msgs__srv__Segmentation_Request__init(message_memory);
}

void ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_fini_function(void * message_memory)
{
  ros2_sam_msgs__srv__Segmentation_Request__fini(message_memory);
}

size_t ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__size_function__Segmentation_Request__query_points(
  const void * untyped_member)
{
  const geometry_msgs__msg__Point__Sequence * member =
    (const geometry_msgs__msg__Point__Sequence *)(untyped_member);
  return member->size;
}

const void * ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Request__query_points(
  const void * untyped_member, size_t index)
{
  const geometry_msgs__msg__Point__Sequence * member =
    (const geometry_msgs__msg__Point__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_function__Segmentation_Request__query_points(
  void * untyped_member, size_t index)
{
  geometry_msgs__msg__Point__Sequence * member =
    (geometry_msgs__msg__Point__Sequence *)(untyped_member);
  return &member->data[index];
}

void ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Request__query_points(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const geometry_msgs__msg__Point * item =
    ((const geometry_msgs__msg__Point *)
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Request__query_points(untyped_member, index));
  geometry_msgs__msg__Point * value =
    (geometry_msgs__msg__Point *)(untyped_value);
  *value = *item;
}

void ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__assign_function__Segmentation_Request__query_points(
  void * untyped_member, size_t index, const void * untyped_value)
{
  geometry_msgs__msg__Point * item =
    ((geometry_msgs__msg__Point *)
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_function__Segmentation_Request__query_points(untyped_member, index));
  const geometry_msgs__msg__Point * value =
    (const geometry_msgs__msg__Point *)(untyped_value);
  *item = *value;
}

bool ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__resize_function__Segmentation_Request__query_points(
  void * untyped_member, size_t size)
{
  geometry_msgs__msg__Point__Sequence * member =
    (geometry_msgs__msg__Point__Sequence *)(untyped_member);
  geometry_msgs__msg__Point__Sequence__fini(member);
  return geometry_msgs__msg__Point__Sequence__init(member, size);
}

size_t ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__size_function__Segmentation_Request__query_labels(
  const void * untyped_member)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return member->size;
}

const void * ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Request__query_labels(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__int32__Sequence * member =
    (const rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_function__Segmentation_Request__query_labels(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  return &member->data[index];
}

void ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Request__query_labels(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int32_t * item =
    ((const int32_t *)
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Request__query_labels(untyped_member, index));
  int32_t * value =
    (int32_t *)(untyped_value);
  *value = *item;
}

void ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__assign_function__Segmentation_Request__query_labels(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int32_t * item =
    ((int32_t *)
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_function__Segmentation_Request__query_labels(untyped_member, index));
  const int32_t * value =
    (const int32_t *)(untyped_value);
  *item = *value;
}

bool ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__resize_function__Segmentation_Request__query_labels(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__int32__Sequence * member =
    (rosidl_runtime_c__int32__Sequence *)(untyped_member);
  rosidl_runtime_c__int32__Sequence__fini(member);
  return rosidl_runtime_c__int32__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_member_array[6] = {
  {
    "image",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Request, image),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "query_points",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Request, query_points),  // bytes offset in struct
    NULL,  // default value
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__size_function__Segmentation_Request__query_points,  // size() function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Request__query_points,  // get_const(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_function__Segmentation_Request__query_points,  // get(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Request__query_points,  // fetch(index, &value) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__assign_function__Segmentation_Request__query_points,  // assign(index, value) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__resize_function__Segmentation_Request__query_points  // resize(index) function pointer
  },
  {
    "query_labels",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Request, query_labels),  // bytes offset in struct
    NULL,  // default value
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__size_function__Segmentation_Request__query_labels,  // size() function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Request__query_labels,  // get_const(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__get_function__Segmentation_Request__query_labels,  // get(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Request__query_labels,  // fetch(index, &value) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__assign_function__Segmentation_Request__query_labels,  // assign(index, value) function pointer
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__resize_function__Segmentation_Request__query_labels  // resize(index) function pointer
  },
  {
    "boxes",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Request, boxes),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "multimask",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Request, multimask),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "logits",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Request, logits),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_members = {
  "ros2_sam_msgs__srv",  // message namespace
  "Segmentation_Request",  // message name
  6,  // number of fields
  sizeof(ros2_sam_msgs__srv__Segmentation_Request),
  ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_member_array,  // message members
  ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_type_support_handle = {
  0,
  &ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_ros2_sam_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation_Request)() {
  ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, sensor_msgs, msg, Image)();
  ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, Point)();
  ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Int32MultiArray)();
  if (!ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_type_support_handle.typesupport_identifier) {
    ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &ros2_sam_msgs__srv__Segmentation_Request__rosidl_typesupport_introspection_c__Segmentation_Request_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "ros2_sam_msgs/srv/detail/segmentation__rosidl_typesupport_introspection_c.h"
// already included above
// #include "ros2_sam_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "ros2_sam_msgs/srv/detail/segmentation__functions.h"
// already included above
// #include "ros2_sam_msgs/srv/detail/segmentation__struct.h"


// Include directives for member types
// Member `masks`
// Member `logits`
// already included above
// #include "sensor_msgs/msg/image.h"
// Member `masks`
// Member `logits`
// already included above
// #include "sensor_msgs/msg/detail/image__rosidl_typesupport_introspection_c.h"
// Member `scores`
// already included above
// #include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  ros2_sam_msgs__srv__Segmentation_Response__init(message_memory);
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_fini_function(void * message_memory)
{
  ros2_sam_msgs__srv__Segmentation_Response__fini(message_memory);
}

size_t ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__size_function__Segmentation_Response__masks(
  const void * untyped_member)
{
  const sensor_msgs__msg__Image__Sequence * member =
    (const sensor_msgs__msg__Image__Sequence *)(untyped_member);
  return member->size;
}

const void * ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__masks(
  const void * untyped_member, size_t index)
{
  const sensor_msgs__msg__Image__Sequence * member =
    (const sensor_msgs__msg__Image__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__masks(
  void * untyped_member, size_t index)
{
  sensor_msgs__msg__Image__Sequence * member =
    (sensor_msgs__msg__Image__Sequence *)(untyped_member);
  return &member->data[index];
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Response__masks(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const sensor_msgs__msg__Image * item =
    ((const sensor_msgs__msg__Image *)
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__masks(untyped_member, index));
  sensor_msgs__msg__Image * value =
    (sensor_msgs__msg__Image *)(untyped_value);
  *value = *item;
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__assign_function__Segmentation_Response__masks(
  void * untyped_member, size_t index, const void * untyped_value)
{
  sensor_msgs__msg__Image * item =
    ((sensor_msgs__msg__Image *)
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__masks(untyped_member, index));
  const sensor_msgs__msg__Image * value =
    (const sensor_msgs__msg__Image *)(untyped_value);
  *item = *value;
}

bool ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__resize_function__Segmentation_Response__masks(
  void * untyped_member, size_t size)
{
  sensor_msgs__msg__Image__Sequence * member =
    (sensor_msgs__msg__Image__Sequence *)(untyped_member);
  sensor_msgs__msg__Image__Sequence__fini(member);
  return sensor_msgs__msg__Image__Sequence__init(member, size);
}

size_t ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__size_function__Segmentation_Response__scores(
  const void * untyped_member)
{
  const rosidl_runtime_c__float__Sequence * member =
    (const rosidl_runtime_c__float__Sequence *)(untyped_member);
  return member->size;
}

const void * ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__scores(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__float__Sequence * member =
    (const rosidl_runtime_c__float__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__scores(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__float__Sequence * member =
    (rosidl_runtime_c__float__Sequence *)(untyped_member);
  return &member->data[index];
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Response__scores(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__scores(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__assign_function__Segmentation_Response__scores(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__scores(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

bool ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__resize_function__Segmentation_Response__scores(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__float__Sequence * member =
    (rosidl_runtime_c__float__Sequence *)(untyped_member);
  rosidl_runtime_c__float__Sequence__fini(member);
  return rosidl_runtime_c__float__Sequence__init(member, size);
}

size_t ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__size_function__Segmentation_Response__logits(
  const void * untyped_member)
{
  const sensor_msgs__msg__Image__Sequence * member =
    (const sensor_msgs__msg__Image__Sequence *)(untyped_member);
  return member->size;
}

const void * ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__logits(
  const void * untyped_member, size_t index)
{
  const sensor_msgs__msg__Image__Sequence * member =
    (const sensor_msgs__msg__Image__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__logits(
  void * untyped_member, size_t index)
{
  sensor_msgs__msg__Image__Sequence * member =
    (sensor_msgs__msg__Image__Sequence *)(untyped_member);
  return &member->data[index];
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Response__logits(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const sensor_msgs__msg__Image * item =
    ((const sensor_msgs__msg__Image *)
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__logits(untyped_member, index));
  sensor_msgs__msg__Image * value =
    (sensor_msgs__msg__Image *)(untyped_value);
  *value = *item;
}

void ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__assign_function__Segmentation_Response__logits(
  void * untyped_member, size_t index, const void * untyped_value)
{
  sensor_msgs__msg__Image * item =
    ((sensor_msgs__msg__Image *)
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__logits(untyped_member, index));
  const sensor_msgs__msg__Image * value =
    (const sensor_msgs__msg__Image *)(untyped_value);
  *item = *value;
}

bool ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__resize_function__Segmentation_Response__logits(
  void * untyped_member, size_t size)
{
  sensor_msgs__msg__Image__Sequence * member =
    (sensor_msgs__msg__Image__Sequence *)(untyped_member);
  sensor_msgs__msg__Image__Sequence__fini(member);
  return sensor_msgs__msg__Image__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_member_array[3] = {
  {
    "masks",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Response, masks),  // bytes offset in struct
    NULL,  // default value
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__size_function__Segmentation_Response__masks,  // size() function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__masks,  // get_const(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__masks,  // get(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Response__masks,  // fetch(index, &value) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__assign_function__Segmentation_Response__masks,  // assign(index, value) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__resize_function__Segmentation_Response__masks  // resize(index) function pointer
  },
  {
    "scores",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Response, scores),  // bytes offset in struct
    NULL,  // default value
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__size_function__Segmentation_Response__scores,  // size() function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__scores,  // get_const(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__scores,  // get(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Response__scores,  // fetch(index, &value) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__assign_function__Segmentation_Response__scores,  // assign(index, value) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__resize_function__Segmentation_Response__scores  // resize(index) function pointer
  },
  {
    "logits",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ros2_sam_msgs__srv__Segmentation_Response, logits),  // bytes offset in struct
    NULL,  // default value
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__size_function__Segmentation_Response__logits,  // size() function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_const_function__Segmentation_Response__logits,  // get_const(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__get_function__Segmentation_Response__logits,  // get(index) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__fetch_function__Segmentation_Response__logits,  // fetch(index, &value) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__assign_function__Segmentation_Response__logits,  // assign(index, value) function pointer
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__resize_function__Segmentation_Response__logits  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_members = {
  "ros2_sam_msgs__srv",  // message namespace
  "Segmentation_Response",  // message name
  3,  // number of fields
  sizeof(ros2_sam_msgs__srv__Segmentation_Response),
  ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_member_array,  // message members
  ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_type_support_handle = {
  0,
  &ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_ros2_sam_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation_Response)() {
  ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, sensor_msgs, msg, Image)();
  ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, sensor_msgs, msg, Image)();
  if (!ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_type_support_handle.typesupport_identifier) {
    ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &ros2_sam_msgs__srv__Segmentation_Response__rosidl_typesupport_introspection_c__Segmentation_Response_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "ros2_sam_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "ros2_sam_msgs/srv/detail/segmentation__rosidl_typesupport_introspection_c.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/service_introspection.h"

// this is intentionally not const to allow initialization later to prevent an initialization race
static rosidl_typesupport_introspection_c__ServiceMembers ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_members = {
  "ros2_sam_msgs__srv",  // service namespace
  "Segmentation",  // service name
  // these two fields are initialized below on the first access
  NULL,  // request message
  // ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_Request_message_type_support_handle,
  NULL  // response message
  // ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_Response_message_type_support_handle
};

static rosidl_service_type_support_t ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_type_support_handle = {
  0,
  &ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_members,
  get_service_typesupport_handle_function,
};

// Forward declaration of request/response type support functions
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation_Request)();

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation_Response)();

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_ros2_sam_msgs
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation)() {
  if (!ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_type_support_handle.typesupport_identifier) {
    ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  rosidl_typesupport_introspection_c__ServiceMembers * service_members =
    (rosidl_typesupport_introspection_c__ServiceMembers *)ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_type_support_handle.data;

  if (!service_members->request_members_) {
    service_members->request_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation_Request)()->data;
  }
  if (!service_members->response_members_) {
    service_members->response_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ros2_sam_msgs, srv, Segmentation_Response)()->data;
  }

  return &ros2_sam_msgs__srv__detail__segmentation__rosidl_typesupport_introspection_c__Segmentation_service_type_support_handle;
}
