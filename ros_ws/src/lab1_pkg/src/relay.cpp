#include "rclcpp/rclcpp.hpp"
#include "ackermann_msgs/msg/ackermann_drive_stamped.hpp"

class Relay : public rclcpp::Node {
public:
  Relay() : Node("relay") {
    pub_ = this->create_publisher<ackermann_msgs::msg::AckermannDriveStamped>("drive_relay", 10);

    sub_ = this->create_subscription<ackermann_msgs::msg::AckermannDriveStamped>(
      "drive", 10,
      std::bind(&Relay::cb, this, std::placeholders::_1)
    );
  }

private:
  void cb(const ackermann_msgs::msg::AckermannDriveStamped::SharedPtr msg_in) {
    ackermann_msgs::msg::AckermannDriveStamped msg_out = *msg_in;
    msg_out.drive.speed = msg_in->drive.speed * 3.0;
    msg_out.drive.steering_angle = msg_in->drive.steering_angle * 3.0;
    pub_->publish(msg_out);
  }

  rclcpp::Publisher<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr pub_;
  rclcpp::Subscription<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Relay>());
  rclcpp::shutdown();
  return 0;
}
