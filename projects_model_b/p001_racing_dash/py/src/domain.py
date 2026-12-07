"""Racing domain entities, constants, and deterministic physics."""

from dataclasses import dataclass, replace

TRACK_LEN = 10000
MAX_CARS = 8
ENERGY_START = 100
ENERGY_LIMIT = 100
STATUS_ACTIVE = "ACTIVE"
STATUS_FINISHED = "FINISHED"
STATUS_RETIRED = "RETIRED"


@dataclass
class RaceState:
    """Mutable race-wide configuration and tick counter."""
    initialized: bool = False
    track: str = "none"
    laps: int = 0
    tick: int = 0
    finish_count: int = 0


@dataclass
class Car:
    """A registered racer with integer-only physical state."""
    car_id: str
    name: str
    power: int
    grip: int
    lane: int = 0
    gridded: bool = False
    dist: int = 0
    energy: int = ENERGY_START
    status: str = STATUS_ACTIVE
    finish_tick: int = -1
    finish_seq: int = -1


def make_car(car_id, name, power, grip):
    """Build a car after the caller has validated all scalar values."""
    return Car(car_id=car_id, name=name, power=power, grip=grip)


def tick_gain(car, tick):
    """Compute one car's integer distance gain for the next tick."""
    traffic = ((tick * 13 + car.lane * 7 + len(car.name) * 3) % 31) * 2
    fatigue = 0 if car.energy >= 40 else (40 - car.energy) * 3
    gain = car.power * 6 + car.grip * 3 + (5 - car.lane) * 10 + 35
    return max(1, gain - traffic - fatigue)


def energy_cost(car):
    """Return the deterministic per-tick energy drain."""
    return 1 + (car.power * 2 + car.grip) // 100


def apply_tick(car, tick, race_laps):
    """Advance one active car and report whether it crossed the finish line."""
    if car.status != STATUS_ACTIVE:
        return False
    car.energy = max(0, car.energy - energy_cost(car))
    car.dist += tick_gain(car, tick)
    finish_line = race_laps * TRACK_LEN
    if car.dist >= finish_line:
        car.dist = finish_line
        car.status = STATUS_FINISHED
        car.finish_tick = tick
        return True
    return False


def attack_limits(car):
    """Return the attack energy price and distance exchange constants."""
    return 15, 250, 150


def attack_ready(attacker, target):
    """Check the non-mutating preconditions for an overtake attempt."""
    if attacker.status != STATUS_ACTIVE or target.status != STATUS_ACTIVE:
        return "BAD_TARGET"
    gap = target.dist - attacker.dist
    if gap <= 0:
        return "BAD_TARGET"
    if gap > 800:
        return "TOO_FAR"
    if attacker.energy < 15:
        return "LOW_ENERGY"
    return None


def car_to_record(car):
    """Convert a car to a plain dictionary for journal snapshots."""
    return dict(car.__dict__)


def car_from_record(record):
    """Rehydrate a car record without sharing mutable state."""
    return Car(**record)


def race_to_record(race):
    """Convert race-wide state to a plain dictionary."""
    return dict(race.__dict__)


def race_from_record(record):
    """Rebuild race-wide state from a journal record."""
    return RaceState(**record)
