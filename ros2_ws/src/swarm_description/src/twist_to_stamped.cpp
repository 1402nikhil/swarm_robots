// #include "rclcpp/rclcpp.hpp"
// #include "geometry_msgs/msg/twist.hpp"
// #include "geometry_msgs/msg/twist_stamped.hpp"

// class TwistToStampedNode : public rclcpp::Node
// {
// public:
//     TwistToStampedNode()
//     : Node("twist_to_stamped")
//     {
//         twist_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
//             "/cmd_vel", 10,
//             std::bind(&TwistToStampedNode::twist_callback, this, std::placeholders::_1));

//         twist_stamped_pub_ = this->create_publisher<geometry_msgs::msg::TwistStamped>(
//             "/diff_drive_controller/cmd_vel", 10);
//     }

// private:
//     void twist_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
//     {
//         geometry_msgs::msg::TwistStamped stamped_msg;
//         stamped_msg.header.stamp = this->get_clock()->now();
//         stamped_msg.header.frame_id = "base_footprint";  // Change as needed

//         stamped_msg.twist.linear.x = msg->linear.x;
//         stamped_msg.twist.angular.z = msg->angular.z;

//         twist_stamped_pub_->publish(stamped_msg);
//     }

//     rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;
//     rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr twist_stamped_pub_;
// };

// int main(int argc, char *argv[])
// {
//     rclcpp::init(argc, argv);
//     rclcpp::spin(std::make_shared<TwistToStampedNode>());
//     rclcpp::shutdown();
//     return 0;
// }

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"

class TwistToStampedNode : public rclcpp::Node
{
public:
    TwistToStampedNode()
    : Node("twist_to_stamped")
    {
        // Declare parameters
        this->declare_parameter<std::string>("input_topic",  "cmd_vel");                      // relative → /adi/cmd_vel
        this->declare_parameter<std::string>("output_topic", "diff_drive_controller/cmd_vel"); // relative → /adi/diff_drive_controller/cmd_vel
        this->declare_parameter<std::string>("frame_id",     "base_footprint");               // overridden from launch

        std::string input_topic  = this->get_parameter("input_topic").as_string();
        std::string output_topic = this->get_parameter("output_topic").as_string();
        frame_id_ = this->get_parameter("frame_id").as_string();

        RCLCPP_INFO(this->get_logger(), "Subscribing to: '%s'", input_topic.c_str());
        RCLCPP_INFO(this->get_logger(), "Publishing to:  '%s'", output_topic.c_str());
        RCLCPP_INFO(this->get_logger(), "Using frame_id: '%s'", frame_id_.c_str());

        twist_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
            input_topic, 10,
            std::bind(&TwistToStampedNode::twist_callback, this, std::placeholders::_1));

        twist_stamped_pub_ = this->create_publisher<geometry_msgs::msg::TwistStamped>(
            output_topic, 10);
    }

private:
    void twist_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
    {
        geometry_msgs::msg::TwistStamped stamped_msg;
        stamped_msg.header.stamp    = this->get_clock()->now();
        stamped_msg.header.frame_id = frame_id_;

        stamped_msg.twist.linear.x  = msg->linear.x;
        stamped_msg.twist.angular.z = msg->angular.z;

        twist_stamped_pub_->publish(stamped_msg);
    }

    std::string frame_id_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;
    rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr twist_stamped_pub_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TwistToStampedNode>());
    rclcpp::shutdown();
    return 0;
}