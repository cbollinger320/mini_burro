"""ROS adapter. Each incoming sensor sample triggers only its own callback."""
from math import cos, isfinite, sin
from pathlib import Path

import rclpy
import yaml
from ament_index_python.packages import get_package_share_directory
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from nav_msgs.msg import Odometry
from sensor_msgs.msg import Imu
from mini_burro_msgs.msg import EncoderTicks, ImuCounts, Proximity, ProximityStrength

from .encoder_processor import EncoderProcessor
from .imu_processor import ImuProcessor
from .proximity_processor import ProximityProcessor


def diagonal(values, size):
    if len(values) != size or any(not isfinite(v) or v < 0 for v in values):
        raise ValueError(f'Expected {size} finite, nonnegative variances')
    matrix = [0.0] * (size * size)
    for i, value in enumerate(values):
        matrix[i * size + i] = float(value)
    return matrix


class SensorNode(Node):
    def __init__(self):
        super().__init__('sensor_node')
        share = Path(get_package_share_directory('mini_burro_processing'))
        with (share / 'config/sensors.yaml').open() as stream:
            defaults = yaml.safe_load(stream)['sensor_node']['ros__parameters']
        # Declare once so ROS parameter files and command-line overrides work.
        p = {k: self.declare_parameter(k, v).value for k, v in defaults.items()}
        self.encoder_processor = EncoderProcessor(
            track_separation_m=p['track_separation_m'],
            effective_diameter_m=p['effective_diameter_m'],
            max_track_speed_mps=p['max_track_speed_mps'],
            gear_ratio=p['gear_ratio'], motor_cpr=p['motor_cpr'],
            max_gap_us=p['max_gap_us'])
        self.imu_processor = ImuProcessor(
            p['accel_mg_per_count'], p['gyro_mdps_per_count'],
            p['accel_bias_counts'], p['gyro_bias_counts'])
        self.proximity_processor = ProximityProcessor(p['brightness_levels'])
        self.pose_cov = diagonal(p['pose_variances'], 6)
        self.twist_cov = diagonal(p['twist_variances'], 6)
        self.accel_cov = diagonal(p['accel_variances'], 3)
        self.gyro_cov = diagonal(p['gyro_variances'], 3)

        self.odom_publisher = self.create_publisher(Odometry, 'wheel/odom', 10)
        self.imu_publisher = self.create_publisher(Imu, 'imu/data_raw', 10)
        self.proximity_publisher = self.create_publisher(
            ProximityStrength, 'proximity/strength', 10)

        self.create_subscription(EncoderTicks, 'zumo/encoder_ticks', self.encoder_callback, 10)
        self.create_subscription(ImuCounts, 'zumo/imu_counts', self.imu_callback, 10)
        self.create_subscription(Proximity, 'zumo/proximity', self.proximity_callback, 10)
        self.get_logger().info('Sensor node ready. Verify scale, bias and variance settings before fusion.')

    def encoder_callback(self, msg):
        result = self.encoder_processor.process(msg.left, msg.right, msg.zumo_us)
        if result is None:
            return
        self.odom_publisher.publish(self.build_odometry_message(result, msg.header.stamp))

    def build_odometry_message(self, result, stamp):
        odom = Odometry()
        odom.header.stamp = stamp
        odom.header.frame_id = 'odom'
        odom.child_frame_id = 'base_link'
        pose = odom.pose.pose
        pose.position.x = result.x
        pose.position.y = result.y
        pose.orientation.z = sin(result.theta / 2)
        pose.orientation.w = cos(result.theta / 2)
        odom.pose.covariance = self.pose_cov
        odom.twist.twist.linear.x = result.linear_velocity
        odom.twist.twist.angular.z = result.angular_velocity
        odom.twist.covariance = self.twist_cov
        return odom

    def imu_callback(self, msg):
        result = self.imu_processor.process(msg.ax, msg.ay, msg.az, msg.gx, msg.gy, msg.gz)
        self.imu_publisher.publish(self.build_imu_message(result, msg.header))

    def build_imu_message(self, result, header):
        imu = Imu()
        imu.header = header
        imu.orientation_covariance[0] = -1.0  # No orientation estimate.
        a = imu.linear_acceleration
        a.x, a.y, a.z = result.acceleration
        g = imu.angular_velocity
        g.x, g.y, g.z = result.angular_velocity
        imu.linear_acceleration_covariance = self.accel_cov
        imu.angular_velocity_covariance = self.gyro_cov
        return imu

    def proximity_callback(self, msg):
        result = self.proximity_processor.process(
            msg.left, msg.front_left, msg.front_right, msg.right)
        if result is None:
            self.get_logger().warning('Proximity count outside configured range',
                                      throttle_duration_sec=5.0)
            return
        self.proximity_publisher.publish(self.build_proximity_message(result, msg))

    def build_proximity_message(self, result, source):
        out = ProximityStrength()
        out.header = source.header
        out.zumo_us = source.zumo_us
        out.left = result.left
        out.front_left = result.front_left
        out.front_right = result.front_right
        out.right = result.right
        return out


def main(args=None):
    rclpy.init(args=args)
    node = None
    try:
        node = SensorNode()
        rclpy.spin(node)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass
    finally:
        if node is not None:
            node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
