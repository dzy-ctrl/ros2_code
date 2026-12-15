
#include "rclcpp/rclcpp.hpp"
#include "turtlesim_msgs/msg/pose.hpp"
#include "geometry_msgs/msg/twist.hpp"

#include <cmath>
#include <memory>

class TurtleFollower : public rclcpp::Node
{
public:
    TurtleFollower() : Node("turtle_follower")
    {
        // 订阅第一只乌龟的位置
        turtle1_sub_ = this->create_subscription<turtlesim_msgs::msg::Pose>(
            "/turtle1/pose", 10,
            std::bind(&TurtleFollower::turtle1_callback, this, std::placeholders::_1));

        // 订阅第二只乌龟的位置
        turtle2_sub_ = this->create_subscription<turtlesim_msgs::msg::Pose>(
            "/turtle2/pose", 10,
            std::bind(&TurtleFollower::turtle2_callback, this, std::placeholders::_1));

        // 创建速度发布者，控制第二只乌龟
        turtle2_pub_ = this->create_publisher<geometry_msgs::msg::Twist>(
            "/turtle2/cmd_vel", 10);

        // 每隔 50 毫秒计算一次跟随速度
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(50),
            std::bind(&TurtleFollower::control_callback, this));

        RCLCPP_INFO(this->get_logger(), "Turtle follower started!");
    }

private:
    turtlesim_msgs::msg::Pose turtle1_pose_;
    turtlesim_msgs::msg::Pose turtle2_pose_;

    bool turtle1_received_ = false;
    bool turtle2_received_ = false;

    rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr turtle1_sub_;
    rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr turtle2_sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr turtle2_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    // 接收第一只乌龟的位置
    void turtle1_callback(const turtlesim_msgs::msg::Pose::SharedPtr msg)
    {
        turtle1_pose_ = *msg;
        turtle1_received_ = true;
    }

    // 接收第二只乌龟的位置
    void turtle2_callback(const turtlesim_msgs::msg::Pose::SharedPtr msg)
    {
        turtle2_pose_ = *msg;
        turtle2_received_ = true;
    }

    // 计算并发布跟随速度
    void control_callback()
    {
        if (!turtle1_received_ || !turtle2_received_)
        {
            return;
        }

        double dx = turtle1_pose_.x - turtle2_pose_.x;
        double dy = turtle1_pose_.y - turtle2_pose_.y;

        double distance = std::hypot(dx, dy);

        double target_angle = std::atan2(dy, dx);
        double angle_error = target_angle - turtle2_pose_.theta;

        // 将角度误差限制在 [-pi, pi]
        while (angle_error > M_PI)
            angle_error -= 2.0 * M_PI;

        while (angle_error < -M_PI)
            angle_error += 2.0 * M_PI;

        geometry_msgs::msg::Twist cmd;

        // 距离较近时停止前进，避免撞上第一只乌龟
        if (distance > 0.5)
        {
            cmd.linear.x = 1.5 * (distance - 0.5);
        }
        else
        {
            cmd.linear.x = 0.0;
        }

        cmd.angular.z = 4.0 * angle_error;

        turtle2_pub_->publish(cmd);
    }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<TurtleFollower>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
