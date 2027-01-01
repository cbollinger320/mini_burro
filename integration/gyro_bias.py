"""Run on the stationary Pi with the serial bridge publishing raw counts."""
from math import radians
from pathlib import Path
from statistics import mean, variance
import time
import yaml


def estimate(rows, mdps=8.75):
    axes = list(zip(*rows))
    if len(rows) < 500 or len(axes) != 3:
        raise ValueError('Need 500 three-axis samples')
    # Gross motion check only. Constant rotation looks like bias.
    if any(max(a) - min(a) > 500 for a in axes):
        raise ValueError('Large gyro variation. Leave the robot stationary and retry.')
    scale = radians(mdps / 1000)
    return {'sensor_node': {'ros__parameters': {
        'gyro_mdps_per_count': float(mdps),
        'gyro_bias_counts': [float(mean(a)) for a in axes],
        # Conservative starting floor of 1 deg/s standard deviation.
        'gyro_variances': [max(variance(a)*scale**2, radians(1)**2) for a in axes]}}}


def main():
    import rclpy
    from mini_burro_msgs.msg import ImuCounts

    rclpy.init()
    node = rclpy.create_node('mini_burro_gyro_calibration')
    rows = []
    node.create_subscription(ImuCounts, '/zumo/imu_counts',
                             lambda m: rows.append((m.gx, m.gy, m.gz)), 10)
    try:
        deadline = time.monotonic() + 30
        while len(rows) < 500 and time.monotonic() < deadline:
            rclpy.spin_once(node, timeout_sec=0.2)
        result = estimate(rows)
        path = Path.home() / '.ros' / 'mini_burro_gyro.yaml'
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(yaml.safe_dump(result))
        print(path, result)
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
