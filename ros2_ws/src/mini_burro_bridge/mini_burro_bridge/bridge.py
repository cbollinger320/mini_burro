"""One owner of the USB port. Use a single-threaded ROS executor."""
import time
import rclpy
from rclpy.node import Node
from rclpy.clock import Clock, ClockType
from rclpy.executors import ExternalShutdownException
from mini_burro_msgs.msg import ImuCounts, EncoderTicks, Proximity, MotorPower
from .zumo_serial import ZumoSerial
from .control import Control, STOP

# CSV payload order follows the Arduino send functions.
ROUTES = {
    'IMU': (ImuCounts, 'zumo/imu_counts', 'imu_link', 'ax ay az gx gy gz'.split()),
    'ENC': (EncoderTicks, 'zumo/encoder_ticks', 'base_link', ['left', 'right']),
    'PRX': (Proximity, 'zumo/proximity', 'base_link',
            ['left', 'front_left', 'front_right', 'right']),
}


class Bridge(Node):
    def __init__(self):
        super().__init__('zumo_bridge')
        port = self.declare_parameter('port', '/dev/ttyACM0').value
        self.drive = self.declare_parameter('enable_motors', False).value
        limit = self.declare_parameter('power_limit', 100).value
        if not 1 <= limit <= 400:
            raise ValueError('power_limit must be between 1 and 400')
        left_trim = self.declare_parameter('left_motor_trim', 1.0).value
        right_trim = self.declare_parameter('right_motor_trim', 0.97345).value
        self.control = Control(limit, left_motor_trim=left_trim, right_motor_trim=right_trim)
        self.outputs = {k: self.create_publisher(cls, topic, 10)
                        for k, (cls, topic, _, _) in ROUTES.items()}
        if self.drive:
            self.create_subscription(MotorPower, 'zumo/motor_power', self.command, 1)
        self.rejected = 0
        self.last_warning = float('-inf')
        # Keep polling and watchdog running even if ROS simulation time pauses.
        self.steady = Clock(clock_type=ClockType.STEADY_TIME)
        self.create_timer(0.005, self.update, clock=self.steady)
        self.link = ZumoSerial(port)
        try:
            if self.drive:
                self.link.send_motor_command(*STOP)
            self.get_logger().info(
                f'{port} | motors enabled: {self.drive} | limit: {limit} '
                f'| trim L/R: {left_trim}/{right_trim}')
        except Exception:
            self.link.close()
            raise

    def command(self, msg):
        now = time.monotonic()
        if not self.control.request(msg.left, msg.right, now):
            self.warn('Motor request rejected: stale encoders or power above limit')

    def warn(self, text):
        now = time.monotonic()
        if now - self.last_warning >= 1:
            self.last_warning = now
            self.get_logger().warning(text)

    def update(self):
        # Cancel any expired request before accepting a fresh batch of telemetry.
        if self.drive:
            power = self.control.tick(time.monotonic())
            if power is not None:
                self.link.send_motor_command(*power)
        for packet in self.link.poll():
            if packet.kind == 'ENC':
                self.control.encoder_time = time.monotonic()
            cls, _, frame, fields = ROUTES[packet.kind]
            msg = cls()
            msg.header.stamp = self.get_clock().now().to_msg()
            msg.header.frame_id = frame
            msg.zumo_us = packet.timestamp_us
            for field, value in zip(fields, packet.values, strict=True):
                setattr(msg, field, value)
            self.outputs[packet.kind].publish(msg)
        if self.link.rejected != self.rejected:
            self.rejected = self.link.rejected
            self.warn(f'Rejected serial lines: {self.rejected}')

    def close(self):
        try:
            if self.drive:
                self.link.send_motor_command(*STOP)
        finally:
            self.link.close()


def main(args=None):
    rclpy.init(args=args)
    node = None
    try:
        node = Bridge()
        rclpy.spin(node)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass
    finally:
        try:
            if node is not None:
                node.close()
        finally:
            if node is not None:
                node.destroy_node()
            if rclpy.ok():
                rclpy.shutdown()
