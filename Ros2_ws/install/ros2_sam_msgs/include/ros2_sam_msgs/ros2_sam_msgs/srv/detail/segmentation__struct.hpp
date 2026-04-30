// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from ros2_sam_msgs:srv/Segmentation.idl
// generated code does not contain a copyright notice

#ifndef ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__STRUCT_HPP_
#define ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'image'
#include "sensor_msgs/msg/detail/image__struct.hpp"
// Member 'query_points'
#include "geometry_msgs/msg/detail/point__struct.hpp"
// Member 'boxes'
#include "std_msgs/msg/detail/int32_multi_array__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ros2_sam_msgs__srv__Segmentation_Request __attribute__((deprecated))
#else
# define DEPRECATED__ros2_sam_msgs__srv__Segmentation_Request __declspec(deprecated)
#endif

namespace ros2_sam_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct Segmentation_Request_
{
  using Type = Segmentation_Request_<ContainerAllocator>;

  explicit Segmentation_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : image(_init),
    boxes(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->multimask = false;
      this->logits = false;
    }
  }

  explicit Segmentation_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : image(_alloc, _init),
    boxes(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->multimask = false;
      this->logits = false;
    }
  }

  // field types and members
  using _image_type =
    sensor_msgs::msg::Image_<ContainerAllocator>;
  _image_type image;
  using _query_points_type =
    std::vector<geometry_msgs::msg::Point_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<geometry_msgs::msg::Point_<ContainerAllocator>>>;
  _query_points_type query_points;
  using _query_labels_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _query_labels_type query_labels;
  using _boxes_type =
    std_msgs::msg::Int32MultiArray_<ContainerAllocator>;
  _boxes_type boxes;
  using _multimask_type =
    bool;
  _multimask_type multimask;
  using _logits_type =
    bool;
  _logits_type logits;

  // setters for named parameter idiom
  Type & set__image(
    const sensor_msgs::msg::Image_<ContainerAllocator> & _arg)
  {
    this->image = _arg;
    return *this;
  }
  Type & set__query_points(
    const std::vector<geometry_msgs::msg::Point_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<geometry_msgs::msg::Point_<ContainerAllocator>>> & _arg)
  {
    this->query_points = _arg;
    return *this;
  }
  Type & set__query_labels(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->query_labels = _arg;
    return *this;
  }
  Type & set__boxes(
    const std_msgs::msg::Int32MultiArray_<ContainerAllocator> & _arg)
  {
    this->boxes = _arg;
    return *this;
  }
  Type & set__multimask(
    const bool & _arg)
  {
    this->multimask = _arg;
    return *this;
  }
  Type & set__logits(
    const bool & _arg)
  {
    this->logits = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ros2_sam_msgs__srv__Segmentation_Request
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ros2_sam_msgs__srv__Segmentation_Request
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Segmentation_Request_ & other) const
  {
    if (this->image != other.image) {
      return false;
    }
    if (this->query_points != other.query_points) {
      return false;
    }
    if (this->query_labels != other.query_labels) {
      return false;
    }
    if (this->boxes != other.boxes) {
      return false;
    }
    if (this->multimask != other.multimask) {
      return false;
    }
    if (this->logits != other.logits) {
      return false;
    }
    return true;
  }
  bool operator!=(const Segmentation_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Segmentation_Request_

// alias to use template instance with default allocator
using Segmentation_Request =
  ros2_sam_msgs::srv::Segmentation_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace ros2_sam_msgs


// Include directives for member types
// Member 'masks'
// Member 'logits'
// already included above
// #include "sensor_msgs/msg/detail/image__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ros2_sam_msgs__srv__Segmentation_Response __attribute__((deprecated))
#else
# define DEPRECATED__ros2_sam_msgs__srv__Segmentation_Response __declspec(deprecated)
#endif

namespace ros2_sam_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct Segmentation_Response_
{
  using Type = Segmentation_Response_<ContainerAllocator>;

  explicit Segmentation_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
  }

  explicit Segmentation_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_init;
    (void)_alloc;
  }

  // field types and members
  using _masks_type =
    std::vector<sensor_msgs::msg::Image_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<sensor_msgs::msg::Image_<ContainerAllocator>>>;
  _masks_type masks;
  using _scores_type =
    std::vector<float, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<float>>;
  _scores_type scores;
  using _logits_type =
    std::vector<sensor_msgs::msg::Image_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<sensor_msgs::msg::Image_<ContainerAllocator>>>;
  _logits_type logits;

  // setters for named parameter idiom
  Type & set__masks(
    const std::vector<sensor_msgs::msg::Image_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<sensor_msgs::msg::Image_<ContainerAllocator>>> & _arg)
  {
    this->masks = _arg;
    return *this;
  }
  Type & set__scores(
    const std::vector<float, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<float>> & _arg)
  {
    this->scores = _arg;
    return *this;
  }
  Type & set__logits(
    const std::vector<sensor_msgs::msg::Image_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<sensor_msgs::msg::Image_<ContainerAllocator>>> & _arg)
  {
    this->logits = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ros2_sam_msgs__srv__Segmentation_Response
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ros2_sam_msgs__srv__Segmentation_Response
    std::shared_ptr<ros2_sam_msgs::srv::Segmentation_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Segmentation_Response_ & other) const
  {
    if (this->masks != other.masks) {
      return false;
    }
    if (this->scores != other.scores) {
      return false;
    }
    if (this->logits != other.logits) {
      return false;
    }
    return true;
  }
  bool operator!=(const Segmentation_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Segmentation_Response_

// alias to use template instance with default allocator
using Segmentation_Response =
  ros2_sam_msgs::srv::Segmentation_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace ros2_sam_msgs

namespace ros2_sam_msgs
{

namespace srv
{

struct Segmentation
{
  using Request = ros2_sam_msgs::srv::Segmentation_Request;
  using Response = ros2_sam_msgs::srv::Segmentation_Response;
};

}  // namespace srv

}  // namespace ros2_sam_msgs

#endif  // ROS2_SAM_MSGS__SRV__DETAIL__SEGMENTATION__STRUCT_HPP_
