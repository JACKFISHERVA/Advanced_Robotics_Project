#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "ros2_sam_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__ros2_sam_msgs__srv__Segmentation_Request() -> *const std::ffi::c_void;
}

#[link(name = "ros2_sam_msgs__rosidl_generator_c")]
extern "C" {
    fn ros2_sam_msgs__srv__Segmentation_Request__init(msg: *mut Segmentation_Request) -> bool;
    fn ros2_sam_msgs__srv__Segmentation_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Segmentation_Request>, size: usize) -> bool;
    fn ros2_sam_msgs__srv__Segmentation_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Segmentation_Request>);
    fn ros2_sam_msgs__srv__Segmentation_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Segmentation_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<Segmentation_Request>) -> bool;
}

// Corresponds to ros2_sam_msgs__srv__Segmentation_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Segmentation_Request {
    /// Image to segment
    pub image: sensor_msgs::msg::rmw::Image,

    /// Points to start segmentation from
    pub query_points: rosidl_runtime_rs::Sequence<geometry_msgs::msg::rmw::Point>,

    /// Mark points as positive or negative samples
    pub query_labels: rosidl_runtime_rs::Sequence<i32>,

    /// Boxes can only be positive samples
    pub boxes: std_msgs::msg::rmw::Int32MultiArray,

    /// Generate multiple masks
    pub multimask: bool,

    /// Send back logits
    pub logits: bool,

}



impl Default for Segmentation_Request {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !ros2_sam_msgs__srv__Segmentation_Request__init(&mut msg as *mut _) {
        panic!("Call to ros2_sam_msgs__srv__Segmentation_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Segmentation_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { ros2_sam_msgs__srv__Segmentation_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { ros2_sam_msgs__srv__Segmentation_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { ros2_sam_msgs__srv__Segmentation_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Segmentation_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Segmentation_Request where Self: Sized {
  const TYPE_NAME: &'static str = "ros2_sam_msgs/srv/Segmentation_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__ros2_sam_msgs__srv__Segmentation_Request() }
  }
}


#[link(name = "ros2_sam_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__ros2_sam_msgs__srv__Segmentation_Response() -> *const std::ffi::c_void;
}

#[link(name = "ros2_sam_msgs__rosidl_generator_c")]
extern "C" {
    fn ros2_sam_msgs__srv__Segmentation_Response__init(msg: *mut Segmentation_Response) -> bool;
    fn ros2_sam_msgs__srv__Segmentation_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Segmentation_Response>, size: usize) -> bool;
    fn ros2_sam_msgs__srv__Segmentation_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Segmentation_Response>);
    fn ros2_sam_msgs__srv__Segmentation_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Segmentation_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<Segmentation_Response>) -> bool;
}

// Corresponds to ros2_sam_msgs__srv__Segmentation_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Segmentation_Response {
    /// Masks generated for the query
    pub masks: rosidl_runtime_rs::Sequence<sensor_msgs::msg::rmw::Image>,

    /// Scores for the masks
    pub scores: rosidl_runtime_rs::Sequence<f32>,

    /// Logit activations of the masks
    pub logits: rosidl_runtime_rs::Sequence<sensor_msgs::msg::rmw::Image>,

}



impl Default for Segmentation_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !ros2_sam_msgs__srv__Segmentation_Response__init(&mut msg as *mut _) {
        panic!("Call to ros2_sam_msgs__srv__Segmentation_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Segmentation_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { ros2_sam_msgs__srv__Segmentation_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { ros2_sam_msgs__srv__Segmentation_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { ros2_sam_msgs__srv__Segmentation_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Segmentation_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Segmentation_Response where Self: Sized {
  const TYPE_NAME: &'static str = "ros2_sam_msgs/srv/Segmentation_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__ros2_sam_msgs__srv__Segmentation_Response() }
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


