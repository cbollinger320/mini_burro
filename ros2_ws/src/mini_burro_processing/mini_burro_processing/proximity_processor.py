"""The two front readings share a receiver and use different emitters."""
from dataclasses import dataclass


@dataclass(frozen=True)
class ProximityResult:
    left: float
    front_left: float
    front_right: float
    right: float


class ProximityProcessor:
    def __init__(self, brightness_levels):
        if type(brightness_levels) is not int or not 1 <= brightness_levels <= 255:
            raise ValueError('brightness_levels must be an integer in [1, 255]')
        self.levels = brightness_levels

    def process(self, left, front_left, front_right, right):
        counts = (left, front_left, front_right, right)
        if any(not 0 <= value <= self.levels for value in counts):
            return None
        return ProximityResult(*(value / self.levels for value in counts))
