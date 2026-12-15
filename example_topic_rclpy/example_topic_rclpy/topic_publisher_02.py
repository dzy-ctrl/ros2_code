import rclpy
from rclpy.node import Node 
from std_msgs.msg import String

class TopicPublisher02(Node):
    def __init__(self, name):
        super().__init__(name)
        self.get_logger().info("%s has been started.\n" % name)
        self.command_publisher_ = self.create_publisher(String, "control_command", 10)
        self.timer = self.create_timer(1, self.timer_callback)
    
    def timer_callback(self):
        msg = String()
        msg.data = "backup"
        self.command_publisher_.publish(msg)
        self.get_logger().info(f"Published command: {msg.data}")


def main(args=None):
    rclpy.init(args=args)
    node = TopicPublisher02("topic_publisher_02")
    rclpy.spin(node)
    rclpy.shutdown()