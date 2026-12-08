"""Racing domain entities, constants, and exact integer scoring rules."""

from dataclasses import dataclass

CAR_MODELS = ("APEX", "VORTEX", "NOVA", "PHANTOM")
ROOKIE = "ROOKIE"
PRO = "PRO"
ACE = "ACE"
STATUS_ORDER = (ROOKIE, PRO, ACE)


def normalise_id(value: str):
    """Return a canonical uppercase identifier, or None when malformed."""
    if not 1 <= len(value) <= 24:
        return None
    text = value.upper()
    if not all(("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_" for ch in text):
        return None
    return text


def normalise_car(value: str):
    """Normalise and validate a supercar model token."""
    text = value.upper()
    return text if text in CAR_MODELS else None


def score_for(speed: int, grip: int, boost: int, laps: int) -> int:
    """Exact non-negative race points; no floating-point rounding."""
    return ((speed * 5 + grip * 3 + boost * 2) * laps) // 10


def lap_for(speed: int, grip: int, boost: int) -> int:
    """Exact integer lap time; caller guarantees a positive denominator."""
    return 100000 // (speed + grip + boost)


def status_for(points: int) -> str:
    """Promote racers at the fixed integer point thresholds."""
    if points >= 1000:
        return ACE
    if points >= 400:
        return PRO
    return ROOKIE


@dataclass
class Racer:
    """Mutable garage member with result aggregates."""

    ident: str
    car: str
    speed: int
    grip: int
    runs: int = 0
    points: int = 0
    best: int = 0

    def status(self) -> str:
        return status_for(self.points)

    def apply_run(self, laps: int, boost: int) -> dict:
        """Apply one deterministic race and return its result fields."""
        score = score_for(self.speed, self.grip, boost, laps)
        lap = lap_for(self.speed, self.grip, boost)
        self.runs += 1
        self.points += score
        if self.best == 0 or lap < self.best:
            self.best = lap
        return {
            "id": self.ident,
            "score": score,
            "lap": lap,
            "points": self.points,
            "status": self.status(),
        }

    def snapshot(self) -> dict:
        return {
            "id": self.ident,
            "car": self.car,
            "speed": self.speed,
            "grip": self.grip,
            "runs": self.runs,
            "points": self.points,
            "best": self.best,
        }

    @classmethod
    def restore(cls, state: dict):
        """Rebuild a racer from a journal snapshot."""
        return cls(
            state["id"],
            state["car"],
            state["speed"],
            state["grip"],
            state["runs"],
            state["points"],
            state["best"],
        )


def make_racer(ident: str, car: str, speed: int, grip: int) -> Racer:
    """Construct a validated, unraced garage entry."""
    return Racer(ident, car, speed, grip)
