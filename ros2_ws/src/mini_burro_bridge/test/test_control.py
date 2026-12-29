import os
import pty
import select
import unittest
from mini_burro_bridge.zumo_serial import ZumoSerial
from mini_burro_bridge.control import Control, STOP

class TestControl(unittest.TestCase):
    def test_tick_sending_stop_command(self):
        control = Control(100)
        now = 10
        control.encoder_time = 0
        control.active = True
        test = control.tick(now)
        self.assertTrue(control.target == STOP)
        self.assertTrue(control.active == False)
        self.assertTrue(test == STOP)
    
    def test_tick_sending_target_command(self):
        control = Control(100)
        now = 0.10
        control.encoder_time = 0
        control.command_time = 0.05
        control.target = (50, 50)
        control.next_send = 0.01
        test = control.tick(now)
        self.assertTrue(control.active == True)
        self.assertTrue(control.next_send == now + 0.05)
        self.assertTrue(test == (50, 50))

    def test_request_invalid_command(self):
        control = Control(100)
        now = 0.10
        control.encoder_time = 0.01
        test = control.request(150, 150, now)
        self.assertTrue(control.target == STOP)
        self.assertTrue(test == False)

    def test_request_valid_command(self):
        control = Control(100)
        now = 0.10
        control.encoder_time = 0.01
        test = control.request(50, 50, now)
        self.assertTrue(control.target == (50, 50))
        self.assertTrue(test == True)

    def test_trim_once_per_request(self):
        for left, right in [(100, 100), (-100, -100), (-100, 100), (100, -100)]:
            with self.subTest(left=left, right=right):
                c = Control(100, right_motor_trim=0.97345)
                c.encoder_time = 0
                expected = (left, 97 if right > 0 else -97)
                self.assertTrue(c.request(left, right, 0))
                self.assertEqual(c.tick(0), expected)
                self.assertEqual(c.tick(.051), expected)
                self.assertTrue(c.request(left, right, .06))
                self.assertEqual(c.tick(.102), expected)
                self.assertTrue(c.request(0, 0, .11))
                self.assertEqual(c.tick(.11), STOP)
                self.assertIsNone(c.tick(.12))

    def test_validate_before_trim(self):
        c = Control(100, left_motor_trim=0.9, right_motor_trim=0.97345)
        c.encoder_time = 0
        self.assertTrue(c.request(100, 100, 0))
        self.assertEqual(c.tick(0), (90, 97))
        self.assertFalse(c.request(100, 101, .01))
        self.assertEqual(c.tick(.01), STOP)
        self.assertFalse(c.request(100, 100, .15))
        self.assertEqual(c.target, STOP)

    def test_trim_bounds(self):
        for value in (0, -1, 1.01, float('nan'), float('inf')):
            with self.assertRaises(ValueError):
                Control(100, left_motor_trim=value)
            with self.assertRaises(ValueError):
                Control(100, right_motor_trim=value)
