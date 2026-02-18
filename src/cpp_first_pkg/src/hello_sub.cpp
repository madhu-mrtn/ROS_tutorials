// ROS2 C++ Hello World subscriber node

// ros2 core library
#include "rclcpp/rclcpp.hpp"
//string message type
#include "std_msgs/msg/string.hpp"

using std::placeholders::_1;

class HelloSubscriber : public rclcpp::Node
{
public:
    
    HelloSubscriber()
    : Node("hello_subscriber_cpp")
    {
        subscription_ = 
           this->create_subscription<std_msgs::msg::String>(
                "hello_topic_cpp",
                10,
                std::bind(
                    &HelloSubscriber::topic_callback,
                    this,
                    _1
                )
           );
    }


private:
    void topic_callback(
        const std_msgs::msg::String::SharedPtr msg
    )
    {
        RCLCPP_INFO(
            this->get_logger(),
            "I Heard: %s",
            msg->data.c_str()
        );
    }

    rclcpp::Subscription<
        std_msgs::msg::String
    >::SharedPtr subscription_;

};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = 
        std::make_shared<HelloSubscriber>();
    
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}