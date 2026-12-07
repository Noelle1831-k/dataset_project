"""Colony entities, planet constants, and pure domain calculations."""
from dataclasses import dataclass, field

PLANETS = {
    "luna": {"bonus": 5, "mineral": 2},
    "mars": {"bonus": 10, "mineral": 3},
    "europa": {"bonus": 15, "mineral": 4},
}
STRUCTURES = {
    "habitat": {"credits": 50, "minerals": 10},
    "farm": {"credits": 40, "minerals": 10},
    "extractor": {"credits": 60, "minerals": 15},
    "lab": {"credits": 70, "minerals": 20},
    "solar": {"credits": 30, "minerals": 5},
}
MAX_LEVEL = 5
BASE_CAPACITY = 80


@dataclass
class Colony:
    ident: str
    planet: str
    tick: int = 0
    pop: int = 20
    credits: int = 220
    minerals: int = 120
    food: int = 60
    oxygen: int = 40
    research: int = 0
    structures: list = field(default_factory=list)


def create_colony(ident, planet):
    """Build a fresh colony using the canonical starting inventory."""
    return Colony(ident=ident, planet=planet)


def clone_colony(colony):
    """Deep-copy the mutable colony state for a journal snapshot."""
    return Colony(
        ident=colony.ident,
        planet=colony.planet,
        tick=colony.tick,
        pop=colony.pop,
        credits=colony.credits,
        minerals=colony.minerals,
        food=colony.food,
        oxygen=colony.oxygen,
        research=colony.research,
        structures=[{"type": entry["type"], "level": entry["level"]} for entry in colony.structures],
    )


def structure_level(colony, kind):
    """Return the installed level for a structure type, or zero."""
    for entry in colony.structures:
        if entry["type"] == kind:
            return entry["level"]
    return 0


def colony_capacity(colony):
    """Capacity contributed by the base dome and habitat levels."""
    return BASE_CAPACITY + structure_level(colony, "habitat") * 50


def colony_score(colony):
    """Deterministic integer colony score."""
    levels = sum(entry["level"] for entry in colony.structures)
    return (
        colony.pop * 5
        + colony.credits // 10
        + colony.minerals // 4
        + colony.food // 5
        + colony.oxygen // 5
        + colony.research * 3
        + levels * 20
        + PLANETS[colony.planet]["bonus"]
    )


def invariants_hold(colony):
    """Check the non-negative inventory and bounded structure invariants."""
    if min(colony.pop, colony.credits, colony.minerals, colony.food, colony.oxygen, colony.research) < 0:
        return False
    return all(0 < entry["level"] <= MAX_LEVEL for entry in colony.structures)
