// #include <memory>
// #include "rclcpp/rclcpp.hpp"
// #include "sensor_msgs/msg/imu.hpp"

// class ImuHeaderFixer : public rclcpp::Node
// {
// public:
//   ImuHeaderFixer() : Node("imu_header_fixer")
//   {
//     // --- CONFIGURATION ---
//     std::string input_topic = "/imu_data";
//     std::string output_topic = "/imu/data";
//     frame_id_ = "imu_link";
//     // ---------------------

//     // Initialize Publisher
//     publisher_ = this->create_publisher<sensor_msgs::msg::Imu>(output_topic, 10);

//     // Initialize Subscriber
//     subscription_ = this->create_subscription<sensor_msgs::msg::Imu>(
//       input_topic, 
//       10, 
//       std::bind(&ImuHeaderFixer::topic_callback, this, std::placeholders::_1)
//     );

//     RCLCPP_INFO(this->get_logger(), "Fixer node started. Remapping %s -> %s", 
//                 input_topic.c_str(), output_topic.c_str());
//   }

// private:
//   void topic_callback(const sensor_msgs::msg::Imu::SharedPtr msg) const
//   {
//     // Create a copy of the message to modify it
//     auto fixed_msg = *msg;

//     // 1. Update the timestamp to the current ROS time
//     fixed_msg.header.stamp = this->get_clock()->now();

//     // 2. Add the frame_id
//     fixed_msg.header.frame_id = frame_id_;

//     // 3. Publish the "fixed" message
//     publisher_->publish(fixed_msg);
//   }

//   std::string frame_id_;
//   rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr publisher_;
//   rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr subscription_;
// };

// int main(int argc, char * argv[])
// {
//   rclcpp::init(argc, argv);
//   rclcpp::spin(std::make_shared<ImuHeaderFixer>());
//   rclcpp::shutdown();
//   return 0;
// }

#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"

class ImuHeaderFixer : public rclcpp::Node
{
public:
  ImuHeaderFixer() : Node("imu_header_fixer")
  {
    // Declare parameters with defaults — can be overridden from launch file
    this->declare_parameter<std::string>("input_topic",  "imu_data");   // relative
    this->declare_parameter<std::string>("output_topic", "imu/data");   // relative
    this->declare_parameter<std::string>("frame_id",     "imu_link");

    // Get parameters
    std::string input_topic  = this->get_parameter("input_topic").as_string();
    std::string output_topic = this->get_parameter("output_topic").as_string();
    frame_id_ = this->get_parameter("frame_id").as_string();

    // Relative topic names → automatically namespaced by ROS2
    // e.g. under /adi namespace: imu_data → /adi/imu_data
    publisher_ = this->create_publisher<sensor_msgs::msg::Imu>(output_topic, 10);

    subscription_ = this->create_subscription<sensor_msgs::msg::Imu>(
      input_topic,
      10,
      std::bind(&ImuHeaderFixer::topic_callback, this, std::placeholders::_1)
    );

    RCLCPP_INFO(this->get_logger(), "Fixer node started. Remapping %s -> %s",
                input_topic.c_str(), output_topic.c_str());
  }

private:
  void topic_callback(const sensor_msgs::msg::Imu::SharedPtr msg) const
  {
    auto fixed_msg = *msg;
    fixed_msg.header.stamp    = this->get_clock()->now();
    fixed_msg.header.frame_id = frame_id_;
    publisher_->publish(fixed_msg);
  }

  std::string frame_id_;
  rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr publisher_;
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ImuHeaderFixer>());
  rclcpp::shutdown();
  return 0;
}