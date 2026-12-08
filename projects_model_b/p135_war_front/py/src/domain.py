"""Domain entities, status constants and power invariants for War Front."""

from dataclasses import dataclass

MAX_STAT = 10000

RESERVE = "RESERVE"
DEPLOYED = "DEPLOYED"
DESTROYED = "DESTROYED"
NO_FRONT = "-"

KIND_BONUS = {"INFANTRY": 100, "ARMOR": 160, "ARTILLERY": 140, "RECON": 80}
MOVE_COST = {"INFANTRY": 5, "ARMOR": 12, "ARTILLERY": 9, "RECON": 4}


@dataclass
class Unit:
    """A single army unit tracked by the war-front registry."""

    uid: str
    kind: str
    strength: int
    supply: int
    front: str = NO_FRONT
    status: str = RESERVE

    def power(self):
        """Exact integer combat power derived from strength, supply and kind."""
        bonus = KIND_BONUS[self.kind]
        return (self.strength * 3 + self.supply * 2 + bonus) // 5

    def copy(self):
        """Return an independent snapshot copy of this unit."""
        return Unit(self.uid, self.kind, self.strength, self.supply,
                    self.front, self.status)


def build_unit(uid, kind, strength, supply):
    """Construct a fresh reserve unit after clamping invariants."""
    if strength < 0:
        strength = 0
    if strength > MAX_STAT:
        strength = MAX_STAT
    if supply < 0:
        supply = 0
    if supply > MAX_STAT:
        supply = MAX_STAT
    return Unit(uid, kind, strength, supply, NO_FRONT, RESERVE)


def is_live(unit):
    """True when the unit still counts toward statistics."""
    return unit.status != DESTROYED


def apply_damage(unit, damage, drain):
    """Apply damage and supply drain, marking the unit destroyed at zero."""
    if damage > unit.strength:
        unit.strength = 0
    else:
        unit.strength -= damage
    if drain > unit.supply:
        unit.supply = 0
    else:
        unit.supply -= drain
    if unit.strength == 0:
        unit.status = DESTROYED
        unit.front = NO_FRONT
        unit.supply = 0
    return unit
