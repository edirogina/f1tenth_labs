#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "ackermann_msgs/msg/ackermann_drive_stamped.hpp"

using namespace std::chrono_literals;

class Talker : public rclcpp::Node {
public:
  Talker() : Node("talker") {
    this->declare_parameter<double>("v", 0.0);
    this->declare_parameter<double>("d", 0.0);

    pub_ = this->create_publisher<ackermann_msgs::msg::AckermannDriveStamped>("drive", 10);

    timer_ = this->create_wall_timer(1ms, std::bind(&Talker::on_timer, this));
  }

private:
  void on_timer() {
    double v = this->get_parameter("v").as_double();
    double d = this->get_parameter("d").as_double();

    ackermann_msgs::msg::AckermannDriveStamped msg;
    msg.drive.speed = v;
    msg.drive.steering_angle = d;

    pub_->publish(msg);
  }

  rclcpp::Publisher<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Talker>());
  rclcpp::shutdown();
  return 0;
}
