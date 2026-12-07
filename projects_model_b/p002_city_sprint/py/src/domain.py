"""Race entities, stable enums and integer performance rules."""

from dataclasses import dataclass

CARS = ("VIPER", "PHANTOM", "COMET", "TITAN")
STATUSES = ("READY", "RACED", "PENALTY", "BANNED")
WEATHERS = ("DRY", "WET")
CAR_FACTOR = {"VIPER": 0, "PHANTOM": 40, "COMET": -25, "TITAN": 60}
BAN_LIMIT = 100


@dataclass
class Racer:
    """One registered car and its championship counters."""

    racer_id: str
    car: str
    pace: int
    grip: int
    status: str = "READY"
    score: int = 0
    penalty: int = 0
    best_ms: int = -1
    runs: int = 0

    def net(self):
        """Return penalty-adjusted championship points."""
        return self.score - self.penalty

    def valid(self):
        """Check the entity invariants used by every repository write."""
        return (self.car in CARS and self.status in STATUSES
                and 0 <= self.pace <= 100 and 0 <= self.grip <= 100
                and self.score >= 0 and self.penalty >= 0 and self.runs >= 0)


def make_racer(racer_id, car, pace, grip):
    """Build a validated READY racer entity."""
    racer = Racer(racer_id, car, pace, grip)
    if not racer.valid():
        raise ValueError("invalid racer")
    return racer


def lap_millis(racer, traffic, weather):
    """Compute one deterministic lap time from car and street conditions."""
    value = 2000 + traffic * 12 + (100 - racer.pace) * 18
    value += (100 - racer.grip) * 10 + CAR_FACTOR[racer.car]
    if weather == "WET":
        value += 180 + (100 - racer.grip) * 7 + traffic * 3
    return value


def race_time(racer, laps, traffic, weather):
    """Return total sprint milliseconds as a non-negative integer."""
    return lap_millis(racer, traffic, weather) * laps


def award_points(total_ms):
    """Convert a race time into championship points with floor division."""
    return max(0, 1200 - total_ms // 8)
