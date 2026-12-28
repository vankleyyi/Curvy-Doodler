#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.hpp>
#include <geometry_msgs/msg/pose.hpp>

class DrawNode : public rclcpp::Node // create node class, inherit from ROS2 node class
{
public:
    // Constructor: runs when instance created
    DrawNode()
        : Node("draw_node")
    {
        RCLCPP_INFO(
            this->get_logger(),
            "Draw Node started!");
    }
};

int main(int argc, char **argv) // entry point
{
    // Initialize ROS 2
    rclcpp::init(argc, argv);

    // Create node
    auto node = std::make_shared<DrawNode>();

    // Keep node running
    rclcpp::spin(node);

    // Shutdown ROS 2
    rclcpp::shutdown();

    return 0;
}
