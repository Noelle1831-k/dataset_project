"""Domain entities, role constants, and invariant helpers."""

from dataclasses import dataclass, replace

ROLE_ORDER = ("TANK", "HEAL", "DPS", "SUPPORT")
ROLE_MEMBER = frozenset(ROLE_ORDER)
MIN_POWER = 0
MAX_POWER = 100
MIN_SYNERGY = 0
MAX_SYNERGY = 100
MIN_COST = 1
MAX_COST = 999
MAX_BUDGET = 4000


@dataclass(slots=True)
class CharacterClass:
    """One registered RPG class and its balancing attributes."""

    id: str
    role: str
    power: int
    synergy: int
    cost: int


def is_role(value):
    """Return True when value is one of the four canonical roles."""
    return value in ROLE_MEMBER


def role_index(role):
    """Return the canonical output position for a role."""
    for index, value in enumerate(ROLE_ORDER):
        if value == role:
            return index
    return len(ROLE_ORDER)


def score_of(entry):
    """Return the deterministic integer class score."""
    return 2 * entry.power + entry.synergy


def clone_entry(entry):
    """Create an independent copy safe for journal snapshots."""
    return replace(entry)


def invariants_hold(entry):
    """Validate all entity bounds without relying on the parser."""
    if not is_role(entry.role):
        return False
    return (MIN_POWER <= entry.power <= MAX_POWER
            and MIN_SYNERGY <= entry.synergy <= MAX_SYNERGY
            and MIN_COST <= entry.cost <= MAX_COST)


def build_entry(identifier, role, power, synergy, cost):
    """Build a domain entity after all parser checks have passed."""
    return CharacterClass(identifier, role, power, synergy, cost)
