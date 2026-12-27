import math
import unittest
from pathlib import Path

import yaml

from mini_burro_processing.encoder_processor import EncoderProcessor
from mini_burro_processing.imu_processor import ImuProcessor
from mini_burro_processing.proximity_processor import ProximityProcessor


class Processors(unittest.TestCase):
    def setUp(self):
        self.enc = EncoderProcessor(track_separation_m=0.085, max_track_speed_mps=1.0)

    def test_forward_and_duplicate(self):
        enc = self.enc
        self.assertIsNone(enc.process(900, 900, 0))
        self.assertIsNone(enc.process(950, 950, 0))
        result = enc.process(1000, 1000, 20000)
        self.assertAlmostEqual(result.x, 100 * enc.meters_per_tick)
        self.assertAlmostEqual(result.linear_velocity, result.x / 0.02)

    def test_gap_preserves_pose(self):
        enc = self.enc
        enc.process(0, 0, 0)
        prior = enc.process(50, 50, 20000)
        self.assertIsNone(enc.process(900, 900, 520000))
        after = enc.process(900, 900, 540000)
        self.assertEqual(after.x, prior.x)
        self.assertEqual(after.linear_velocity, 0.0)

    def test_wrap(self):
        self.enc.process(2**31 - 1, 0, 2**32 - 10000)
        result = self.enc.process(-2**31, 1, 10000)
        self.assertAlmostEqual(result.x, self.enc.meters_per_tick)
        self.assertEqual(result.theta, 0.0)

    def test_imu_units_and_bias(self):
        imu = ImuProcessor(0.061, 8.75, [10, 0, 0], [0, 0, 500])
        result = imu.process(10, 0, 16393, 0, 0, -500)
        self.assertEqual(result.acceleration[0], 0.0)
        self.assertAlmostEqual(result.acceleration[2], 9.80665, places=3)
        self.assertAlmostEqual(result.angular_velocity[2], math.radians(-8.75))

    def test_configuration(self):
        path = Path(__file__).resolve().parents[1] / 'config/sensors.yaml'
        p = yaml.safe_load(path.read_text())['sensor_node']['ros__parameters']
        self.assertEqual(len(p['pose_variances']), 6)
        with self.assertRaises(ValueError):
            ImuProcessor(-1, 8.75, [0]*3, [0]*3)
        with self.assertRaises(ValueError):
            ProximityProcessor(0)

    def test_channels_and_limits(self):
        prox = ProximityProcessor(6)
        result = prox.process(0, 3, 6, 1)
        self.assertEqual((result.left, result.front_left, result.front_right, result.right),
                         (0.0, 0.5, 1.0, 1/6))
        self.assertIsNone(prox.process(0, 7, 0, 0))
