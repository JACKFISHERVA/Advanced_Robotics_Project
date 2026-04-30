#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};




// Corresponds to ros2_sam_msgs__srv__Segmentation_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Segmentation_Request {
    /// Image to segment
    pub image: sensor_msgs::msg::Image,

    /// Points to start segmentation from
    pub query_points: Vec<geometry_msgs::msg::Point>,

    /// Mark points as positive or negative samples
    pub query_labels: Vec<i32>,

    /// Boxes can only be positive samples
    pub boxes: std_msgs::msg::Int32MultiArray,

    /// Generate multiple masks
    pub multimask: bool,

    /// Send back logits
    pub logits: bool,

}



impl Default for Segmentation_Request {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::Segmentation_Request::default())
  }
}

impl rosidl_runtime_rs::Message for Segmentation_Request {
  type RmwMsg = super::srv::rmw::Segmentation_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        image: sensor_msgs::msg::Image::into_rmw_message(std::borrow::Cow::Owned(msg.image)).into_owned(),
        query_points: msg.query_points
          .into_iter()
          .map(|elem| geometry_msgs::msg::Point::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
        query_labels: msg.query_labels.into(),
        boxes: std_msgs::msg::Int32MultiArray::into_rmw_message(std::borrow::Cow::Owned(msg.boxes)).into_owned(),
        multimask: msg.multimask,
        logits: msg.logits,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        image: sensor_msgs::msg::Image::into_rmw_message(std::borrow::Cow::Borrowed(&msg.image)).into_owned(),
        query_points: msg.query_points
          .iter()
          .map(|elem| geometry_msgs::msg::Point::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
        query_labels: msg.query_labels.as_slice().into(),
        boxes: std_msgs::msg::Int32MultiArray::into_rmw_message(std::borrow::Cow::Borrowed(&msg.boxes)).into_owned(),
      multimask: msg.multimask,
      logits: msg.logits,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      image: sensor_msgs::msg::Image::from_rmw_message(msg.image),
      query_points: msg.query_points
          .into_iter()
          .map(geometry_msgs::msg::Point::from_rmw_message)
          .collect(),
      query_labels: msg.query_labels
          .into_iter()
          .collect(),
      boxes: std_msgs::msg::Int32MultiArray::from_rmw_message(msg.boxes),
      multimask: msg.multimask,
      logits: msg.logits,
    }
  }
}


// Corresponds to ros2_sam_msgs__srv__Segmentation_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Segmentation_Response {
    /// Masks generated for the query
    pub masks: Vec<sensor_msgs::msg::Image>,

    /// Scores for the masks
    pub scores: Vec<f32>,

    /// Logit activations of the masks
    pub logits: Vec<sensor_msgs::msg::Image>,

}



impl Default for Segmentation_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::Segmentation_Response::default())
  }
}

impl rosidl_runtime_rs::Message for Segmentation_Response {
  type RmwMsg = super::srv::rmw::Segmentation_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        masks: msg.masks
          .into_iter()
          .map(|elem| sensor_msgs::msg::Image::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
        scores: msg.scores.into(),
        logits: msg.logits
          .into_iter()
          .map(|elem| sensor_msgs::msg::Image::into_rmw_message(std::borrow::Cow::Owned(elem)).into_owned())
          .collect(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        masks: msg.masks
          .iter()
          .map(|elem| sensor_msgs::msg::Image::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
        scores: msg.scores.as_slice().into(),
        logits: msg.logits
          .iter()
          .map(|elem| sensor_msgs::msg::Image::into_rmw_message(std::borrow::Cow::Borrowed(elem)).into_owned())
          .collect(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      masks: msg.masks
          .into_iter()
          .map(sensor_msgs::msg::Image::from_rmw_message)
          .collect(),
      scores: msg.scores
          .into_iter()
          .collect(),
      logits: msg.logits
          .into_iter()
          .map(sensor_msgs::msg::Image::from_rmw_message)
          .collect(),
    }
  }
}






#[link(name = "ros2_sam_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__ros2_sam_msgs__srv__Segmentation() -> *const std::ffi::c_void;
}

// Corresponds to ros2_sam_msgs__srv__Segmentation
#[allow(missing_docs, non_camel_case_types)]
pub struct Segmentation;

impl rosidl_runtime_rs::Service for Segmentation {
    type Request = Segmentation_Request;
    type Response = Segmentation_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__ros2_sam_msgs__srv__Segmentation() }
    }
}


