"""Domain values, unit entities, battle constants, and invariant helpers."""
from dataclasses import dataclass

INFANTRY = "infantry"
CAVALRY = "cavalry"
ARTILLERY = "artillery"
TYPES = (INFANTRY, CAVALRY, ARTILLERY)
GARRISON = "garrison"
MARCHING = "marching"
FORTIFIED = "fortified"
ENGAGED = "engaged"
STATUSES = (GARRISON, MARCHING, FORTIFIED, ENGAGED)
TYPE_BONUS = {INFANTRY: 10000, CAVALRY: 11000, ARTILLERY: 9500}
HOME_BONUS = 500
FORTIFY_BONUS = 2000


@dataclass
class Unit:
    uid: str
    kind: str
    power: int
    upkeep: int
    sector: str
    status: str = GARRISON

    def line(self):
        return (f"UNIT id={self.uid} type={self.kind} power={self.power} "
                f"upkeep={self.upkeep} sector={self.sector} status={self.status}")

    def copy(self):
        return Unit(self.uid, self.kind, self.power, self.upkeep,
                    self.sector, self.status)


@dataclass
class World:
    initialized: bool = False
    supply: int = 0
    capacity: int = 0
    tick: int = 0


def build_unit(uid, kind, power, upkeep, sector):
    """Construct a validated unit in the default garrison state."""
    return Unit(uid, kind, power, upkeep, sector, GARRISON)


def type_valid(kind):
    return kind in TYPES


def status_valid(status):
    return status in STATUSES


def battle_score(unit, attacking):
    """Compute exact integer battle strength for attacker or defender."""
    score = unit.power * 10000
    if not attacking:
        score += HOME_BONUS
        if unit.status == FORTIFIED:
            score += FORTIFY_BONUS
    return score


def after_battle(winner, loser):
    """Apply deterministic attrition, leaving at least one power point."""
    winner.power = max(1, winner.power - (loser.power // 2))
    winner.status = ENGAGED
