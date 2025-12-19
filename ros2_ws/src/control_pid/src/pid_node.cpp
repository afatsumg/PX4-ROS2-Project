#include "rclcpp/rclcpp.hpp"
#include "control_pid/pid.hpp"

class PIDNode : public rclcpp::Node
{
public:
  PIDNode() : Node("pid_node"), pid_(1.0, 0.0, 0.0)
  {
    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(100),
        std::bind(&PIDNode::update, this));
  }

private:
  void update()
  {
    double output = pid_.compute(1.0, 0.5, 0.1);
    RCLCPP_INFO(this->get_logger(), "PID output: %.3f", output);
  }

  PID pid_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PIDNode>());
  rclcpp::shutdown();
  return 0;
}
