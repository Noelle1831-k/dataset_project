"""Racing entities, invariants and the deterministic race model."""

from dataclasses import dataclass
from lexer import Fault, token_in, int_in

SPEED_MIN, SPEED_MAX = 100, 400
ACCEL_MIN, ACCEL_MAX = 10, 100
GRIP_MIN, GRIP_MAX = 10, 100
DAMAGE_LIMIT = 100

MODE_RULES = {
    "push": (11800, 0, 16),
    "steady": (10000, 120, 6),
    "eco": (8800, 350, 0),
}


@dataclass
class Car:
    """A registered racing machine with immutable identity and mutable setup."""

    car_id: str
    speed: int
    accel: int
    grip: int
    damage: int = 0
    races: int = 0
    dnf: int = 0
    points: int = 0
    best: int = 0
    tune: int = 0

    def retired(self):
        return self.damage >= DAMAGE_LIMIT

    def snapshot_copy(self):
        return Car(self.car_id, self.speed, self.accel, self.grip, self.damage,
                   self.races, self.dnf, self.points, self.best, self.tune)


@dataclass
class RaceResult:
    """One completed race entry, retained for history and filtering."""

    car_id: str
    track: str
    mode: str
    points: int
    ticks: int
    damage: int
    status: str


def build_car(args):
    """Build and validate a car from REGISTER key=value arguments."""
    car_id = token_in(args["car"], 1, 15)
    speed = int_in(args["speed"], SPEED_MIN, SPEED_MAX)
    accel = int_in(args["accel"], ACCEL_MIN, ACCEL_MAX)
    grip = int_in(args["grip"], GRIP_MIN, GRIP_MAX)
    return Car(car_id, speed, accel, grip)


def track_signature(track):
    """Stable non-negative checksum shared by every language port."""
    sig = 7
    for ch in track:
        sig = (sig * 31 + ord(ch)) % 1000003
    return sig


def build_result(car, track, mode):
    """Simulate one race without mutating the input car."""
    if car.retired():
        raise Fault("RETIRED")
    if mode not in MODE_RULES:
        raise Fault("ARG")
    track = token_in(track, 2, 12)
    score_bp, tick_penalty, base_damage = MODE_RULES[mode]
    sig = track_signature(track)
    track_bp = 9000 + (sig % 21) * 100
    raw = car.speed * 2 + car.accel * 3 + car.grip * 4
    points = ((raw * score_bp) // 10000 * track_bp) // 10000
    ticks = (2400 + (400 - car.speed) * 2 + (100 - car.accel) * 4
             + (100 - car.grip) * 3 + (sig % 97) * 3 + tick_penalty)
    added = base_damage + sig % 17 - car.grip // 20
    added = max(0, added)
    new_damage = min(DAMAGE_LIMIT, car.damage + added)
    status = "DNF" if new_damage >= DAMAGE_LIMIT else "FINISH"
    if status == "DNF":
        points = 0
    return RaceResult(car.car_id, track, mode, points, ticks, added, status), new_damage


def apply_result(car, result, new_damage):
    """Fold a completed race into a car's aggregate counters."""
    car.races += 1
    car.damage = new_damage
    if result.status == "DNF":
        car.dnf += 1
    car.points += result.points
    if result.points > car.best:
        car.best = result.points
