"""Drag-race domain entities, class constants and deterministic physics."""

from dataclasses import dataclass, field

MAX_RACERS = 64
MAX_RUNS = 12
MAX_NITRO = 3
TICK_LIMIT = 200

CLASS_STREET = "STREET"
CLASS_GRIP = "GRIP"
CLASS_TOP_FUEL = "TOP_FUEL"


@dataclass
class Racer:
    """One registered drag car together with its compact run history."""

    ident: str
    accel: int
    top: int
    grip: int
    nitro: int = 0
    runs: list = field(default_factory=list)
    total_runs: int = 0
    best: int = -1
    best_score: int = 0

    def copy(self):
        """Return a detached copy used by journal snapshots."""
        clone = Racer(self.ident, self.accel, self.top, self.grip, self.nitro)
        clone.runs = list(self.runs)
        clone.total_runs = self.total_runs
        clone.best = self.best
        clone.best_score = self.best_score
        return clone


def classify(accel, top, grip):
    """Map a car's tuning profile onto one of three race classes."""
    if accel >= 80 and top >= 300:
        return CLASS_TOP_FUEL
    if grip >= 80:
        return CLASS_GRIP
    return CLASS_STREET


def score_for(track, ticks):
    """Average track units per tick expressed as basis points."""
    if ticks <= 0:
        return 0
    return track * 10000 // ticks


def simulate(racer, track):
    """Run one deterministic pass and return (ticks, distance)."""
    step = racer.accel + racer.grip // 4
    cap = racer.top + 40
    boost = racer.nitro * 30
    speed = 0
    distance = 0
    ticks = 0
    while distance < track and ticks < TICK_LIMIT:
        ticks += 1
        speed = min(cap + boost, speed + step)
        distance += speed
    return ticks, distance


def register_run(racer, track):
    """Append a run to the history, update bests and return its score."""
    ticks, _distance = simulate(racer, track)
    score = score_for(track, ticks)
    racer.runs.append(ticks)
    if len(racer.runs) > MAX_RUNS:
        racer.runs.pop(0)
    racer.total_runs += 1
    if racer.best < 0 or ticks < racer.best:
        racer.best = ticks
        racer.best_score = score
    return ticks, score
