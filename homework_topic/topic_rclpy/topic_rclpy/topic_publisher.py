import rclpy
from rclpy.node import Node 
from std_msgs.msg import String 

class TopicPublisher(Node):
    def __init__(self, name):
        super().__init__(name)
        self.get_logger().info("Node [%s] has been started.\n" % name)

        self.command_publisher_ = self.create_publisher(String, "yyds", 10)

        self.timer_ = self.create_timer(1, self.timer_callback)

    def timer_callback(self):
        message = String()
        message.data = "helloworld"
        self.command_publisher_.publish(message)
        self.get_logger().info(f"Published command [{message.data}]")

def main(args=None):
    rclpy.init(args=args)
    node = TopicPublisher("topic_publisher")
    rclpy.spin(node)
    rclpy.shutdown()