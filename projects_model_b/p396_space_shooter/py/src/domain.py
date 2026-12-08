"""Domain entities, stable constants, and construction invariants."""

from dataclasses import dataclass

ACTIVE = "active"
DESTROYED = "destroyed"
ENEMY_TYPES = {
    "scout": {"base": 100, "rank": 1},
    "fighter": {"base": 250, "rank": 2},
    "boss": {"base": 1000, "rank": 3},
}
STATUS_VALUES = (ACTIVE, DESTROYED)
MAX_STAT = 100


@dataclass
class Ship:
    """Player-controlled defender with deterministic integer statistics."""
    x: int
    y: int
    power: int
    hull: int
    shield: int
    fuel: int
    credits: int
    score: int
    kills: int


@dataclass
class Enemy:
    """An invading craft; destroyed entities stay addressable for reports."""
    ident: str
    kind: str
    x: int
    y: int
    hp: int
    max_hp: int
    status: str


def build_ship(power, hull, shield):
    """Create the standard ship at sector center with full fuel."""
    return Ship(500, 500, power, hull, shield, 100, 0, 0, 0)


def build_enemy(ident, kind, x, y, hp):
    """Create an active enemy using a validated type and non-negative hp."""
    return Enemy(ident, kind, x, y, hp, hp, ACTIVE)


def valid_kind(kind):
    """Return whether the token names a supported enemy class."""
    return kind in ENEMY_TYPES


def valid_status(status):
    """Return whether the token names a supported lifecycle state."""
    return status in STATUS_VALUES


def kill_reward(enemy):
    """Compute exact base score and credit reward for one destroyed enemy."""
    base = ENEMY_TYPES[enemy.kind]["base"]
    return base + enemy.max_hp * 2, base // 10
