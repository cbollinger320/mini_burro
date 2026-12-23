"""After building and sourcing, run in an isolated ROS domain with no hardware."""
import os
import pty
import select
import time
import unittest

try:
    import rclpy
except ImportError:
    rclpy = None


@unittest.skipIf(rclpy is None, 'Requires ROS 2')
class TestRos(unittest.TestCase):
    def test_virtual_zumo(self):
        from mini_burro_bridge.bridge import Bridge, ROUTES, MotorPower
        from rclpy.executors import SingleThreadedExecutor
        master, slave = pty.openpty()
        self.addCleanup(os.close, master)
        self.addCleanup(os.close, slave)
        rclpy.init(args=['--ros-args', '-r', '__ns:=/mini_burro_test',
                          '-p', 'port:=' + os.ttyname(slave), '-p', 'enable_motors:=true'])
        self.addCleanup(rclpy.shutdown)
        node = Bridge()
        self.addCleanup(node.destroy_node)
        self.addCleanup(node.close)
        probe = rclpy.create_node('probe')
        self.addCleanup(probe.destroy_node)
        executor = SingleThreadedExecutor()
        self.addCleanup(executor.shutdown)
        executor.add_node(probe)
        executor.add_node(node)
        received = {}
        for kind, (cls, topic, _, _) in ROUTES.items():
            probe.create_subscription(cls, topic,
                lambda msg, k=kind: received.update({k: msg}), 10)
        pub = probe.create_publisher(MotorPower, 'zumo/motor_power', 1)
        wire = b''
        start = time.monotonic()
        sent = False
        while time.monotonic() - start < 8:
            os.write(master, b'ENC,612304248,204,143\nIMU,612300008,-11,-49,17586,121,-134,554\nPRX,612204996,4,0,0,4\n')
            if not sent and len(received) == 3 and pub.get_subscription_count():
                pub.publish(MotorPower(left=75, right=-75))
                sent = True
            end = time.monotonic() + .02
            while time.monotonic() < end:
                executor.spin_once(timeout_sec=.005)
            if select.select([master], [], [], 0)[0]:
                wire += os.read(master, 4096)
            if b'CMD,75,-75\n' in wire and wire.endswith(b'CMD,0,0\n'):
                break
        self.assertEqual(received['ENC'].left, 204)
        self.assertEqual(received['IMU'].gz, 554)
        self.assertEqual(received['PRX'].right, 4)
        self.assertIn(b'CMD,75,-75\n', wire)
        self.assertTrue(wire.endswith(b'CMD,0,0\n'))
