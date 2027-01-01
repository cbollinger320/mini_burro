"""Publish fake encoder samples only on an isolated ROS domain."""
import os
import time

import rclpy
from mini_burro_msgs.msg import EncoderTicks
from nav_msgs.msg import Odometry


def main():
    if os.getenv('ROS_DOMAIN_ID') != '87' or os.getenv('ROS_LOCALHOST_ONLY') != '1':
        raise SystemExit('Use the isolated test shell from integration/README.md')
    rclpy.init()
    node = rclpy.create_node('test_wheel_ekf')
    pub = node.create_publisher(EncoderTicks, '/zumo/encoder_ticks', 10)
    outputs = []
    node.create_subscription(Odometry, '/odometry/filtered', outputs.append, 10)
    try:
        deadline = time.monotonic() + 10
        while not pub.get_subscription_count() and time.monotonic() < deadline:
            rclpy.spin_once(node, timeout_sec=0.05)
        if not pub.get_subscription_count():
            raise SystemExit('No encoder subscriber. Check the isolated launch.')
        for i in range(150):
            ticks = 20 * i
            msg = EncoderTicks(left=ticks, right=ticks, zumo_us=i * 20000)
            msg.header.stamp = node.get_clock().now().to_msg()
            msg.header.frame_id = 'base_link'
            pub.publish(msg)
            rclpy.spin_once(node, timeout_sec=0)
            time.sleep(0.02)
        if not outputs:
            raise SystemExit('No filtered odometry')
        last = outputs[-1]
        v = last.twist.twist
        if not (last.header.frame_id == 'odom' and last.child_frame_id == 'base_link'
                and last.pose.pose.position.x > 0 and 0.11 < v.linear.x < 0.16
                and abs(v.angular.z) < 0.005):
            raise SystemExit(f'Unexpected filtered state: {last}')
        print(f'PASS: {len(outputs)} estimates, {v.linear.x:.4f} m/s, {v.angular.z:.4f} rad/s')
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
