"""Racing entities, constants, and deterministic physics rules."""
from dataclasses import dataclass, replace

FINISH_LINE = 12000
START_ENERGY = 1000
LOW_ENERGY = 250

STATUS_READY = "READY"
STATUS_ACTIVE = "ACTIVE"
STATUS_LOW = "LOW"
STATUS_FINISHED = "FINISHED"

CRAFT_PROFILE = {
    "VECTOR": (20, 25),
    "PHOTON": (35, 10),
    "NEBULA": (25, 20),
}
STATUSES = (STATUS_READY, STATUS_ACTIVE, STATUS_LOW, STATUS_FINISHED)


@dataclass
class Racer:
    """A registered anti-gravity craft and its accumulated race state."""
    racer_id: str
    craft: str
    accel: int
    handling: int
    distance: int = 0
    energy: int = START_ENERGY
    status: str = STATUS_READY
    runs: int = 0
    best_gain: int = 0


def build_racer(racer_id, craft, accel, handling):
    """Build a fresh racer after all command validation has succeeded."""
    return Racer(racer_id, craft, accel, handling)


def copy_racer(racer):
    """Return a value copy safe for journal snapshots."""
    return replace(racer)


def capacity(racer):
    """Return the craft's integer speed capacity for one throttle unit."""
    accel_bonus, handling_bonus = CRAFT_PROFILE[racer.craft]
    return racer.accel * 25 + accel_bonus + racer.handling * 10 + handling_bonus


def segment_gain(racer, throttle, steer):
    """Compute an integer distance gain with a positive steering floor."""
    raw = capacity(racer) * throttle - abs(steer) * 12 * throttle
    return max(25, raw)


def energy_cost(racer, throttle, steer):
    """Compute integer energy cost; handling offsets steering and throttle."""
    raw = throttle * 30 + abs(steer) * 10 - racer.handling * 2
    return max(5, raw)


def status_for(distance, energy):
    """Derive the only valid post-run status from distance and energy."""
    if distance >= FINISH_LINE:
        return STATUS_FINISHED
    if energy <= LOW_ENERGY:
        return STATUS_LOW
    return STATUS_ACTIVE
