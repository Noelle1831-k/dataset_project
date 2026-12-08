"""Racing domain constants, entities and pure invariant helpers."""
from dataclasses import dataclass, field

MODES = ("PACE", "ATTACK", "CONSERVE")
MODE_MULT = {"PACE": 100, "ATTACK": 112, "CONSERVE": 86}
MODE_COST = {"PACE": 6, "ATTACK": 9, "CONSERVE": 3}
ACTIVE = "ACTIVE"
FINISHED = "FINISHED"
MAX_CARS = 128


@dataclass
class RaceConfig:
    """Immutable track configuration established by INIT."""
    track: int = 1200
    laps: int = 3
    surface: int = 80

    def total_distance(self):
        """Return the race distance as an exact integer."""
        return self.track * self.laps


@dataclass
class Car:
    """A racer and every value that participates in rollback snapshots."""
    cid: str
    team: str
    speed: int
    grip: int
    boost: int
    mode: str = "PACE"
    aggression: int = 0
    dist: int = 0
    lap: int = 0
    energy: int = 100
    score: int = 0
    status: str = ACTIVE
    finish_pos: int = 0

    def power_rating(self):
        """Combine speed, grip and boost into one non-negative rating."""
        return self.speed + (self.grip * 2) // 5 + self.boost // 5


@dataclass
class RaceState:
    """Complete registry, clock and finish ledger for one race timeline."""
    config: RaceConfig = field(default_factory=RaceConfig)
    cars: list = field(default_factory=list)
    tick: int = 0
    finish_order: list = field(default_factory=list)


def make_car(cid, team, speed, grip, boost, mode, aggression):
    """Build a validated car with deterministic opening telemetry."""
    if mode not in MODES:
        return None
    if not (1 <= speed <= 100 and 1 <= grip <= 100 and 1 <= boost <= 100):
        return None
    if not 0 <= aggression <= 100:
        return None
    return Car(cid, team, speed, grip, boost, mode, aggression)


def mode_multiplier(mode):
    """Return the integer percentage multiplier for a drive mode."""
    return MODE_MULT.get(mode, 100)


def mode_energy_cost(mode):
    """Return deterministic energy burn for one tick of a drive mode."""
    return MODE_COST.get(mode, 6)


def tick_delta(car, config, tick):
    """Compute exact tick distance before stall and obstacle adjustments."""
    base = car.power_rating()
    surface_mod = 100 + config.surface // 4
    aggression_mod = 100 + car.aggression // 20
    delta = base * surface_mod * aggression_mod * mode_multiplier(car.mode)
    return delta // 1000000


def obstacle_loss(car):
    """Obstacle damage scales inversely with the car's grip rating."""
    return 8 + (100 - car.grip) // 10


def finish_bonus(position):
    """Placement points awarded in descending order, never negative."""
    return max(0, 400 - (position - 1) * 60)
