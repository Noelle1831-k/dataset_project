"""Domain entities, constants and invariant helpers for Gunner Strike."""
from dataclasses import dataclass, field

WEAPONS = {"pistol": (10, 1), "rifle": (25, 3), "cannon": (60, 5)}
ABILITIES = ("damage", "armor", "magazine")
UPGRADE_SLOTS = {"damage": "damage_level", "armor": "armor_level", "magazine": "mag_level"}
DIRS = {"north": (0, 1), "south": (0, -1), "east": (1, 0), "west": (-1, 0)}


@dataclass
class Enemy:
    """One deterministic arena opponent."""
    eid: int
    kind: str
    x: int
    y: int
    hp: int
    max_hp: int
    bounty: int
    status: str = "alive"


@dataclass
class RunState:
    """Mutable run counters and player position."""
    initialized: bool = False
    level: int = 0
    hp: int = 0
    max_hp: int = 0
    ammo: int = 0
    score: int = 0
    x: int = 0
    y: int = 0
    turn: int = 0
    kills: int = 0
    moves: int = 0
    upgrades: int = 0
    damage_dealt: int = 0
    damage_level: int = 0
    armor_level: int = 0
    mag_level: int = 0


def clamp(value, low, high):
    """Clamp an integer into an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def weapon_spec(name):
    """Return (base damage, ammo cost) for a weapon name."""
    return WEAPONS.get(name)


def upgrade_cost(ability, level):
    """Return the deterministic score price for the next upgrade level."""
    bases = {"damage": 50, "armor": 40, "magazine": 30}
    steps = {"damage": 40, "armor": 30, "magazine": 20}
    return bases[ability] + steps[ability] * level


def upgrade_level(state, ability):
    """Read the current level for a named ability."""
    return getattr(state, UPGRADE_SLOTS[ability])


def apply_upgrade(state, ability):
    """Mutate one upgrade track and return its new level or None when capped."""
    current = upgrade_level(state, ability)
    if current >= 5:
        return None
    setattr(state, UPGRADE_SLOTS[ability], current + 1)
    if ability == "magazine":
        state.ammo += 10
    return current + 1


def spawn_enemies(level):
    """Build the deterministic enemy roster for a level."""
    count = 3 + (1 if level >= 5 else 0) + (1 if level >= 10 else 0)
    roster = []
    for index in range(1, count + 1):
        if index == count and level % 5 == 0:
            kind = "boss"
        elif (index + level) % 3 == 0:
            kind = "elite"
        else:
            kind = "grunt"
        if kind == "grunt":
            max_hp, bounty = 30 + level * 4, 20 + level
        elif kind == "elite":
            max_hp, bounty = 55 + level * 6, 45 + level * 2
        else:
            max_hp, bounty = 180 + level * 15, 120 + level * 5
        x = (level * 2 + index * 3) % 8
        y = (level + index * 5) % 8
        roster.append(Enemy(index, kind, x, y, max_hp, max_hp, bounty))
    return roster
