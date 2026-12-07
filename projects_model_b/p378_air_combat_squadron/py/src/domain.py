"""Domain entities and invariant-preserving aircraft builders."""
from dataclasses import dataclass, replace

ROLE_BASE = {"FIGHTER": 100, "INTERCEPTOR": 90, "BOMBER": 70}
ROLE_DEFENSE = {"FIGHTER": 2, "INTERCEPTOR": 3, "BOMBER": 1}


@dataclass
class Unit:
    """One aircraft in the squadron registry."""
    ident: str
    role: str
    hp: int
    fuel: int
    ammo: int
    score: int = 0
    sorties: int = 0
    status: str = "ACTIVE"


def make_unit(ident, role, hp, fuel, ammo):
    """Build a validated unit at its deployment invariants."""
    if not 1 <= hp <= 120 or not 0 <= fuel <= 100 or not 0 <= ammo <= 40:
        raise ValueError("domain")
    status = "ACTIVE" if hp > 30 else "DAMAGED"
    return Unit(ident, role, hp, fuel, ammo, 0, 0, status)


def set_status(unit):
    """Refresh status after damage using the 30-hp threshold."""
    if unit.hp <= 0:
        unit.hp = 0
        unit.status = "DOWN"
    elif unit.hp <= 30:
        unit.status = "DAMAGED"
    else:
        unit.status = "ACTIVE"
    return unit


def engage_effect(unit, threat):
    """Apply one deterministic engagement and return this sortie's score."""
    defense = ROLE_DEFENSE[unit.role]
    unit.fuel -= threat
    unit.ammo -= 2
    unit.hp -= max(1, 4 * threat - defense)
    set_status(unit)
    gain = ROLE_BASE[unit.role] + 25 * threat + 2 * (unit.hp // 10)
    unit.score += gain
    unit.sorties += 1
    return gain


def supply_effect(unit, fuel, ammo):
    """Add capped fuel and ammunition without changing mission damage."""
    unit.fuel = min(100, unit.fuel + fuel)
    unit.ammo = min(40, unit.ammo + ammo)
    return unit


def unit_valid(unit):
    """Check the range and consistency invariants used by reports."""
    if not 0 <= unit.hp <= 120 or not 0 <= unit.fuel <= 100:
        return False
    if not 0 <= unit.ammo <= 40 or unit.score < 0 or unit.sorties < 0:
        return False
    return unit.status in ("ACTIVE", "DAMAGED", "DOWN")


def clone_unit(unit):
    """Return an independent copy for journal snapshots."""
    return replace(unit)
