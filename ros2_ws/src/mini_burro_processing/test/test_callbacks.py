"""Run after building mini_burro_msgs. No serial port or motors required."""
import unittest
from unittest.mock import Mock

import rclpy
from mini_burro_msgs.msg import EncoderTicks, ImuCounts, Proximity
from mini_burro_processing.sensor_node import SensorNode


class Callbacks(unittest.TestCase):
    def setUp(self):
        rclpy.init(args=[])
        self.addCleanup(rclpy.shutdown)
        self.node = SensorNode()
        self.addCleanup(self.node.destroy_node)
        self.node.odom_publisher = Mock()
        self.node.imu_publisher = Mock()
        self.node.proximity_publisher = Mock()

    def test_gap_and_turn(self):
        n = self.node
        publish = n.odom_publisher.publish
        n.encoder_callback(EncoderTicks(zumo_us=1000))
        n.encoder_callback(EncoderTicks(zumo_us=501000))
        publish.assert_not_called()
        msg = EncoderTicks(left=-20, right=20, zumo_us=521000)
        msg.header.stamp.sec = 42
        n.encoder_callback(msg)
        publish.assert_called_once()
        out = publish.call_args.args[0]
        self.assertEqual(out.header.stamp, msg.header.stamp)
        self.assertEqual((out.header.frame_id, out.child_frame_id), ('odom', 'base_link'))
        self.assertGreater(out.pose.pose.orientation.z, 0)
        self.assertGreater(out.twist.twist.angular.z, 0)
        self.assertEqual(out.twist.twist.linear.x, 0)
        self.assertEqual(out.pose.covariance[35], n.pose_cov[35])

    def test_imu_without_encoder(self):
        msg = ImuCounts(az=16393)
        msg.header.frame_id = 'imu_link'
        self.node.imu_callback(msg)
        out = self.node.imu_publisher.publish.call_args.args[0]
        self.assertEqual(out.header, msg.header)
        self.assertEqual(out.orientation_covariance[0], -1.0)
        self.assertAlmostEqual(out.linear_acceleration.z, 9.80665, places=3)

    def test_proximity_without_encoder(self):
        self.node.proximity_callback(Proximity(front_right=3, zumo_us=1234))
        out = self.node.proximity_publisher.publish.call_args.args[0]
        self.assertEqual(out.zumo_us, 1234)
        self.assertEqual(out.front_right, 0.5)
        self.assertEqual(out.front_left, 0.0)
