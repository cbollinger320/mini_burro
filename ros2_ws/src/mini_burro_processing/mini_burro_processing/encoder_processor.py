"""Mini-Burro wheel odometry. Python 3.10+, no ROS dependencies.

Feed process() ordered samples from one Zumo. Call reset_baseline() when a
restart or reconnection is known. Counters alone cannot identify every reset.
Use the ROS message header separately when publishing the returned estimate.
"""
from dataclasses import dataclass
from math import ceil, cos, isfinite, pi, sin
import logging

LOG = logging.getLogger(__name__)


@dataclass(frozen=True)
class EncoderMeasurement:
    left: int
    right: int
    timestamp_us: int


@dataclass(frozen=True)
class OdometryResult:
    x: float                 # meters, odom frame
    y: float                 # meters, odom frame
    theta: float             # accumulated yaw in radians, positive left
    linear_velocity: float   # forward m/s, averaged over the interval
    angular_velocity: float  # yaw rate in rad/s
    timestamp_us: int        # Zumo clock, not ROS time


def signed_delta(current: int, previous: int) -> int:
    """Shortest signed difference assuming wrapping 32-bit counts."""
    return (current - previous + 2**31) % 2**32 - 2**31


class EncoderProcessor:
    def __init__(self, *, track_separation_m: float, max_track_speed_mps: float,
                 effective_diameter_m: float = 0.039, gear_ratio: float = 100.37,
                 motor_cpr: int = 12, max_gap_us: int = 200_000):
        """Use a measured upper speed bound for EACH track, including turns.

        The default effective diameter is a starting estimate. Calibrate both
        diameter and effective track separation on the intended driving surface.
        """
        for name, value in (("track_separation_m", track_separation_m),
                            ("max_track_speed_mps", max_track_speed_mps),
                            ("effective_diameter_m", effective_diameter_m),
                            ("gear_ratio", gear_ratio)):
            if not isfinite(value) or value <= 0:
                raise ValueError(f"{name} must be finite and positive")
        if type(motor_cpr) is not int or motor_cpr <= 0:
            raise ValueError("motor_cpr must be a positive integer")
        if type(max_gap_us) is not int or not 0 < max_gap_us < 2**32:
            raise ValueError("max_gap_us must fit in a positive uint32")
        self.meters_per_tick = pi * effective_diameter_m / (gear_ratio * motor_cpr)
        self.track_separation_m = track_separation_m
        self.max_track_speed_mps = max_track_speed_mps
        self.max_gap_us = max_gap_us
        self.previous_measurement: EncoderMeasurement | None = None
        self.x = self.y = self.theta = 0.0

    def reset_baseline(self) -> None:
        """Keep the accumulated pose and skip the next interval."""
        self.previous_measurement = None

    def process(self, left: int, right: int, timestamp_us: int) -> OdometryResult | None:
        """Return None when no reliable interval can be computed."""
        if any(type(n) is not int or not -(2**31) <= n < 2**31 for n in (left, right)):
            raise ValueError("Counts must be signed 32-bit integers")
        if type(timestamp_us) is not int or not 0 <= timestamp_us < 2**32:
            raise ValueError("Timestamp must be an unsigned 32-bit integer")

        current = EncoderMeasurement(left, right, timestamp_us)
        previous = self.previous_measurement
        if previous is None:
            self.previous_measurement = current
            return None

        elapsed_us = (timestamp_us - previous.timestamp_us) % 2**32
        if elapsed_us == 0:
            return None
        if elapsed_us >= self.max_gap_us:
            LOG.warning("Encoder gap or clock discontinuity (%d us). Resetting baseline.", elapsed_us)
            self.previous_measurement = current
            return None

        dt = elapsed_us / 1_000_000
        dl = signed_delta(left, previous.left)
        dr = signed_delta(right, previous.right)

        # Round up because encoder edges fall between sample instants.
        tick_limit = ceil(self.max_track_speed_mps * dt / self.meters_per_tick)
        if max(abs(dl), abs(dr)) > tick_limit:
            LOG.warning("Rejected tick changes (%d, %d), limit %d", dl, dr, tick_limit)
            return None  # Keep the last good baseline.

        left_m = dl * self.meters_per_tick
        right_m = dr * self.meters_per_tick
        ds = (right_m + left_m) / 2
        dtheta = (right_m - left_m) / self.track_separation_m

        heading_mid = self.theta + dtheta / 2
        self.x += ds * cos(heading_mid)
        self.y += ds * sin(heading_mid)
        self.theta += dtheta
        self.previous_measurement = current
        return OdometryResult(self.x, self.y, self.theta, ds / dt, dtheta / dt, timestamp_us)
