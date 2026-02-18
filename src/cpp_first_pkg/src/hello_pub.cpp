// ===============================================
// ROS2 C++ HELLO WORLD PUBLISHER NODE
// ===============================================

// Include ROS2 C++ core library
#include "rclcpp/rclcpp.hpp"

// Include standard String message type
#include "std_msgs/msg/string.hpp"

// Include chrono for timers
#include <chrono>

// Allows writing 1s instead of std::chrono::seconds(1)
using namespace std::chrono_literals;


// Create a class that represents our Node
class HelloPublisher : public rclcpp::Node
{
public:

    // Constructor → runs when node starts
    HelloPublisher()
        : Node("hello_publisher_cpp")   // Node name
    {
        // Create a publisher

        // Template <message_type>
        publisher_ =
            this->create_publisher<std_msgs::msg::String>(
                "hello_topic_cpp",   // Topic name
                10                   // Queue size
            );

        // Create timer → calls function every 1 second
        timer_ =
            this->create_wall_timer(
                1s,   // Time period
                std::bind(
                    &HelloPublisher::publish_message,
                    this
                )
            );
    }

private:

    // Function that runs every timer tick
    void publish_message()
    {
        // Create message object
        auto msg = std_msgs::msg::String();

        // Add text to message
        msg.data =
            "Hello Madhu — ROS2 Jazzy C++ is running 🚀";

        // Publish message to topic
        publisher_->publish(msg);

        // Print log in terminal
        RCLCPP_INFO(
            this->get_logger(),
            "Publishing: %s",
            msg.data.c_str()
        );
    }

    // Publisher variable
    rclcpp::Publisher<
        std_msgs::msg::String
    >::SharedPtr publisher_;

    // Timer variable
    rclcpp::TimerBase::SharedPtr timer_;
};


// ================= MAIN FUNCTION =================
int main(int argc, char * argv[])
{
    // Initialize ROS2 communication
    rclcpp::init(argc, argv);

    // Create node object
    auto node =
        std::make_shared<HelloPublisher>();

    // Keep node alive (spinning)
    rclcpp::spin(node);

    // Shutdown ROS2
    rclcpp::shutdown();

    return 0;
}
