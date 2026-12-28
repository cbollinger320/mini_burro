#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to mini_burro_msgs__msg__ImuCounts
/// ROS receipt time, followed by the original wrapping micros() value.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ImuCounts {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ImuCounts::default())
  }
}

impl rosidl_runtime_rs::Message for ImuCounts {
  type RmwMsg = super::msg::rmw::ImuCounts;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        zumo_us: msg.zumo_us,
        ax: msg.ax,
        ay: msg.ay,
        az: msg.az,
        gx: msg.gx,
        gy: msg.gy,
        gz: msg.gz,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      zumo_us: msg.zumo_us,
      ax: msg.ax,
      ay: msg.ay,
      az: msg.az,
      gx: msg.gx,
      gy: msg.gy,
      gz: msg.gz,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      zumo_us: msg.zumo_us,
      ax: msg.ax,
      ay: msg.ay,
      az: msg.az,
      gx: msg.gx,
      gy: msg.gy,
      gz: msg.gz,
    }
  }
}


// Corresponds to mini_burro_msgs__msg__EncoderTicks
/// ROS receipt time, followed by the original wrapping micros() value.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct EncoderTicks {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::EncoderTicks::default())
  }
}

impl rosidl_runtime_rs::Message for EncoderTicks {
  type RmwMsg = super::msg::rmw::EncoderTicks;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        zumo_us: msg.zumo_us,
        left: msg.left,
        right: msg.right,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      zumo_us: msg.zumo_us,
      left: msg.left,
      right: msg.right,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      zumo_us: msg.zumo_us,
      left: msg.left,
      right: msg.right,
    }
  }
}


// Corresponds to mini_burro_msgs__msg__Proximity
/// ROS receipt time, followed by the original wrapping micros() value.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Proximity {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::Proximity::default())
  }
}

impl rosidl_runtime_rs::Message for Proximity {
  type RmwMsg = super::msg::rmw::Proximity;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        zumo_us: msg.zumo_us,
        left: msg.left,
        front_left: msg.front_left,
        front_right: msg.front_right,
        right: msg.right,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      zumo_us: msg.zumo_us,
      left: msg.left,
      front_left: msg.front_left,
      front_right: msg.front_right,
      right: msg.right,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      zumo_us: msg.zumo_us,
      left: msg.left,
      front_left: msg.front_left,
      front_right: msg.front_right,
      right: msg.right,
    }
  }
}


// Corresponds to mini_burro_msgs__msg__MotorPower
/// Signed motor power, not velocity

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MotorPower::default())
  }
}

impl rosidl_runtime_rs::Message for MotorPower {
  type RmwMsg = super::msg::rmw::MotorPower;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        left: msg.left,
        right: msg.right,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      left: msg.left,
      right: msg.right,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      left: msg.left,
      right: msg.right,
    }
  }
}


// Corresponds to mini_burro_msgs__msg__ProximityStrength
/// Fraction of brightness levels detected, [0, 1]. No distance calibration.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ProximityStrength {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ProximityStrength::default())
  }
}

impl rosidl_runtime_rs::Message for ProximityStrength {
  type RmwMsg = super::msg::rmw::ProximityStrength;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        zumo_us: msg.zumo_us,
        left: msg.left,
        front_left: msg.front_left,
        front_right: msg.front_right,
        right: msg.right,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
      zumo_us: msg.zumo_us,
      left: msg.left,
      front_left: msg.front_left,
      front_right: msg.front_right,
      right: msg.right,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      zumo_us: msg.zumo_us,
      left: msg.left,
      front_left: msg.front_left,
      front_right: msg.front_right,
      right: msg.right,
    }
  }
}


