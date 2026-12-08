"""Battlefield entities, tactical constants, and invariant checks."""

from dataclasses import dataclass

SIDES = ("blue", "red")
KINDS = ("infantry", "cavalry", "artillery")
STATUS_ACTIVE = "active"
STATUS_DEAD = "dead"
MAX_UNITS = 64
MAX_HP = 999
MAX_ATK = 999
MAX_RANGE = 20
MOVE_LIMITS = {"infantry": 2, "cavalry": 4, "artillery": 1}
KIND_ORDER = {"infantry": 0, "cavalry": 1, "artillery": 2}


@dataclass
class Unit:
    """A single deployed combatant with integer-only combat statistics."""

    uid: str
    side: str
    kind: str
    x: int
    y: int
    hp: int
    atk: int
    range: int
    status: str = STATUS_ACTIVE

    @property
    def active(self):
        return self.status == STATUS_ACTIVE

    @property
    def move_limit(self):
        return MOVE_LIMITS.get(self.kind, 0)

    def render(self):
        return (
            f"UNIT id={self.uid} side={self.side} kind={self.kind} "
            f"x={self.x} y={self.y} hp={self.hp} atk={self.atk} "
            f"range={self.range} status={self.status}"
        )

    def clone(self):
        return Unit(self.uid, self.side, self.kind, self.x, self.y,
                    self.hp, self.atk, self.range, self.status)


def valid_side(value):
    return value in SIDES


def valid_kind(value):
    return value in KINDS


def valid_status(value):
    return value in (STATUS_ACTIVE, STATUS_DEAD)


def opposite(side):
    return "red" if side == "blue" else "blue"


def move_capacity(unit):
    """Kind-aware movement allowance shared by validation and reports."""
    return unit.move_limit


def within_grid(width, height, x, y):
    return 0 <= x < width and 0 <= y < height


def manhattan(ax, ay, bx, by):
    return abs(ax - bx) + abs(ay - by)


def new_unit(uid, side, kind, x, y, hp, atk, unit_range):
    """Build an active unit and defensively re-check all domain literals."""
    if not valid_side(side) or not valid_kind(kind):
        return None
    if hp < 1 or hp > MAX_HP or atk < 1 or atk > MAX_ATK:
        return None
    if unit_range < 1 or unit_range > MAX_RANGE:
        return None
    return Unit(uid, side, kind, x, y, hp, atk, unit_range)


def damage_for(attacker, distance):
    """Compute the deterministic strike damage without float arithmetic."""
    raw = attacker.atk - distance
    return raw if raw > 1 else 1
