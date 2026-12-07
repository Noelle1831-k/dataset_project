"""Board entities, constants and invariant-preserving value helpers."""

from dataclasses import dataclass

TEAMS = ("RED", "BLUE")
STATUS_OK = 0
STATUS_BAD_ARG = 1
STATUS_NOT_FOUND = 2
STATUS_EMPTY = 3


@dataclass
class World:
    """Mutable world header shared by the registry and operation engine."""
    rows: int = 5
    cols: int = 5
    budget: int = 100
    limit: int = 10
    goal_r: int = 0
    goal_c: int = 0
    energy: int = 100
    tick: int = 0
    claimed_by: str = ""
    claimed_team: str = ""
    ready: bool = False


@dataclass
class Unit:
    """One player-controlled board unit."""
    uid: str
    team: str
    r: int
    c: int
    power: int
    cost: int
    moves: int = 0
    claimed: int = 0


def in_bounds(world, r, c):
    """Return True when coordinates lie on the configured board."""
    return 0 <= r < world.rows and 0 <= c < world.cols


def unit_score(unit, world):
    """Compute an exact non-negative integer tactical score."""
    distance = abs(unit.r - world.goal_r) + abs(unit.c - world.goal_c)
    raw = unit.power * 100 + (1000 if unit.claimed else 0) - distance * 5
    return raw if raw > 0 else 0


def valid_unit_fields(team, r, c, power, cost):
    """Check coordinate-independent and range invariants for a new unit."""
    if team not in TEAMS:
        return STATUS_BAD_ARG
    if power < 0 or power > 10000 or cost < 0 or cost > 1000:
        return STATUS_BAD_ARG
    if r < 0 or c < 0:
        return STATUS_BAD_ARG
    return STATUS_OK
