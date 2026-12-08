"""Drift driver entities, car tracks and the canonical integer score formula."""

from dataclasses import dataclass

MIN_ATTR = 0
MAX_ATTR = 100
TRACK_MULT = {"COAST": 100, "HARBOR": 110, "CANYON": 125, "NIGHT": 90}


@dataclass
class Driver:
    """A mutable drift competitor with cumulative run statistics."""

    ident: str
    car: str
    grip: int
    power: int
    style: int
    runs: int = 0
    total: int = 0
    best: int = 0


def normalize_car(value):
    """Canonicalize a non-empty car code to uppercase."""
    if value is None or not 1 <= len(value) <= 12:
        return None
    if not all(ch.isalnum() or ch == "_" for ch in value):
        return None
    return value.upper()


def normalize_track(value):
    """Return a supported track code, or None for an unknown track."""
    if value is None:
        return None
    track = value.upper()
    return track if track in TRACK_MULT else None


def build_driver(ident, car, grip, power, style):
    """Construct a fresh driver while preserving the caller's validated values."""
    return Driver(ident.lower(), car, grip, power, style, 0, 0, 0)


def score_run(driver, track, entry, angle, combo, clean):
    """Compute an exact non-negative score for one judged drift run."""
    pressure = driver.grip + driver.power
    raw = (entry * angle * (100 + pressure)) // 1000
    multiplier = TRACK_MULT[track]
    technique = combo * (10 + driver.style)
    control = entry if clean == 1 else 0
    return (raw * multiplier) // 100 + technique + control


def apply_run(driver, points):
    """Mutate cumulative counters after a run and return the driver."""
    driver.runs += 1
    driver.total += points
    if points > driver.best:
        driver.best = points
    return driver
