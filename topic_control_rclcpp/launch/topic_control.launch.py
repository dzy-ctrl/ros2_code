from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    publisher_node = Node(package='topic_control_py', executable='frequency_publisher', name='frequency_publisher', output='screen')

    counter_node = Node(package='topic_control_rclcpp', executable='message_counter', name='message_counter', output='screen')

    return LaunchDescription([publisher_node, counter_node])