from dataclasses import dataclass
import re

import serial


@dataclass(frozen=True)
class Packet:
    kind: str
    timestamp_us: int  # Zumo micros(), wraps modulo 2**32
    values: tuple[int, ...]


# IMU: ax ay az gx gy gz. ENC: cumulative left/right ticks.
# PRX: left, front-left, front-right, right.
FORMATS = {"IMU": (6, -32768, 32767),
           "ENC": (2, -(2**31), 2**31 - 1),
           "PRX": (4, 0, 255)}


def parse_packet(line: bytes) -> Packet:
    kind, *fields = line.decode("ascii").split(",")
    if kind not in FORMATS:
        raise ValueError("Unknown packet type")
    count, low, high = FORMATS[kind]
    if len(fields) != count + 1 or any(
            not re.fullmatch(r"-?[0-9]{1,10}", field) for field in fields):
        raise ValueError("Invalid fields")
    stamp, *values = map(int, fields)
    if not 0 <= stamp < 2**32 or any(not low <= n <= high for n in values):
        raise ValueError("Value out of range")
    return Packet(kind, stamp, tuple(values))


class ZumoSerial:
    """Reusable transport. Call poll() frequently from a loop or ROS timer."""
    def __init__(self, port="/dev/ttyACM0"):
        self.usb = serial.Serial(port, 115200, timeout=0, write_timeout=0.05,
                                 exclusive=True)
        self.line = bytearray()
        self.discard = False
        self.rejected = 0

    def poll(self):
        """Keep partial lines for the next call. Limit work per iteration."""
        packets = []
        for byte in self.usb.read(1024):
            if byte == 10:  # LF ends a packet. Arduino println sends CR LF.
                if not self.discard and self.line:
                    try:
                        packets.append(parse_packet(bytes(self.line).removesuffix(b"\r")))
                    except ValueError:
                        self.rejected += 1
                self.line.clear()
                self.discard = False
            elif not self.discard:
                if len(self.line) >= 96:
                    self.rejected += 1
                    self.discard = True
                else:
                    self.line.append(byte)
        return packets

    def send_motor_command(self, left: int, right: int):
        if any(type(v) is not int or abs(v) > 400 for v in (left, right)):
            raise ValueError("Motor power must be an integer from -400 through 400")
        data = f"CMD,{left},{right}\n".encode("ascii")
        if self.usb.write(data) != len(data):
            raise serial.SerialTimeoutException("Incomplete motor command")

    def close(self):
        self.usb.close()
