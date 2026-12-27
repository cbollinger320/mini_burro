"""Scale native IMU axes without estimating orientation or removing gravity."""
from dataclasses import dataclass
from math import isfinite, radians

Vector = tuple[float, float, float]


@dataclass(frozen=True)
class ImuResult:
    acceleration: Vector  # m/s^2
    angular_velocity: Vector  # rad/s


class ImuProcessor:
    def __init__(self, accel_mg_per_count, gyro_mdps_per_count,
                 accel_bias_counts, gyro_bias_counts):
        for scale in (accel_mg_per_count, gyro_mdps_per_count):
            if not isfinite(scale) or scale <= 0:
                raise ValueError('IMU sensitivities must be finite and positive')
        for bias in (accel_bias_counts, gyro_bias_counts):
            if len(bias) != 3 or not all(map(isfinite, bias)):
                raise ValueError('Expected three finite bias values per sensor')
        self.accel_scale = accel_mg_per_count * 9.80665 / 1000
        self.gyro_scale = radians(gyro_mdps_per_count / 1000)
        self.accel_bias = tuple(accel_bias_counts)
        self.gyro_bias = tuple(gyro_bias_counts)

    def process(self, ax, ay, az, gx, gy, gz):
        acceleration = tuple((raw - bias) * self.accel_scale
                             for raw, bias in zip((ax, ay, az), self.accel_bias))
        angular_velocity = tuple((raw - bias) * self.gyro_scale
                                 for raw, bias in zip((gx, gy, gz), self.gyro_bias))
        return ImuResult(acceleration, angular_velocity)
