#include "hz_subscriber/hz_dummy_subscriber.hpp"

#include <chrono>
#include <cmath>
#include <functional>
#include <limits>
#include <utility>

#include "rclcpp_components/register_node_macro.hpp"

using namespace std::chrono_literals;

namespace hz_subscriber
{

HzDummySubscriber::HzDummySubscriber(const rclcpp::NodeOptions &options)
    : Node("hz_dummy_subscriber", options)
    , report_period_sec_(1.0)
    , count_(0)
    , window_size_(1000) {
  topic_             = this->declare_parameter<std::string>("topic", "/image_raw");
  report_period_sec_ = this->declare_parameter<double>("report_period_sec", 1.0);

  auto qos = rclcpp::SensorDataQoS();

  sub_ = this->create_subscription<sensor_msgs::msg::Image>(topic_, qos, std::bind(&HzDummySubscriber::image_callback, this, std::placeholders::_1));

  last_time_     = this->now();
  last_msg_time_ = rclcpp::Time(0, 0, RCL_ROS_TIME);

  timer_ = this->create_wall_timer(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::duration<double>(report_period_sec_)),
                                   std::bind(&HzDummySubscriber::report_stats, this));
}

void HzDummySubscriber::image_callback(sensor_msgs::msg::Image::ConstSharedPtr msg) {
  auto now = this->now();

  if (last_msg_time_.nanoseconds() != 0) {
    double delta_sec = (now - last_msg_time_).seconds();

    deltas_.push_back(delta_sec);
    if (deltas_.size() > window_size_) {
      deltas_.pop_front();
    }
  }

  last_msg_time_ = now;
  ++count_;
}

void HzDummySubscriber::report_stats() {
  auto         now      = this->now();
  const double dt_total = (now - last_time_).seconds();

  if (dt_total <= 0.0 || deltas_.empty()) {
    return;
  }

  const double avg_rate = static_cast<double>(count_) / dt_total;

  double min_delta = std::numeric_limits<double>::max();
  double max_delta = std::numeric_limits<double>::lowest();
  double sum       = 0.0;

  for (const double delta : deltas_) {
    if (delta < min_delta) {
      min_delta = delta;
    }
    if (delta > max_delta) {
      max_delta = delta;
    }
    sum += delta;
  }

  const double mean        = sum / static_cast<double>(deltas_.size());
  double       sum_sq_diff = 0.0;

  for (const double delta : deltas_) {
    const double diff = delta - mean;
    sum_sq_diff += diff * diff;
  }

  const double std_dev = std::sqrt(sum_sq_diff / static_cast<double>(deltas_.size()));

  RCLCPP_INFO(this->get_logger(),
              "average rate: %.3f\n"
              "\tmin: %.3fs max: %.3fs std dev: %.5fs window: %zu",
              avg_rate, min_delta, max_delta, std_dev, deltas_.size());

  count_     = 0;
  last_time_ = now;
}

} // namespace hz_subscriber

RCLCPP_COMPONENTS_REGISTER_NODE(hz_subscriber::HzDummySubscriber)