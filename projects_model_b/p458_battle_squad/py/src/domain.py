"""Battle Squad entities, role constants, and invariant-preserving builders."""
from dataclasses import dataclass, replace

ROLE_ORDER = ("vanguard", "ranger", "medic")
ROLE_LABEL = {role: role for role in ROLE_ORDER}
STATUS_ACTIVE = 1
STATUS_RESERVE = 0


@dataclass
class Unit:
    """A roster member with immutable identity and mutable combat stats."""

    id: str
    name: str
    role: str
    power: int
    stamina: int
    cost: int
    active: int = STATUS_ACTIVE

    def copy(self):
        """Return an independent snapshot copy."""
        return replace(self)


def build_unit(uid, name, role, power, stamina, cost):
    """Build a validated unit after parser bounds have been applied."""
    if role not in ROLE_LABEL:
        raise ValueError("role")
    if power < 0 or stamina < 0 or cost < 1:
        raise ValueError("stats")
    return Unit(uid, name, role, power, stamina, cost, STATUS_ACTIVE)


def adjusted_power(unit):
    """Apply the exact integer role multiplier used by drill scoring."""
    if unit.role == "vanguard":
        return unit.power * 11 // 10
    if unit.role == "ranger":
        return unit.power * 12 // 10
    return unit.power * 9 // 10


def with_stats(unit, power=None, stamina=None, cost=None):
    """Return a changed copy while preserving identity and role."""
    return replace(
        unit,
        power=unit.power if power is None else power,
        stamina=unit.stamina if stamina is None else stamina,
        cost=unit.cost if cost is None else cost,
    )


def unit_line(unit):
    """Canonical single-line domain rendering."""
    return (
        f"UNIT id={unit.id} name={unit.name} role={unit.role} "
        f"power={unit.power} stamina={unit.stamina} cost={unit.cost} "
        f"active={unit.active}"
    )
