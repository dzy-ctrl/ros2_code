#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class Topicsubscribe: public rclcpp::Node
{
public:
    Topicsubscribe(std::string name): Node(name)
    {
        RCLCPP_INFO(this->get_logger(), "Node [%s] has been started.\n", name.c_str());

        command_subscribe_ = this->create_subscription<std_msgs::msg::String>("yyds", 10, std::bind(&Topicsubscribe::command_callback, this, std::placeholders::_1));
    }
private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr command_subscribe_;

    int num = 0;

    void command_callback(const std_msgs::msg::String msg)
    {
        if(msg.data == "helloworld")
        {
            num++;
            RCLCPP_INFO(this->get_logger(), "%s %d", msg.data.c_str(), num);
        }
    }
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Topicsubscribe>("topic_subscribe");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}