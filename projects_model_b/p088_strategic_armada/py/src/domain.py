"""Fleet entities, class factors, and invariant checks."""
from __future__ import annotations
from dataclasses import dataclass
from lexer import InputError, parse_identifier, parse_int

CLASS_FACTORS = {"scout": 1, "frigate": 2, "cruiser": 3, "dread": 4}
STATUSES = ("ready", "deployed", "destroyed")
CAPS = {"attack": 300, "shield": 300, "speed": 80}
COST_RATES = {"attack": 6, "shield": 5, "speed": 4}
MAX_SHIPS = 64

@dataclass
class Ship:
    """A mutable capital ship in the admiral's registry."""
    ident: str
    cls: str
    attack: int
    shield: int
    speed: int
    hull: int
    max_hull: int
    status: str = "ready"
    sector: int = 0
    threat: int = 0
    kills: int = 0

def class_factor(cls: str) -> int:
    """Return the multiplicative construction factor."""
    return CLASS_FACTORS[cls]

def registration_cost(cls: str, attack: int, shield: int, speed: int) -> int:
    """Compute the exact integer requisition cost."""
    return class_factor(cls) * (attack * 4 + shield * 3 + speed * 2)

def make_ship(ident: str, cls: str, attack: int, shield: int, speed: int) -> Ship:
    """Validate fields and construct a ready ship."""
    ident = parse_identifier(ident)
    cls = cls.lower()
    if cls not in CLASS_FACTORS:
        raise InputError("ARG")
    attack = parse_int(str(attack), 0, CAPS["attack"])
    shield = parse_int(str(shield), 0, CAPS["shield"])
    speed = parse_int(str(speed), 1, CAPS["speed"])
    hull = 80 + shield * 2
    return Ship(ident, cls, attack, shield, speed, hull, hull)

def upgrade_value(ship: Ship, stat: str, delta: int) -> int:
    """Return the post-upgrade stat or reject a cap overflow."""
    if stat not in CAPS:
        raise InputError("ARG")
    value = getattr(ship, stat) + delta
    if value > CAPS[stat]:
        raise InputError("LIMIT")
    return value

def upgrade_cost(ship: Ship, stat: str, delta: int) -> int:
    """Compute exact upgrade cost for a validated stat."""
    return class_factor(ship.cls) * delta * COST_RATES[stat]

def snapshot_ship(ship: Ship) -> dict:
    """Export a detached plain-data ship snapshot."""
    return ship.__dict__.copy()

def restore_ship(data: dict) -> Ship:
    """Rebuild a ship from a plain-data snapshot."""
    return Ship(**data)
