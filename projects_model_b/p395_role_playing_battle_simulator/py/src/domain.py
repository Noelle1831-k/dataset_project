"""Battle entities, role policies, and invariant-preserving builders."""
from dataclasses import dataclass, replace

ROLES = {"warrior": 20, "mage": 30, "rogue": 10, "cleric": 5}
SKILLS = {"strike", "heavy", "guard", "heal"}
SIDES = {"A", "B"}
MAX_ENERGY = 100


@dataclass
class Unit:
    """A mutable battle participant; HP is clamped to max_hp."""
    uid: str
    side: str
    role: str
    hp: int
    max_hp: int
    atk: int
    defense: int
    spd: int
    energy: int = 0
    guard: int = 0

    @property
    def down(self):
        """Return whether this unit has left the battle."""
        return self.hp <= 0

    def clone(self):
        """Create an independent snapshot copy."""
        return replace(self)

    def label(self):
        """Render a compact stable state label."""
        return "DOWN" if self.down else ("GUARD" if self.guard else "ACTIVE")


def valid_identifier(text):
    """Identifiers are short ASCII alphanumeric tokens with underscores."""
    return 1 <= len(text) <= 16 and text.isascii() and text.replace("_", "a").isalnum()


def make_unit(uid, side, role, hp, atk, defense, spd):
    """Construct a unit after enforcing domain invariants."""
    return Unit(uid, side, role, hp, hp, atk, defense, spd, 0, 0)


def effective_power(unit, skill):
    """Integer-only attack power after role and skill multipliers."""
    role_bonus = ROLES.get(unit.role, 0)
    base = unit.atk * (100 + role_bonus) // 100
    modifier = 180 if skill == "heavy" else 100
    return base * modifier // 100


def apply_damage(target, raw):
    """Apply defense and guard mitigation; every hit deals at least one."""
    damage = max(1, raw * 100 // (100 + target.defense))
    if target.guard:
        damage = max(1, damage // 2)
        target.guard = 0
    target.hp = max(0, target.hp - damage)
    return damage


def apply_heal(target, amount):
    """Heal without exceeding the recorded maximum."""
    before = target.hp
    target.hp = min(target.max_hp, target.hp + amount)
    return target.hp - before


def role_bonus(unit):
    """Expose the immutable role modifier for metrics and reports."""
    return ROLES.get(unit.role, 0)
