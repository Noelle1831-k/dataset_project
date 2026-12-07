"""Kingdom entities, constants and pure domain helpers."""
from dataclasses import dataclass

MAX_RESOURCE = 2000000
MAX_POP = 1000000
MAX_NAME = 20
MAX_ID = 16
BUILD_TYPES = ("farm", "barracks", "market", "wall")
STANCES = ("neutral", "ally", "war")
BUILD_COST = {
    "farm": (50, 20),
    "barracks": (70, 30),
    "market": (60, 10),
    "wall": (90, 40),
}


@dataclass
class Kingdom:
    """Mutable kingdom record with integer economy fields."""

    kid: str
    name: str
    gold: int
    food: int
    troops: int
    pop: int
    stability: int = 50
    farm: int = 0
    barracks: int = 0
    market: int = 0
    wall: int = 0


def clamp(value, low, high):
    """Clamp an integer to an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def power_of(k):
    """Deterministic military-economic power score."""
    return (k.troops * 3 + k.gold // 10 + k.food // 20 + k.pop // 5
            + k.stability // 2 + k.wall * 5)


def build_kingdom(kid, name, gold, food, troops, pop):
    """Construct a validated-at-boundary kingdom entity."""
    return Kingdom(kid, name, clamp(gold, 0, MAX_RESOURCE),
                   clamp(food, 0, MAX_RESOURCE), clamp(troops, 0, MAX_RESOURCE),
                   clamp(pop, 1, MAX_POP))
