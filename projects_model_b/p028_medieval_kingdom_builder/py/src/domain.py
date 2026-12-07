"""Domain entities, economic tables and pure invariant helpers."""

from dataclasses import dataclass, field
from typing import Dict, List, Tuple

STRUCTURE_TYPES = ("castle", "farm", "market", "barracks", "wall")
STRUCTURE_INDEX = {name: idx for idx, name in enumerate(STRUCTURE_TYPES)}
COST_GOLD = (200, 50, 120, 100, 0)
COST_WOOD = (50, 40, 60, 30, 30)
COST_STONE = (150, 0, 0, 60, 80)
SCORE_PER_LEVEL = (120, 30, 45, 50, 25)
DEFENSE_PER_LEVEL = (40, 0, 0, 15, 25)
FOOD_PER_LEVEL = (0, 6, 0, 0, 0)
WOOD_PER_LEVEL = (0, 2, 0, 0, 0)
GOLD_PER_LEVEL = (0, 0, 8, 0, 0)
STONE_PER_LEVEL = (1, 0, 0, 0, 0)
ARMY_PER_LEVEL = (0, 0, 0, 4, 0)

STANCE_NAMES = ("neutral", "war", "ally")
STANCE_INDEX = {name: idx for idx, name in enumerate(STANCE_NAMES)}
STANCE_NEUTRAL = 0
STANCE_WAR = 1
STANCE_ALLY = 2

MAX_LEVEL = 5
MAX_STRUCTURES = 40
MAX_TREATIES = 32
MAX_TURNS = 50
MAX_POP = 999
MAX_ARMY = 9999
RESOURCE_CAP = 999999
JOURNAL_LIMIT = 64


@dataclass
class Structure:
    """A built structure, identified by a stable monotonic integer id."""

    sid: int
    kind: int
    level: int = 1

    def score(self):
        """Score contributed by this structure."""
        return SCORE_PER_LEVEL[self.kind] * self.level

    def defense(self):
        """Defense contributed by this structure."""
        return DEFENSE_PER_LEVEL[self.kind] * self.level


@dataclass
class Kingdom:
    """Complete mutable kingdom state, including counters used by scoring."""

    initialized: bool = False
    turn: int = 0
    gold: int = 0
    food: int = 0
    wood: int = 0
    stone: int = 0
    pop: int = 0
    army: int = 0
    next_id: int = 1
    wins: int = 0
    losses: int = 0
    famines: int = 0
    structures: List[Structure] = field(default_factory=list)
    treaties: Dict[str, int] = field(default_factory=dict)

    def defense(self):
        """Total defense across every structure."""
        return sum(item.defense() for item in self.structures)

    def score(self):
        """Aggregate kingdom score, never negative."""
        base = sum(item.score() for item in self.structures)
        total = base + 15 * self.wins - 10 * self.losses
        return total if total > 0 else 0


def clamp(value, low, high):
    """Clamp an integer into the inclusive range [low, high]."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def build_cost(kind):
    """Return the (gold, wood, stone) cost tuple for a new structure."""
    return COST_GOLD[kind], COST_WOOD[kind], COST_STONE[kind]


def upgrade_cost(kind, level):
    """Return the cost tuple for raising a structure from `level` to `level + 1`."""
    gold = (COST_GOLD[kind] // 2 + 20) * level
    wood = (COST_WOOD[kind] // 2 + 10) * level
    stone = (COST_STONE[kind] // 2 + 10) * level
    return gold, wood, stone


def faction_hash(name):
    """Deterministic positional character checksum used for foe strength."""
    total = 0
    for index, ch in enumerate(name):
        total += (index + 1) * ord(ch)
    return total


def stance_name(value):
    """Canonical stance label for a stance index."""
    if 0 <= value < len(STANCE_NAMES):
        return STANCE_NAMES[value]
    return "neutral"


def ally_count(treaties):
    """Number of allied treaties in the treaty map."""
    return sum(1 for value in treaties.values() if value == STANCE_ALLY)


def kind_name(kind):
    """Canonical structure label for a type index."""
    return STRUCTURE_TYPES[kind]
