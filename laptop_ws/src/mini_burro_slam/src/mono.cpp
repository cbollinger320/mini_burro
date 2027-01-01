#include <algorithm>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <opencv2/imgcodecs.hpp>
#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/path.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>
#include <std_msgs/msg/int32.hpp>
#include <System.h>

using Frame = sensor_msgs::msg::CompressedImage;
using Pose = geometry_msgs::msg::PoseStamped;
using Path = nav_msgs::msg::Path;
using State = std_msgs::msg::Int32;

class Mono : public rclcpp::Node {
 public:
  Mono() : Node("mini_burro_slam") {
    const auto vocab = declare_parameter<std::string>("vocabulary", "");
    const auto settings = declare_parameter<std::string>("settings", "");
    if (!std::ifstream(vocab) || !std::ifstream(settings))
      throw std::runtime_error("Provide readable vocabulary and settings paths");
    cv::FileStorage cfg(settings, cv::FileStorage::READ);
    width_ = static_cast<int>(cfg["Camera.width"]);
    height_ = static_cast<int>(cfg["Camera.height"]);
    if (width_ <= 0 || height_ <= 0 || !(cfg["Camera1.fx"].real() > 0) ||
        !(cfg["Camera1.fy"].real() > 0))
      throw std::runtime_error("Generate settings from calibration first");

    slam_ = std::make_unique<ORB_SLAM3::System>(
        vocab, settings, ORB_SLAM3::System::MONOCULAR, false);
    pose_pub_ = create_publisher<Pose>("visual/pose", 5);
    path_pub_ = create_publisher<Path>("visual/path", 1);
    state_pub_ = create_publisher<State>("visual/state", 5);
    sub_ = create_subscription<Frame>("camera/image_raw/compressed",
        rclcpp::SensorDataQoS().keep_last(1),
        [this](Frame::ConstSharedPtr msg) { process(*msg); });
  }

  ~Mono() override { if (slam_) slam_->Shutdown(); }

 private:
  void process(const Frame &msg) {
    const auto ns = rclcpp::Time(msg.header.stamp).nanoseconds();
    if (ns <= last_ns_ || msg.data.empty()) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
                           "Empty frame or non-increasing timestamp. Restart for bag rewind.");
      return;
    }
    cv::Mat gray;
    try {
      gray = cv::imdecode(msg.data, cv::IMREAD_GRAYSCALE);
    } catch (const cv::Exception &e) {
      RCLCPP_WARN(get_logger(), "Decode failed: %s", e.what());
      return;
    }
    if (gray.empty() || gray.cols != width_ || gray.rows != height_) {
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
          "Bad image or calibration mismatch. Got %dx%d, expected %dx%d",
          gray.cols, gray.rows, width_, height_);
      return;
    }
    last_ns_ = ns;
    const auto Tcw = slam_->TrackMonocular(gray, ns * 1e-9);
    State state;
    state.data = slam_->GetTrackingState();
    state_pub_->publish(state);
    Pose pose;
    pose.header.stamp = msg.header.stamp;
    pose.header.frame_id = "visual_world";
    path_.header = pose.header;
    if (state.data != ORB_SLAM3::Tracking::OK) {
      if (!path_.poses.empty()) {
        path_.poses.clear();
        path_pub_->publish(path_);
      }
      return;
    }
    // World-to-camera becomes camera-in-world. Keep native optical axes
    // and arbitrary monocular scale isolated from the metric TF tree.
    const auto Twc = Tcw.inverse();
    const auto t = Twc.translation();
    const auto q = Twc.unit_quaternion();
    if (!t.allFinite() || !q.coeffs().allFinite()) return;
    pose.pose.position.x = t.x();
    pose.pose.position.y = t.y();
    pose.pose.position.z = t.z();
    pose.pose.orientation.x = q.x();
    pose.pose.orientation.y = q.y();
    pose.pose.orientation.z = q.z();
    pose.pose.orientation.w = q.w();
    pose_pub_->publish(pose);
    if (path_pub_->get_subscription_count() > 0) {
      if (path_.poses.size() >= 500) path_.poses.erase(path_.poses.begin());
      path_.poses.push_back(pose);
      path_pub_->publish(path_);
    }
  }

  int width_, height_;
  int64_t last_ns_ = 0;
  Path path_;
  std::unique_ptr<ORB_SLAM3::System> slam_;
  rclcpp::Subscription<Frame>::SharedPtr sub_;
  rclcpp::Publisher<Pose>::SharedPtr pose_pub_;
  rclcpp::Publisher<Path>::SharedPtr path_pub_;
  rclcpp::Publisher<State>::SharedPtr state_pub_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  try {
    rclcpp::spin(std::make_shared<Mono>());
  } catch (const std::exception &e) {
    RCLCPP_ERROR(rclcpp::get_logger("mini_burro_slam"), "%s", e.what());
    rclcpp::shutdown();
    return 1;
  }
  rclcpp::shutdown();
  return 0;
}
