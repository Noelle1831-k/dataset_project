"""Racer entities, fixed profiles, and domain invariants."""

from dataclasses import dataclass

TRACKS = ("city", "desert", "alpine")
VEHICLES = ("bolt", "comet", "titan")
STATUSES = ("active", "finished")
VEHICLE_PACE = {"bolt": 25, "comet": 23, "titan": 21}
TRACK_MOD = {"city": 4, "desert": 0, "alpine": -3}
MAX_PROGRESS = 10000


@dataclass
class Racer:
    """One competitor with deterministic race progress."""

    racer_id: str
    track: str
    vehicle: str
    skill: int
    fuel: int
    boost: int
    progress: int = 0
    status: str = "active"
    elapsed: int = 0
    finish_tick: int = 0


def build_racer(racer_id, track, vehicle, skill=50, fuel=100, boost=0):
    """Construct a validated racer at the starting line."""
    racer = Racer(racer_id, track, vehicle, skill, fuel, boost)
    if not invariant(racer):
        raise ValueError("invalid racer invariant")
    return racer


def clone_racer(racer):
    """Return an independent copy suitable for a journal snapshot."""
    return Racer(
        racer.racer_id,
        racer.track,
        racer.vehicle,
        racer.skill,
        racer.fuel,
        racer.boost,
        racer.progress,
        racer.status,
        racer.elapsed,
        racer.finish_tick,
    )


def invariant(racer):
    """Check all bounded scalar fields and enum-like fields."""
    return (
        racer.track in TRACKS
        and racer.vehicle in VEHICLES
        and racer.status in STATUSES
        and 0 <= racer.skill <= 100
        and 0 <= racer.fuel <= 1000
        and 0 <= racer.boost <= 20
        and 0 <= racer.progress <= MAX_PROGRESS
    )


def is_active(racer):
    """Tell whether the racer can still receive simulation ticks."""
    return racer.status == "active"


def tick_power(racer):
    """Return this racer's integer movement for one simulated tick."""
    pace = VEHICLE_PACE[racer.vehicle] + TRACK_MOD[racer.track]
    pace += racer.skill // 10
    if racer.fuel >= 5:
        racer.fuel -= 5
    else:
        racer.fuel = 0
        pace = pace // 2
        if pace < 1:
            pace = 1
    if racer.boost > 0 and racer.fuel >= 10:
        pace += 15
        racer.fuel -= 10
        racer.boost -= 1
    return pace


def advance_one(racer, tick):
    """Apply one tick to an active racer, finishing at the cap."""
    if not is_active(racer):
        return
    racer.elapsed += 1
    racer.progress = min(MAX_PROGRESS, racer.progress + tick_power(racer))
    if racer.progress >= MAX_PROGRESS:
        racer.progress = MAX_PROGRESS
        racer.status = "finished"
        racer.finish_tick = tick


def racer_line(racer):
    """Render the compact canonical racer token sequence."""
    return (
        f"id={racer.racer_id} progress={racer.progress} status={racer.status} "
        f"track={racer.track} vehicle={racer.vehicle}"
    )
