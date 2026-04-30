// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from ros2_sam_msgs:srv/Segmentation.idl
// generated code does not contain a copyright notice

#ifndef ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__TRAITS_HPP_
#define ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "ros2_sam_msgs/srv/detail/segmentation__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'image'
#include "sensor_msgs/msg/detail/image__traits.hpp"
// Member 'query_points'
#include "geometry_msgs/msg/detail/point__traits.hpp"
// Member 'boxes'
#include "std_msgs/msg/detail/int32_multi_array__traits.hpp"

namespace ros2_sam_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const Segmentation_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: image
  {
    out << "image: ";
    to_flow_style_yaml(msg.image, out);
    out << ", ";
  }

  // member: query_points
  {
    if (msg.query_points.size() == 0) {
      out << "query_points: []";
    } else {
      out << "query_points: [";
      size_t pending_items = msg.query_points.size();
      for (auto item : msg.query_points) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: query_labels
  {
    if (msg.query_labels.size() == 0) {
      out << "query_labels: []";
    } else {
      out << "query_labels: [";
      size_t pending_items = msg.query_labels.size();
      for (auto item : msg.query_labels) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: boxes
  {
    out << "boxes: ";
    to_flow_style_yaml(msg.boxes, out);
    out << ", ";
  }

  // member: multimask
  {
    out << "multimask: ";
    rosidl_generator_traits::value_to_yaml(msg.multimask, out);
    out << ", ";
  }

  // member: logits
  {
    out << "logits: ";
    rosidl_generator_traits::value_to_yaml(msg.logits, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Segmentation_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: image
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "image:\n";
    to_block_style_yaml(msg.image, out, indentation + 2);
  }

  // member: query_points
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.query_points.size() == 0) {
      out << "query_points: []\n";
    } else {
      out << "query_points:\n";
      for (auto item : msg.query_points) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: query_labels
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.query_labels.size() == 0) {
      out << "query_labels: []\n";
    } else {
      out << "query_labels:\n";
      for (auto item : msg.query_labels) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: boxes
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "boxes:\n";
    to_block_style_yaml(msg.boxes, out, indentation + 2);
  }

  // member: multimask
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "multimask: ";
    rosidl_generator_traits::value_to_yaml(msg.multimask, out);
    out << "\n";
  }

  // member: logits
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "logits: ";
    rosidl_generator_traits::value_to_yaml(msg.logits, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Segmentation_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace ros2_sam_msgs

namespace rosidl_generator_traits
{

[[deprecated("use ros2_sam_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const ros2_sam_msgs::srv::Segmentation_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  ros2_sam_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use ros2_sam_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const ros2_sam_msgs::srv::Segmentation_Request & msg)
{
  return ros2_sam_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<ros2_sam_msgs::srv::Segmentation_Request>()
{
  return "ros2_sam_msgs::srv::Segmentation_Request";
}

template<>
inline const char * name<ros2_sam_msgs::srv::Segmentation_Request>()
{
  return "ros2_sam_msgs/srv/Segmentation_Request";
}

template<>
struct has_fixed_size<ros2_sam_msgs::srv::Segmentation_Request>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<ros2_sam_msgs::srv::Segmentation_Request>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<ros2_sam_msgs::srv::Segmentation_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

// Include directives for member types
// Member 'masks'
// Member 'logits'
// already included above
// #include "sensor_msgs/msg/detail/image__traits.hpp"

namespace ros2_sam_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const Segmentation_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: masks
  {
    if (msg.masks.size() == 0) {
      out << "masks: []";
    } else {
      out << "masks: [";
      size_t pending_items = msg.masks.size();
      for (auto item : msg.masks) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: scores
  {
    if (msg.scores.size() == 0) {
      out << "scores: []";
    } else {
      out << "scores: [";
      size_t pending_items = msg.scores.size();
      for (auto item : msg.scores) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: logits
  {
    if (msg.logits.size() == 0) {
      out << "logits: []";
    } else {
      out << "logits: [";
      size_t pending_items = msg.logits.size();
      for (auto item : msg.logits) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Segmentation_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: masks
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.masks.size() == 0) {
      out << "masks: []\n";
    } else {
      out << "masks:\n";
      for (auto item : msg.masks) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: scores
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.scores.size() == 0) {
      out << "scores: []\n";
    } else {
      out << "scores:\n";
      for (auto item : msg.scores) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: logits
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.logits.size() == 0) {
      out << "logits: []\n";
    } else {
      out << "logits:\n";
      for (auto item : msg.logits) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Segmentation_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace ros2_sam_msgs

namespace rosidl_generator_traits
{

[[deprecated("use ros2_sam_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const ros2_sam_msgs::srv::Segmentation_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  ros2_sam_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use ros2_sam_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const ros2_sam_msgs::srv::Segmentation_Response & msg)
{
  return ros2_sam_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<ros2_sam_msgs::srv::Segmentation_Response>()
{
  return "ros2_sam_msgs::srv::Segmentation_Response";
}

template<>
inline const char * name<ros2_sam_msgs::srv::Segmentation_Response>()
{
  return "ros2_sam_msgs/srv/Segmentation_Response";
}

template<>
struct has_fixed_size<ros2_sam_msgs::srv::Segmentation_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<ros2_sam_msgs::srv::Segmentation_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<ros2_sam_msgs::srv::Segmentation_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<ros2_sam_msgs::srv::Segmentation>()
{
  return "ros2_sam_msgs::srv::Segmentation";
}

template<>
inline const char * name<ros2_sam_msgs::srv::Segmentation>()
{
  return "ros2_sam_msgs/srv/Segmentation";
}

template<>
struct has_fixed_size<ros2_sam_msgs::srv::Segmentation>
  : std::integral_constant<
    bool,
    has_fixed_size<ros2_sam_msgs::srv::Segmentation_Request>::value &&
    has_fixed_size<ros2_sam_msgs::srv::Segmentation_Response>::value
  >
{
};

template<>
struct has_bounded_size<ros2_sam_msgs::srv::Segmentation>
  : std::integral_constant<
    bool,
    has_bounded_size<ros2_sam_msgs::srv::Segmentation_Request>::value &&
    has_bounded_size<ros2_sam_msgs::srv::Segmentation_Response>::value
  >
{
};

template<>
struct is_service<ros2_sam_msgs::srv::Segmentation>
  : std::true_type
{
};

template<>
struct is_service_request<ros2_sam_msgs::srv::Segmentation_Request>
  : std::true_type
{
};

template<>
struct is_service_response<ros2_sam_msgs::srv::Segmentation_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__TRAITS_HPP_
