#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "mini_burro_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__ImuCounts() -> *const std::ffi::c_void;
}

#[link(name = "mini_burro_msgs__rosidl_generator_c")]
extern "C" {
    fn mini_burro_msgs__msg__ImuCounts__init(msg: *mut ImuCounts) -> bool;
    fn mini_burro_msgs__msg__ImuCounts__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ImuCounts>, size: usize) -> bool;
    fn mini_burro_msgs__msg__ImuCounts__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ImuCounts>);
    fn mini_burro_msgs__msg__ImuCounts__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ImuCounts>, out_seq: *mut rosidl_runtime_rs::Sequence<ImuCounts>) -> bool;
}

// Corresponds to mini_burro_msgs__msg__ImuCounts
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// ROS receipt time, followed by the original wrapping micros() value.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ImuCounts {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub zumo_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ax: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub ay: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub az: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub gx: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub gy: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub gz: i16,

}



impl Default for ImuCounts {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mini_burro_msgs__msg__ImuCounts__init(&mut msg as *mut _) {
        panic!("Call to mini_burro_msgs__msg__ImuCounts__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ImuCounts {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__ImuCounts__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__ImuCounts__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__ImuCounts__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ImuCounts {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ImuCounts where Self: Sized {
  const TYPE_NAME: &'static str = "mini_burro_msgs/msg/ImuCounts";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__ImuCounts() }
  }
}


#[link(name = "mini_burro_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__EncoderTicks() -> *const std::ffi::c_void;
}

#[link(name = "mini_burro_msgs__rosidl_generator_c")]
extern "C" {
    fn mini_burro_msgs__msg__EncoderTicks__init(msg: *mut EncoderTicks) -> bool;
    fn mini_burro_msgs__msg__EncoderTicks__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<EncoderTicks>, size: usize) -> bool;
    fn mini_burro_msgs__msg__EncoderTicks__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<EncoderTicks>);
    fn mini_burro_msgs__msg__EncoderTicks__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<EncoderTicks>, out_seq: *mut rosidl_runtime_rs::Sequence<EncoderTicks>) -> bool;
}

// Corresponds to mini_burro_msgs__msg__EncoderTicks
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// ROS receipt time, followed by the original wrapping micros() value.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EncoderTicks {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub zumo_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub left: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub right: i32,

}



impl Default for EncoderTicks {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mini_burro_msgs__msg__EncoderTicks__init(&mut msg as *mut _) {
        panic!("Call to mini_burro_msgs__msg__EncoderTicks__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for EncoderTicks {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__EncoderTicks__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__EncoderTicks__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__EncoderTicks__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for EncoderTicks {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for EncoderTicks where Self: Sized {
  const TYPE_NAME: &'static str = "mini_burro_msgs/msg/EncoderTicks";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__EncoderTicks() }
  }
}


#[link(name = "mini_burro_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__Proximity() -> *const std::ffi::c_void;
}

#[link(name = "mini_burro_msgs__rosidl_generator_c")]
extern "C" {
    fn mini_burro_msgs__msg__Proximity__init(msg: *mut Proximity) -> bool;
    fn mini_burro_msgs__msg__Proximity__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Proximity>, size: usize) -> bool;
    fn mini_burro_msgs__msg__Proximity__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Proximity>);
    fn mini_burro_msgs__msg__Proximity__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Proximity>, out_seq: *mut rosidl_runtime_rs::Sequence<Proximity>) -> bool;
}

// Corresponds to mini_burro_msgs__msg__Proximity
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// ROS receipt time, followed by the original wrapping micros() value.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Proximity {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub zumo_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub left: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub front_left: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub front_right: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub right: u8,

}



impl Default for Proximity {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mini_burro_msgs__msg__Proximity__init(&mut msg as *mut _) {
        panic!("Call to mini_burro_msgs__msg__Proximity__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Proximity {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__Proximity__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__Proximity__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__Proximity__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Proximity {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Proximity where Self: Sized {
  const TYPE_NAME: &'static str = "mini_burro_msgs/msg/Proximity";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__Proximity() }
  }
}


#[link(name = "mini_burro_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__MotorPower() -> *const std::ffi::c_void;
}

#[link(name = "mini_burro_msgs__rosidl_generator_c")]
extern "C" {
    fn mini_burro_msgs__msg__MotorPower__init(msg: *mut MotorPower) -> bool;
    fn mini_burro_msgs__msg__MotorPower__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MotorPower>, size: usize) -> bool;
    fn mini_burro_msgs__msg__MotorPower__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MotorPower>);
    fn mini_burro_msgs__msg__MotorPower__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MotorPower>, out_seq: *mut rosidl_runtime_rs::Sequence<MotorPower>) -> bool;
}

// Corresponds to mini_burro_msgs__msg__MotorPower
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Signed motor power, not velocity

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorPower {

    // This member is not documented.
    #[allow(missing_docs)]
    pub left: i16,


    // This member is not documented.
    #[allow(missing_docs)]
    pub right: i16,

}



impl Default for MotorPower {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mini_burro_msgs__msg__MotorPower__init(&mut msg as *mut _) {
        panic!("Call to mini_burro_msgs__msg__MotorPower__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MotorPower {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__MotorPower__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__MotorPower__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__MotorPower__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MotorPower {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MotorPower where Self: Sized {
  const TYPE_NAME: &'static str = "mini_burro_msgs/msg/MotorPower";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__MotorPower() }
  }
}


#[link(name = "mini_burro_msgs__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__ProximityStrength() -> *const std::ffi::c_void;
}

#[link(name = "mini_burro_msgs__rosidl_generator_c")]
extern "C" {
    fn mini_burro_msgs__msg__ProximityStrength__init(msg: *mut ProximityStrength) -> bool;
    fn mini_burro_msgs__msg__ProximityStrength__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ProximityStrength>, size: usize) -> bool;
    fn mini_burro_msgs__msg__ProximityStrength__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ProximityStrength>);
    fn mini_burro_msgs__msg__ProximityStrength__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ProximityStrength>, out_seq: *mut rosidl_runtime_rs::Sequence<ProximityStrength>) -> bool;
}

// Corresponds to mini_burro_msgs__msg__ProximityStrength
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// Fraction of brightness levels detected, [0, 1]. No distance calibration.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ProximityStrength {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,


    // This member is not documented.
    #[allow(missing_docs)]
    pub zumo_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub left: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub front_left: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub front_right: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub right: f32,

}



impl Default for ProximityStrength {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !mini_burro_msgs__msg__ProximityStrength__init(&mut msg as *mut _) {
        panic!("Call to mini_burro_msgs__msg__ProximityStrength__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ProximityStrength {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__ProximityStrength__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__ProximityStrength__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { mini_burro_msgs__msg__ProximityStrength__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ProximityStrength {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ProximityStrength where Self: Sized {
  const TYPE_NAME: &'static str = "mini_burro_msgs/msg/ProximityStrength";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__mini_burro_msgs__msg__ProximityStrength() }
  }
}


