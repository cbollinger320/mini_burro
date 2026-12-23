import os
import pty
import select
import unittest
from mini_burro_bridge.zumo_serial import ZumoSerial
from mini_burro_bridge.control import Control, STOP


class TestBridge(unittest.TestCase):
    def test_command_timeout(self):
        c = Control(100)
        self.assertFalse(c.request(100, 100, 0))
        c.encoder_time = 0
        self.assertTrue(c.request(100, -100, 0))
        self.assertEqual(c.tick(0), (100, -100))
        self.assertIsNone(c.tick(.02))
        self.assertEqual(c.tick(.051), (100, -100))
        c.encoder_time = .14
        self.assertEqual(c.tick(.151), STOP)
        self.assertIsNone(c.tick(.20))

    def test_encoder_timeout(self):
        c = Control(100)
        c.encoder_time = 0
        c.request(75, 75, .1)
        self.assertEqual(c.tick(.1), (75, 75))
        self.assertEqual(c.tick(.151), STOP)
        c.encoder_time = .16
        self.assertIsNone(c.tick(.17))

    def test_invalid_and_stop(self):
        c = Control(100)
        c.encoder_time = 0
        for power in (101, -101, 0):
            c.request(75, 75, 0)
            self.assertEqual(c.tick(.01), (75, 75))
            c.request(power, power, .012)
            self.assertEqual(c.tick(.014), STOP)
            c = Control(100)
            c.encoder_time = 0

    def test_usb(self):
        master, slave = pty.openpty()
        self.addCleanup(os.close, master)
        self.addCleanup(os.close, slave)
        link = ZumoSerial(os.ttyname(slave))
        self.addCleanup(link.close)
        os.write(master, b'IMU,612300008,-11,-49,')
        self.assertFalse(link.poll())
        os.write(master, b'17586,121,-134,554\r\nENC,612304248,204,143\n'
                         b'PRX,612204996,4,0,0,4\nBAD\n' + b'x'*120 +
                         b'\nENC,4294967295,-1,2\nENC,1,0,0\n')
        self.assertTrue(select.select([slave], [], [], 1)[0])
        packets = link.poll()
        self.assertEqual([p.kind for p in packets], ['IMU','ENC','PRX','ENC','ENC'])
        self.assertEqual(packets[0].values, (-11,-49,17586,121,-134,554))
        self.assertEqual(packets[1].values, (204,143))
        self.assertEqual(link.rejected, 2)
        link.send_motor_command(-75,75)
        self.assertEqual(os.read(master, 128), b'CMD,-75,75\n')
