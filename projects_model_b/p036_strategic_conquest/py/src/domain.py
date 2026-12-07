"""Conquest entities, terrain constants, invariant checks, and combat primitives."""
from dataclasses import dataclass

TERRAINS = ("plains", "hills", "forest", "fortress")
TERRAIN_BONUS = {
    "plains": (3, 1),
    "hills": (1, 3),
    "forest": (2, 2),
    "fortress": (0, 5),
}
NEUTRAL = "none"
STATUS_NEUTRAL = "neutral"
STATUS_HELD = "held"


@dataclass
class Province:
    """A capturable province on the deterministic map."""
    pid: str
    index: int
    terrain: str
    owner: str
    garrison: int
    value: int


@dataclass
class Army:
    """A mobile force registered to one owner."""
    aid: str
    owner: str
    strength: int
    location: str


def build_province(index: int) -> Province:
    """Create a neutral province using the fixed terrain and resource cycle."""
    terrain = TERRAINS[(index - 1) % len(TERRAINS)]
    garrison = 6 + (index % 4) * 2
    value = 5 + (index * 3) % 9
    return Province(f"P{index}", index, terrain, NEUTRAL, garrison, value)


def terrain_bonus(terrain: str, defense: bool) -> int:
    """Read the attack or defense portion of a terrain bonus pair."""
    pair = TERRAIN_BONUS.get(terrain, (0, 0))
    return pair[1] if defense else pair[0]


def province_status(province: Province) -> str:
    """Derive the public status token from province ownership."""
    return STATUS_NEUTRAL if province.owner == NEUTRAL else STATUS_HELD


def valid_identifier(value: str | None) -> bool:
    """Apply the shared identifier policy used by registry mutations."""
    if value is None or not 1 <= len(value) <= 12:
        return False
    return all(char.isalnum() or char == "_" for char in value)


def attack_power(army: Army, province: Province) -> int:
    """Compute the integer attack score before one battle."""
    return army.strength * 2 + terrain_bonus(province.terrain, False)


def defense_power(province: Province) -> int:
    """Compute the integer defense score before one battle."""
    return province.garrison * 2 + terrain_bonus(province.terrain, True)
