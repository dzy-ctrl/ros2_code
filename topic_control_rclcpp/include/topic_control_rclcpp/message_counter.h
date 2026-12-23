#ifndef TOPIC_CONTROL_RCLCPP_MESSAGE_COUNTER_H_
#define TOPIC_CONTROL_RCLCPP_MESSAGE_COUNTER_H_

#include <cstdint>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "std_msgs/msg/string.hpp"
#include "topic_control_interfaces/action/count_messages.hpp"

class MessageCounter : public rclcpp::Node {
 public:
  using CountMessages = topic_control_interfaces::action::CountMessages;
  using GoalHandle = rclcpp_action::ServerGoalHandle<CountMessages>;

  explicit MessageCounter(std::string name);

 private:
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber_;
  rclcpp_action::Server<CountMessages>::SharedPtr action_server_;
  rclcpp::TimerBase::SharedPtr cancel_timer_;
  std::shared_ptr<GoalHandle> goal_handle_;

  std::uint32_t total_received_ = 0;
  std::uint32_t goal_received_ = 0;
  std::uint32_t target_count_ = 0;

  bool goal_active_ = false;
  bool cancel_requested_ = false;

  void message_callback(const std_msgs::msg::String::SharedPtr msg);

  rclcpp_action::GoalResponse handle_goal(const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const CountMessages::Goal> goal);

  rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<GoalHandle> goal_handle);

  void handle_accepted(const std::shared_ptr<GoalHandle> goal_handle);

  void check_cancel();

  void reset_goal();
};

#endif
