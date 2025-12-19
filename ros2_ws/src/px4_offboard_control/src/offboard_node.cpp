#include <rclcpp/rclcpp.hpp>
#include <px4_msgs/msg/offboard_control_mode.hpp>
#include <px4_msgs/msg/trajectory_setpoint.hpp>
#include <px4_msgs/msg/vehicle_command.hpp>

using namespace std::chrono_literals;

class OffboardControl : public rclcpp::Node
{
public:
  OffboardControl() : Node("offboard_control")
  {
    offboard_mode_pub_ =
        create_publisher<px4_msgs::msg::OffboardControlMode>("/fmu/in/offboard_control_mode", 10);

    trajectory_pub_ =
        create_publisher<px4_msgs::msg::TrajectorySetpoint>("/fmu/in/trajectory_setpoint", 10);

    vehicle_cmd_pub_ =
        create_publisher<px4_msgs::msg::VehicleCommand>("/fmu/in/vehicle_command", 10);

    timer_ = create_wall_timer(100ms, std::bind(&OffboardControl::timer_callback, this));
  }

private:
  void timer_callback()
  {
    counter_++;

    publish_offboard_control_mode();
    publish_trajectory_setpoint();

    if (counter_ == 20)
    {
      set_offboard_mode();
    }

    if (counter_ == 40)
    {
      arm();
    }
  }

  void publish_offboard_control_mode()
  {
    px4_msgs::msg::OffboardControlMode msg{};
    msg.position = true;
    msg.timestamp = now().nanoseconds() / 1000;
    offboard_mode_pub_->publish(msg);
  }

  void publish_trajectory_setpoint()
  {
    px4_msgs::msg::TrajectorySetpoint msg{};
    msg.position = {0.0, 0.0, -2.0}; // hover 2m
    msg.yaw = 0.0;
    msg.timestamp = now().nanoseconds() / 1000;
    trajectory_pub_->publish(msg);
  }

  void arm()
  {
    send_vehicle_command(px4_msgs::msg::VehicleCommand::VEHICLE_CMD_COMPONENT_ARM_DISARM, 1.0);
  }

  void set_offboard_mode()
  {
    send_vehicle_command(px4_msgs::msg::VehicleCommand::VEHICLE_CMD_DO_SET_MODE, 1, 6);
  }

  void send_vehicle_command(uint16_t command, float param1, float param2 = 0.0)
  {
    px4_msgs::msg::VehicleCommand msg{};
    msg.command = command;
    msg.param1 = param1;
    msg.param2 = param2;
    msg.target_system = 1;
    msg.target_component = 1;
    msg.source_system = 1;
    msg.source_component = 1;
    msg.from_external = true;
    msg.timestamp = now().nanoseconds() / 1000;
    vehicle_cmd_pub_->publish(msg);
  }

  rclcpp::Publisher<px4_msgs::msg::OffboardControlMode>::SharedPtr offboard_mode_pub_;
  rclcpp::Publisher<px4_msgs::msg::TrajectorySetpoint>::SharedPtr trajectory_pub_;
  rclcpp::Publisher<px4_msgs::msg::VehicleCommand>::SharedPtr vehicle_cmd_pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  uint64_t counter_ = 0;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<OffboardControl>());
  rclcpp::shutdown();
  return 0;
}
