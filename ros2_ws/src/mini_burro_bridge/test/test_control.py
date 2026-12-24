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
        self.assertTrue(control.active == False)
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



