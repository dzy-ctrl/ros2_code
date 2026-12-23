import math
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from topic_control_interfaces.srv import SetFrequency


class FrequencyPublisher(Node):
    def __init__(self, name):
        super().__init__(name)

        self.publisher = self.create_publisher(String, '/yyds', 10)

        self.timer = self.create_timer(1.0, self.timer_callback)

        self.service = self.create_service(SetFrequency, '/set_frequency', self.set_frequency_callback)

        self.get_logger().info('发布节点已启动，当前频率为 1 Hz')

    def timer_callback(self):
        msg = String()
        msg.data = 'helloworld'
        self.publisher.publish(msg)
        self.get_logger().info(f'发布消息：{msg.data}')

    def set_frequency_callback(self, request, response):
        frequency = request.frequency

        if not math.isfinite(frequency) or frequency <= 0:
            response.success = False
            response.message = 'Frequency must be greater than 0.'
            return response

        self.destroy_timer(self.timer)
        self.timer = self.create_timer(1.0 / frequency, self.timer_callback)

        response.success = True
        response.message = f'Frequency changed to {frequency} Hz.'

        self.get_logger().info(response.message)

        return response


def main(args=None):
    rclpy.init(args=args)
    node = FrequencyPublisher('frequency_publisher')
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()