// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from ros2_sam_msgs:srv/Segmentation.idl
// generated code does not contain a copyright notice

#ifndef ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__BUILDER_HPP_
#define ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "ros2_sam_msgs/srv/detail/segmentation__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace ros2_sam_msgs
{

namespace srv
{

namespace builder
{

class Init_Segmentation_Request_logits
{
public:
  explicit Init_Segmentation_Request_logits(::ros2_sam_msgs::srv::Segmentation_Request & msg)
  : msg_(msg)
  {}
  ::ros2_sam_msgs::srv::Segmentation_Request logits(::ros2_sam_msgs::srv::Segmentation_Request::_logits_type arg)
  {
    msg_.logits = std::move(arg);
    return std::move(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Request msg_;
};

class Init_Segmentation_Request_multimask
{
public:
  explicit Init_Segmentation_Request_multimask(::ros2_sam_msgs::srv::Segmentation_Request & msg)
  : msg_(msg)
  {}
  Init_Segmentation_Request_logits multimask(::ros2_sam_msgs::srv::Segmentation_Request::_multimask_type arg)
  {
    msg_.multimask = std::move(arg);
    return Init_Segmentation_Request_logits(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Request msg_;
};

class Init_Segmentation_Request_boxes
{
public:
  explicit Init_Segmentation_Request_boxes(::ros2_sam_msgs::srv::Segmentation_Request & msg)
  : msg_(msg)
  {}
  Init_Segmentation_Request_multimask boxes(::ros2_sam_msgs::srv::Segmentation_Request::_boxes_type arg)
  {
    msg_.boxes = std::move(arg);
    return Init_Segmentation_Request_multimask(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Request msg_;
};

class Init_Segmentation_Request_query_labels
{
public:
  explicit Init_Segmentation_Request_query_labels(::ros2_sam_msgs::srv::Segmentation_Request & msg)
  : msg_(msg)
  {}
  Init_Segmentation_Request_boxes query_labels(::ros2_sam_msgs::srv::Segmentation_Request::_query_labels_type arg)
  {
    msg_.query_labels = std::move(arg);
    return Init_Segmentation_Request_boxes(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Request msg_;
};

class Init_Segmentation_Request_query_points
{
public:
  explicit Init_Segmentation_Request_query_points(::ros2_sam_msgs::srv::Segmentation_Request & msg)
  : msg_(msg)
  {}
  Init_Segmentation_Request_query_labels query_points(::ros2_sam_msgs::srv::Segmentation_Request::_query_points_type arg)
  {
    msg_.query_points = std::move(arg);
    return Init_Segmentation_Request_query_labels(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Request msg_;
};

class Init_Segmentation_Request_image
{
public:
  Init_Segmentation_Request_image()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Segmentation_Request_query_points image(::ros2_sam_msgs::srv::Segmentation_Request::_image_type arg)
  {
    msg_.image = std::move(arg);
    return Init_Segmentation_Request_query_points(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::ros2_sam_msgs::srv::Segmentation_Request>()
{
  return ros2_sam_msgs::srv::builder::Init_Segmentation_Request_image();
}

}  // namespace ros2_sam_msgs


namespace ros2_sam_msgs
{

namespace srv
{

namespace builder
{

class Init_Segmentation_Response_logits
{
public:
  explicit Init_Segmentation_Response_logits(::ros2_sam_msgs::srv::Segmentation_Response & msg)
  : msg_(msg)
  {}
  ::ros2_sam_msgs::srv::Segmentation_Response logits(::ros2_sam_msgs::srv::Segmentation_Response::_logits_type arg)
  {
    msg_.logits = std::move(arg);
    return std::move(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Response msg_;
};

class Init_Segmentation_Response_scores
{
public:
  explicit Init_Segmentation_Response_scores(::ros2_sam_msgs::srv::Segmentation_Response & msg)
  : msg_(msg)
  {}
  Init_Segmentation_Response_logits scores(::ros2_sam_msgs::srv::Segmentation_Response::_scores_type arg)
  {
    msg_.scores = std::move(arg);
    return Init_Segmentation_Response_logits(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Response msg_;
};

class Init_Segmentation_Response_masks
{
public:
  Init_Segmentation_Response_masks()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Segmentation_Response_scores masks(::ros2_sam_msgs::srv::Segmentation_Response::_masks_type arg)
  {
    msg_.masks = std::move(arg);
    return Init_Segmentation_Response_scores(msg_);
  }

private:
  ::ros2_sam_msgs::srv::Segmentation_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::ros2_sam_msgs::srv::Segmentation_Response>()
{
  return ros2_sam_msgs::srv::builder::Init_Segmentation_Response_masks();
}

}  // namespace ros2_sam_msgs

#endif  // ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__BUILDER_HPP_
