"""Domain entities, status constants and invariant checks."""

from dataclasses import dataclass

STATUS_ACTIVE = "active"
STATUS_FALLEN = "fallen"

GRID = 10
MAX_HP = 999
MAX_POWER = 999
MAX_ARMOR = 999

THREAT_KINDS = {
    "goblin": 10000,
    "wraith": 12500,
    "golem": 15000,
}


@dataclass
class Hero:
    """A maze runner with integer-only combat statistics."""

    hero_id: str
    hp: int
    power: int
    armor: int
    cell: int = 0
    kills: int = 0
    score: int = 0
    moves: int = 0
    status: str = STATUS_ACTIVE

    def clone(self):
        """Return an independent copy used by journal snapshots."""
        return Hero(
            self.hero_id, self.hp, self.power, self.armor, self.cell,
            self.kills, self.score, self.moves, self.status,
        )

    def alive(self):
        return self.status == STATUS_ACTIVE

    def floor(self):
        return self.cell // GRID

    def room(self):
        return self.cell % GRID


def build_hero(hero_id, hp, power, armor, cell=0):
    """Construct a validated hero at the start of a run."""
    if hp < 1 or hp > MAX_HP:
        raise ValueError("hp out of range")
    if power < 1 or power > MAX_POWER:
        raise ValueError("power out of range")
    if armor < 0 or armor > MAX_ARMOR:
        raise ValueError("armor out of range")
    if cell < 0 or cell >= GRID * GRID:
        raise ValueError("cell out of range")
    return Hero(hero_id, hp, power, armor, cell)
