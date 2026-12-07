"""Travel entities, mode constants and exact integer estimate rules."""
from dataclasses import dataclass, replace

MODE_NAMES = ("walk", "bike", "car", "bus", "train")
MODE_SPEEDS = {"walk": 5000, "bike": 15000, "car": 30000, "bus": 20000, "train": 60000}
STATUS_NAMES = ("planned", "active", "done")
STATUS_PLANNED = 0
STATUS_ACTIVE = 1
STATUS_DONE = 2
TRAFFIC_MODES = ("car", "bus")


@dataclass(slots=True)
class Trip:
    """A registered journey and its derived integer estimate."""
    tid: str
    mode: str
    distance_m: int
    base_min: int
    traffic_bps: int
    wait_min: int
    status: int = STATUS_PLANNED
    actual_min: int = -1
    estimate_min: int = 0


def compute_estimate(mode, distance_m, base_min, traffic_bps, wait_min):
    """Apply ceiling speed and basis-point traffic arithmetic."""
    speed = MODE_SPEEDS[mode]
    travel = (distance_m * 60 + speed - 1) // speed
    factor = traffic_bps if mode in TRAFFIC_MODES else 0
    adjusted = (travel * (10000 + factor) + 9999) // 10000
    return base_min + wait_min + adjusted


def new_trip(tid, mode, distance_m, base_min, traffic_bps, wait_min):
    """Build a planned trip and its derived estimate."""
    estimate = compute_estimate(mode, distance_m, base_min, traffic_bps, wait_min)
    return Trip(tid, mode, distance_m, base_min, traffic_bps, wait_min,
                STATUS_PLANNED, -1, estimate)


def refresh_estimate(trip):
    """Recompute the estimate after a mutable field changes."""
    trip.estimate_min = compute_estimate(
        trip.mode, trip.distance_m, trip.base_min,
        trip.traffic_bps, trip.wait_min
    )
    return trip.estimate_min


def copy_trip(trip):
    """Return an independent journal snapshot of a trip."""
    return replace(trip)


def status_name(status):
    """Map an internal status number to its protocol token."""
    if status == STATUS_ACTIVE:
        return "active"
    if status == STATUS_DONE:
        return "done"
    return "planned"


def is_late(trip):
    """True only when the measured time strictly exceeds the estimate."""
    return trip.status == STATUS_DONE and trip.actual_min > trip.estimate_min


def late_minutes(trip):
    """Non-negative delay magnitude for alert rendering."""
    return trip.actual_min - trip.estimate_min if is_late(trip) else 0
