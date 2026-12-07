"""Warlord entities, terrain constants and integer invariants."""
from dataclasses import dataclass

ATTACK_MOD = {
    "PLAINS": 120, "FOREST": 90, "HILLS": 100,
    "DESERT": 80, "COAST": 95,
}
DEFENSE_MOD = {
    "PLAINS": 100, "FOREST": 140, "HILLS": 130,
    "DESERT": 90, "COAST": 110,
}
MAX_LEVEL = 5
TROOP_CAPACITY = 1000


@dataclass
class Warlord:
    ident: int
    name: str
    terrain: str
    gold: int = 0
    troops: int = 0
    level: int = 1
    territory: int = 1
    wins: int = 0
    losses: int = 0
    active: bool = True

    def power(self):
        """Power stays in exact non-negative integer space."""
        return self.troops * self.level + self.gold // 2 + self.territory * 100

    def is_active(self):
        return self.active

    def snapshot(self):
        return {
            "ident": self.ident, "name": self.name, "terrain": self.terrain,
            "gold": self.gold, "troops": self.troops, "level": self.level,
            "territory": self.territory, "wins": self.wins,
            "losses": self.losses, "active": self.active,
        }


def build_warlord(ident, name, terrain, gold, troops):
    return Warlord(ident=ident, name=name, terrain=terrain, gold=gold, troops=troops)


def restore_warlord(state):
    return Warlord(**state)


def attack_modifier(terrain):
    return ATTACK_MOD[terrain]


def defense_modifier(terrain):
    return DEFENSE_MOD[terrain]


def capacity(level):
    return level * TROOP_CAPACITY


def invariants_hold(entity):
    return (entity.ident > 0 and entity.gold >= 0 and entity.troops >= 0
            and 1 <= entity.level <= MAX_LEVEL and entity.territory >= 0
            and entity.wins >= 0 and entity.losses >= 0)
