from pathlib import Path
import unittest
import yaml

from camera_settings import convert
from gyro_bias import estimate


class Settings(unittest.TestCase):
    def setUp(self):
        self.camera = {
            'image_width': 640, 'image_height': 480, 'distortion_model': 'plumb_bob',
            'camera_matrix': {'data': [501, 0, 320, 0, 502, 240, 0, 0, 1]},
            'distortion_coefficients': {'data': [-0.1, 0.02, 0.003, -0.004, 0.001]}}

    def test_opencv(self):
        import cv2
        text = convert(self.camera, 15)
        cfg = cv2.FileStorage(text, cv2.FILE_STORAGE_READ | cv2.FILE_STORAGE_MEMORY)
        self.assertEqual(cfg.getNode('File.version').string(), '1.0')
        self.assertTrue(cfg.getNode('Camera.fps').isInt())
        self.assertTrue(cfg.getNode('Camera1.fx').isReal())
        self.assertEqual(cfg.getNode('Camera1.fy').real(), 502)
        self.assertAlmostEqual(cfg.getNode('Camera1.p2').real(), -0.004)
        self.assertAlmostEqual(cfg.getNode('Camera1.k3').real(), 0.001)
        cfg.release()

    def test_reject_uncalibrated(self):
        self.camera['camera_matrix']['data'][0] = 0
        with self.assertRaises(ValueError):
            convert(self.camera, 15)

    def test_reject_fisheye(self):
        self.camera['distortion_model'] = 'equidistant'
        with self.assertRaises(ValueError):
            convert(self.camera, 15)

    def test_gyro(self):
        settings = estimate([(1, -3, 599), (1, -3, 601)] * 250)
        params = settings['sensor_node']['ros__parameters']
        self.assertEqual(params['gyro_bias_counts'], [1., -3., 600.])
        self.assertGreater(min(params['gyro_variances']), 0.)

    def test_bad_gyro(self):
        for sample in ([], [(0, 0, 0)]*499 + [(0, 0, 1000)]):
            with self.assertRaises(ValueError):
                estimate(sample)

    def test_masks(self):
        config = yaml.safe_load(Path(__file__).with_name('ekf.yaml').read_text())
        self.assertNotIn('imu0', config['common'])
        for key, sensor, indices in [('common', 'odom0', [6, 11]), ('gyro', 'imu0', [11])]:
            mask = config[key][sensor + '_config']
            self.assertEqual(len(mask), 15)
            self.assertEqual([i for i, v in enumerate(mask) if v], indices)
