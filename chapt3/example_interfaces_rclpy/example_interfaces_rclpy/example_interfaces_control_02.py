import rclpy
from rclpy.node import Node
from example_ros2_interfaces.srv import MoveRobot 
from example_ros2_interfaces.msg import RobotStatus  

class ExampleInterfacesControl02(Node):
    def __init__(self, name):
        super().__init__(name)
        self.get_logger().info("Node [%s] has been started.\n" % name)
        self.client_ = self.create_client(MoveRobot, "move_robot")
        self.robot_status_subscribe_ = self.create_subscription(RobotStatus, "robot_status", self.robot_status_callback, 10)

    def robot_status_callback(self, msg):
        self.get_logger().info(f"Received status: {msg.status}, current pose: {msg.pose}")

    def move_result_callback(self, result_future):
        response = result_future.result()
        self.get_logger().info(f"Received response current pose: {response.pose}")

    def move_robot(self, distance):
        while rclpy.ok() and self.client_.wait_for_service() == False:
            self.get_logger().info("Waiting for server...")
        request = MoveRobot.Request()
        request.distance = distance 
        self.get_logger().info(f"Send Request: Let robot move {distance}")
        self.client_.call_async(request).add_done_callback(self.move_result_callback)

def main(args=None):
    rclpy.init(args=args)
    node = ExampleInterfacesControl02("example_interfaces_control_02")
    node.move_robot(5.0)
    rclpy.spin(node)
    rclpy.shutdown()