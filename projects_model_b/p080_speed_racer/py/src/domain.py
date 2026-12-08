"""Racing domain constants, racer entity, and invariant-preserving builders."""
from dataclasses import dataclass

VEHICLES = {
    "BOLT": (8, 1, -2),
    "COMET": (2, 6, 1),
    "TITAN": (-2, 1, 9),
}
SETUPS = {
    "BALANCED": (0, 0, 0),
    "SLICK": (4, 2, -2),
    "GRIP": (-2, 0, 6),
}
TRACKS = {
    "STREET": (2, 1, 1, 2400),
    "RING": (1, 1, 2, 3000),
    "ALPINE": (1, 2, 3, 3600),
}
WEATHERS = ("CLEAR", "RAIN", "FOG")
STAT_MIN = 1
STAT_MAX = 100
EFFECTIVE_MAX = 120


@dataclass
class Racer:
    """Mutable competitive record; identity fields never change after creation."""
    racer_id: str
    vehicle: str
    setup: str
    speed: int
    accel: int
    handling: int
    points: int = 0
    races: int = 0
    best_ms: int = 0

    def effective(self):
        """Apply vehicle and setup bonuses with deterministic integer bounds."""
        ds, da, dh = VEHICLES[self.vehicle]
        ts, ta, th = SETUPS[self.setup]
        values = (self.speed + ds + ts, self.accel + da + ta, self.handling + dh + th)
        return tuple(max(0, min(EFFECTIVE_MAX, value)) for value in values)

    def record(self):
        """Serialize to a plain snapshot dictionary for journal frames."""
        return {
            "id": self.racer_id, "vehicle": self.vehicle, "setup": self.setup,
            "speed": self.speed, "accel": self.accel, "handling": self.handling,
            "points": self.points, "races": self.races, "best_ms": self.best_ms,
        }


def build_racer(racer_id, vehicle, speed, accel, handling, setup="BALANCED"):
    """Construct a validated racer or return None when any invariant is broken."""
    if not racer_id or vehicle not in VEHICLES or setup not in SETUPS:
        return None
    stats = (speed, accel, handling)
    if any(not isinstance(v, int) or v < STAT_MIN or v > STAT_MAX for v in stats):
        return None
    return Racer(racer_id, vehicle, setup, speed, accel, handling)


def racer_from_record(record):
    """Rebuild a racer from a trusted journal snapshot."""
    racer = Racer(record["id"], record["vehicle"], record["setup"],
                  record["speed"], record["accel"], record["handling"],
                  record["points"], record["races"], record["best_ms"])
    return racer if racer.effective() is not None else None
