#!/usr/bin/env python3
"""Mini-Burro USB interface for Linux. Monitor by default, --drive for keyboard."""
import argparse
from collections import Counter
from dataclasses import dataclass
import os
import re
import select
import sys
import termios
import time
import tty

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


def run(link, drive=False, power=100):
    moves = {b"w": (power, power), b"s": (-power, -power),
             b"a": (-power, power), b"d": (power, -power)}
    latest, counts = {}, Counter()
    start = time.monotonic()
    last_encoder = float("-inf")
    expires = next_send = 0.0
    motion = None
    if drive:
        link.send_motor_command(0, 0)
        print("W/S forward/reverse, A/D pivot, Space stop, Q quit. Tap for 150 ms.",
              flush=True)

    while True:
        packets = link.poll()
        now = time.monotonic()
        for packet in packets:
            latest[packet.kind] = packet
            counts[packet.kind] += 1
            if packet.kind == "ENC":
                last_encoder = now

        if drive:
            fresh = now - last_encoder < 0.15
            if select.select([sys.stdin], [], [], 0)[0]:
                keys = os.read(sys.stdin.fileno(), 128).lower()
                if not keys or b"q" in keys:
                    return
                # Ignore escape sequences and stop on unrecognized input.
                if keys in moves and fresh:
                    motion = moves[keys]
                    expires = now + 0.15
                else:
                    motion = None
                    link.send_motor_command(0, 0)
            if motion and (not fresh or now >= expires):
                link.send_motor_command(0, 0)
                motion = None
            if motion and now >= next_send:
                link.send_motor_command(*motion)
                next_send = now + 0.05

        if now - start >= 1:
            for kind in FORMATS:
                sample = latest.get(kind)
                detail = f"{sample.timestamp_us} us {sample.values}" if sample else "missing"
                print(f"{kind} {counts[kind]/(now-start):5.1f} Hz  {detail}")
            print(f"Rejected since startup: {link.rejected}\n", flush=True)
            start = now
            latest.clear()
            counts.clear()
        time.sleep(0.002)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", default="/dev/ttyACM0")
    parser.add_argument("--drive", action="store_true", help="Enable WASD in a terminal")
    parser.add_argument("--power", type=int, default=100, help="Keyboard power, 1 to 150")
    args = parser.parse_args()
    if not 1 <= args.power <= 150:
        parser.error("Use --power 1 through 150 for bench tests")
    if args.drive and not sys.stdin.isatty():
        parser.error("--drive requires an interactive terminal")
    link = ZumoSerial(args.port)
    saved = None
    try:
        if args.drive:
            saved = termios.tcgetattr(sys.stdin)
            tty.setcbreak(sys.stdin.fileno())
        run(link, args.drive, args.power)
    finally:
        try:
            if args.drive:
                link.send_motor_command(0, 0)
        finally:
            if saved is not None:
                termios.tcsetattr(sys.stdin, termios.TCSADRAIN, saved)
            link.close()


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
    except (serial.SerialException, OSError) as error:
        sys.exit(f"Serial or terminal error: {error}")
