#pragma once

#include <chrono>
#include <cstddef>
#include <deque>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"

namespace hz_subscriber
{

class HzDummySubscriber : public rclcpp::Node {
 public:
  explicit HzDummySubscriber(const rclcpp::NodeOptions &options);

 private:
  void image_callback(sensor_msgs::msg::Image::ConstSharedPtr msg);
  void report_stats();

  std::string  topic_;
  double       report_period_sec_;
  std::size_t  count_;
  rclcpp::Time last_time_;
  rclcpp::Time last_msg_time_;

  std::deque<double> deltas_;
  std::size_t        window_size_;

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr sub_;
  rclcpp::TimerBase::SharedPtr                             timer_;
};

} // namespace hz_subscriber