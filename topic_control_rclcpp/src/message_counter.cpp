#include "topic_control_rclcpp/message_counter.h"

#include <chrono>
#include <functional>

MessageCounter::MessageCounter(std::string name) : Node(name) {
  RCLCPP_INFO(this->get_logger(), "节点已启动：%s", name.c_str());

  subscriber_ = this->create_subscription<std_msgs::msg::String>("/yyds", 10, std::bind(&MessageCounter::message_callback, this, std::placeholders::_1));

  action_server_ = rclcpp_action::create_server<CountMessages>(
      this, "/count_messages",
      std::bind(&MessageCounter::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&MessageCounter::handle_cancel, this, std::placeholders::_1),
      std::bind(&MessageCounter::handle_accepted, this, std::placeholders::_1));

  cancel_timer_ = this->create_wall_timer(std::chrono::milliseconds(100), std::bind(&MessageCounter::check_cancel, this));
}

void MessageCounter::message_callback(const std_msgs::msg::String::SharedPtr msg) {
  total_received_++;

  RCLCPP_INFO(this->get_logger(), "收到消息：%s，累计接收：%u", msg->data.c_str(), total_received_);

  if (!goal_active_ || !goal_handle_ || cancel_requested_) {
    return;
  }

  goal_received_++;

  auto feedback = std::make_shared<CountMessages::Feedback>();
  feedback->received_count = goal_received_;
  feedback->target_count = target_count_;

  goal_handle_->publish_feedback(feedback);

  RCLCPP_INFO(this->get_logger(), "当前收到 %u / %u 条", goal_received_, target_count_);

  if (goal_received_ >= target_count_) {
    auto result = std::make_shared<CountMessages::Result>();
    result->final_count = goal_received_;
    result->success = true;

    goal_handle_->succeed(result);

    RCLCPP_INFO(this->get_logger(), "计数任务完成");

    reset_goal();
  }
}

rclcpp_action::GoalResponse MessageCounter::handle_goal(const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const CountMessages::Goal> goal) {
  if (goal->target_count == 0 || goal_active_) {
    RCLCPP_WARN(this->get_logger(), "Goal 被拒绝");
    return rclcpp_action::GoalResponse::REJECT;
  }

  goal_active_ = true;
  cancel_requested_ = false;
  goal_received_ = 0;
  target_count_ = goal->target_count;

  RCLCPP_INFO(this->get_logger(), "收到新的 Goal，目标数量：%u", target_count_);

  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse MessageCounter::handle_cancel(const std::shared_ptr<GoalHandle> goal_handle) {
  cancel_requested_ = true;

  RCLCPP_INFO(this->get_logger(), "收到取消请求");

  return rclcpp_action::CancelResponse::ACCEPT;
}

void MessageCounter::handle_accepted(const std::shared_ptr<GoalHandle> goal_handle) {
  goal_handle_ = goal_handle;
}

void MessageCounter::check_cancel() {
  if (!goal_active_ || !goal_handle_ || !cancel_requested_) {
    return;
  }

  auto result = std::make_shared<CountMessages::Result>();
  result->final_count = goal_received_;
  result->success = false;

  goal_handle_->canceled(result);

  RCLCPP_INFO(this->get_logger(), "任务已取消，当前收到 %u 条消息", goal_received_);

  reset_goal();
}

void MessageCounter::reset_goal() {
  goal_handle_.reset();
  goal_active_ = false;
  cancel_requested_ = false;
  goal_received_ = 0;
  target_count_ = 0;
}

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);

  auto node = std::make_shared<MessageCounter>("message_counter");

  rclcpp::spin(node);

  rclcpp::shutdown();

  return 0;
}