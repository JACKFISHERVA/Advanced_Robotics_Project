// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from ros2_sam_msgs:srv/Segmentation.idl
// generated code does not contain a copyright notice

#ifndef ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__STRUCT_H_
#define ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'image'
#include "sensor_msgs/msg/detail/image__struct.h"
// Member 'query_points'
#include "geometry_msgs/msg/detail/point__struct.h"
// Member 'query_labels'
#include "rosidl_runtime_c/primitives_sequence.h"
// Member 'boxes'
#include "std_msgs/msg/detail/int32_multi_array__struct.h"

/// Struct defined in srv/Segmentation in the package ros2_sam_msgs.
typedef struct ros2_sam_msgs__srv__Segmentation_Request
{
  /// Image to segment
  sensor_msgs__msg__Image image;
  /// Points to start segmentation from
  geometry_msgs__msg__Point__Sequence query_points;
  /// Mark points as positive or negative samples
  rosidl_runtime_c__int32__Sequence query_labels;
  /// Boxes can only be positive samples
  std_msgs__msg__Int32MultiArray boxes;
  /// Generate multiple masks
  bool multimask;
  /// Send back logits
  bool logits;
} ros2_sam_msgs__srv__Segmentation_Request;

// Struct for a sequence of ros2_sam_msgs__srv__Segmentation_Request.
typedef struct ros2_sam_msgs__srv__Segmentation_Request__Sequence
{
  ros2_sam_msgs__srv__Segmentation_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} ros2_sam_msgs__srv__Segmentation_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'masks'
// Member 'logits'
// already included above
// #include "sensor_msgs/msg/detail/image__struct.h"
// Member 'scores'
// already included above
// #include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in srv/Segmentation in the package ros2_sam_msgs.
typedef struct ros2_sam_msgs__srv__Segmentation_Response
{
  /// Masks generated for the query
  sensor_msgs__msg__Image__Sequence masks;
  /// Scores for the masks
  rosidl_runtime_c__float__Sequence scores;
  /// Logit activations of the masks
  sensor_msgs__msg__Image__Sequence logits;
} ros2_sam_msgs__srv__Segmentation_Response;

// Struct for a sequence of ros2_sam_msgs__srv__Segmentation_Response.
typedef struct ros2_sam_msgs__srv__Segmentation_Response__Sequence
{
  ros2_sam_msgs__srv__Segmentation_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} ros2_sam_msgs__srv__Segmentation_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__STRUCT_H_
