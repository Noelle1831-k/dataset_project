"""Kingdom entities, terrain constants and invariant helpers."""
from dataclasses import dataclass

TERRAIN = {
    "PLAINS": (2, 1),
    "FOREST": (0, 3),
    "HILLS": (1, 4),
    "COAST": (3, 0),
}
SECTORS = ("farm", "mine", "barracks", "walls")
ACTIVE = "ACTIVE"
FALLEN = "FALLEN"


@dataclass
class Kingdom:
    """Mutable kingdom aggregate stored by the registry."""
    kid: str
    name: str
    terrain: str
    farm: int = 1
    mine: int = 1
    barracks: int = 1
    walls: int = 1
    grain: int = 0
    gold: int = 0
    troops: int = 0
    morale: int = 60
    wins: int = 0
    losses: int = 0
    status: str = ACTIVE


def valid_word(value):
    """Accept compact identifiers made of letters, digits, dash and underscore."""
    return bool(value) and len(value) <= 31 and all(
        ch.isalnum() or ch in "_-" for ch in value)


def make_kingdom(kid, name, terrain, grain, gold, troops):
    """Build a validated kingdom or return None."""
    if (not valid_word(kid) or not valid_word(name) or terrain not in TERRAIN
            or min(grain, gold, troops) < 0 or troops == 0):
        return None
    return Kingdom(kid, name, terrain, grain=grain, gold=gold, troops=troops)


def score(k):
    """Compute the canonical deterministic kingdom score."""
    levels = k.farm + k.mine + k.barracks + k.walls
    return (k.grain // 10 + k.gold // 5 + k.troops * 2 + levels * 15
            + k.wins * 40 - k.losses * 15 + k.morale // 2)


def snapshot(k):
    """Copy a kingdom into a plain dictionary for journal storage."""
    return dict(k.__dict__)


def restore(data):
    """Rebuild a kingdom from a journal snapshot dictionary."""
    return Kingdom(**data)
