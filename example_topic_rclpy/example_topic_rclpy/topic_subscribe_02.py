import rclpy
from rclpy.node import Node 
from std_msgs.msg import String

class TopicSubscribe02(Node):
    def __init__(self, name):
        super().__init__(name)
        self.get_logger().info("%s has been started.\n" % name)
        self.command_subscribe_ = self.create_subscription(String, "control_command", self.command_callback, 10)

    def command_callback(self, msg):
        speed = 0.0
        if msg.data == "backup":
            speed = -0.2
        self.get_logger().info(f"Receive command: [{msg.data}], speed = {speed}")

def main(args=None):
    rclpy.init(args=args)
    node = TopicSubscribe02("topic_subscribe_02")
    rclpy.spin(node)
    rclpy.shutdown()