"""Campaign entities, terrain constants, and shared score invariants."""
from dataclasses import dataclass

TERRAINS = ("plain", "forest", "hill", "fort")
TERRAIN_BONUS = {"plain": 0, "forest": 40, "hill": 90, "fort": 160}
MAX_TERRITORIES = 96
MAX_HISTORY = 64
MAX_TROOPS = 9999
MAX_SUPPLY = 9999
MAX_INTEL = 999


class Status:
    ROUTED = "routed"
    STRAINED = "strained"
    READY = "ready"


@dataclass
class Territory:
    """A mutable theater territory with integer-only power accounting."""
    tid: str
    faction: str
    terrain: str
    troops: int
    supply: int
    intel: int = 0


def clone_territory(item):
    """Copy a territory so journal snapshots never alias live state."""
    return Territory(item.tid, item.faction, item.terrain, item.troops, item.supply, item.intel)


def score_of(item):
    """Compute the deterministic domination score."""
    return item.troops * 5 + item.supply * 3 + item.intel * 2 + TERRAIN_BONUS[item.terrain]


def status_of(item):
    """Classify a territory using ordered guard clauses."""
    if item.troops == 0:
        return Status.ROUTED
    if item.supply < 200:
        return Status.STRAINED
    return Status.READY
