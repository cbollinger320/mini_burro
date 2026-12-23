"""Terminal publisher for short bench-test pulses. No serial access."""
import os
import select
import sys
import termios
import tty
import rclpy
from rclpy.node import Node
from mini_burro_msgs.msg import MotorPower


def main(args=None):
    if not sys.stdin.isatty():
        raise SystemExit('Run in an interactive terminal')
    rclpy.init(args=args)
    node = Node('zumo_keyboard')
    pub = node.create_publisher(MotorPower, 'zumo/motor_power', 1)
    p = node.declare_parameter('power', 100).value
    if not 1 <= p <= 150:
        raise SystemExit('Use power between 1 and 150')
    keys = {b'w': (p, p), b's': (-p, -p), b'a': (-p, p), b'd': (p, -p)}
    fd = sys.stdin.fileno()
    saved = termios.tcgetattr(fd)
    print('Tap WASD to move. Space stops. Q quits. Terminal key repeat renews motion.')
    try:
        tty.setcbreak(fd)
        while rclpy.ok():
            rclpy.spin_once(node, timeout_sec=0.0)
            if select.select([fd], [], [], 0.02)[0]:
                key = os.read(fd, 128).lower()
                if not key or b'q' in key:
                    break
                left, right = keys.get(key, (0, 0))
                pub.publish(MotorPower(left=left, right=right))
    except KeyboardInterrupt:
        pass
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, saved)
        if rclpy.ok():
            pub.publish(MotorPower(left=0, right=0))
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
