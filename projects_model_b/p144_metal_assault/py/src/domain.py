"""Domain units, immutable identity rules and combat scoring."""
from dataclasses import dataclass

ACTIVE = "ACTIVE"
KIA = "KIA"
ROLE_BONUS = {"ASSAULT": 25, "RECON": 20, "SUPPORT": 30}


@dataclass
class Unit:
    """One indexed member of the assault squad."""
    eid: str
    role: str
    hp: int
    atk: int
    kills: int = 0
    status: str = ACTIVE

    def score(self):
        """Compute the deterministic leaderboard score."""
        return self.hp * 2 + self.atk * 3 + ROLE_BONUS[self.role] + self.kills * 10

    def alive(self):
        """Return whether the unit can still act."""
        return self.status == ACTIVE


def build_unit(eid, role, hp, atk):
    """Construct a fresh active unit after invariant checks."""
    if role not in ROLE_BONUS or hp < 1 or hp > 1000 or atk < 1 or atk > 500:
        return None
    return Unit(eid=eid, role=role, hp=hp, atk=atk)


def apply_damage(unit, damage):
    """Apply non-negative integer damage and update the KIA invariant."""
    unit.hp = max(0, unit.hp - damage)
    if unit.hp == 0:
        unit.status = KIA
    return unit


def unit_snapshot(unit):
    """Serialize the mutable fields used by journal restoration."""
    return (unit.eid, unit.role, unit.hp, unit.atk, unit.kills, unit.status)
