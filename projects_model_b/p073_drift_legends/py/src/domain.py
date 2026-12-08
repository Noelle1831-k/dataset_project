"""Drift domain constants, entity construction and score invariants."""

CAR_BONUS = {"ae86": 8, "s15": 6, "rx7": 10}
CAR_NAMES = tuple(CAR_BONUS)


class Run:
    """A registered driver's immutable scoring inputs and derived result."""

    __slots__ = ("driver", "car", "speed", "angle", "combo", "score", "grade")

    def __init__(self, driver, car, speed, angle, combo):
        self.driver = driver
        self.car = car
        self.speed = speed
        self.angle = angle
        self.combo = combo
        self.score = compute_score(car, speed, angle, combo)
        self.grade = classify(self.score, combo)

    def as_dict(self):
        """Return a snapshot-safe plain mapping."""
        return {
            "driver": self.driver,
            "car": self.car,
            "speed": self.speed,
            "angle": self.angle,
            "combo": self.combo,
            "score": self.score,
            "grade": self.grade,
        }

    @classmethod
    def from_dict(cls, data):
        """Rebuild a run from a journal snapshot without rescoring."""
        item = cls.__new__(cls)
        for name in cls.__slots__:
            setattr(item, name, data[name])
        return item


def compute_score(car, speed, angle, combo):
    """Integer-only score formula shared by every language port."""
    return speed * angle * combo + CAR_BONUS[car] * 10 + combo * 25


def classify(score, combo):
    """Apply ordered grade thresholds."""
    if combo >= 5 and score >= 15000:
        return "LEGEND"
    if score >= 8000:
        return "PRO"
    return "ROOKIE"


def build_run(driver, car, speed, angle, combo):
    """Build a validated domain entity, or None for an invalid car."""
    if car not in CAR_BONUS:
        return None
    return Run(driver, car, speed, angle, combo)
