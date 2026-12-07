"""Galactic entities, constants and integer invariants."""

from __future__ import annotations

from dataclasses import dataclass

ACTIVE = "ACTIVE"
DOWN = "DOWN"
OPEN = "OPEN"
CLEARED = "CLEARED"
MIN_SHIP = 1
MAX_SHIP = 5
MAX_THREAT = 300
WEAPONS = {1: "laser", 2: "plasma", 3: "rail"}


@dataclass
class Pilot:
    """A deployed pilot with its deterministic combat record."""

    ident: str
    ship: int
    hull: int
    max_hull: int
    status: str
    kills: int = 0
    score: int = 0
    shots: int = 0


@dataclass
class Sector:
    """A planetary system and its remaining hostile integrity."""

    ident: str
    threat: int
    integrity: int
    max_integrity: int
    reward: int
    status: str
    visits: int = 0
    damage: int = 0


def pilot_hull(ship: int) -> int:
    """Base hull for a hull class."""
    return 120 + 30 * ship


def sector_integrity(threat: int) -> int:
    """Hostile integrity derived from integer threat."""
    return 100 + 3 * threat


def sector_reward(threat: int) -> int:
    """Recovery bounty for a cleared sector."""
    return 40 + 2 * threat


def make_pilot(ident: str, ship: int) -> Pilot:
    """Build a fresh active pilot, checking the class invariant."""
    if ship < MIN_SHIP or ship > MAX_SHIP:
        raise ValueError("ship")
    hull = pilot_hull(ship)
    return Pilot(ident, ship, hull, hull, ACTIVE)


def make_sector(ident: str, threat: int) -> Sector:
    """Build an open sector with exact scaled counters."""
    if threat < 0 or threat > MAX_THREAT:
        raise ValueError("threat")
    integrity = sector_integrity(threat)
    return Sector(ident, threat, integrity, integrity, sector_reward(threat), OPEN)


def attack_power(ship: int, weapon: int) -> int:
    """Raw weapon output for a pilot class."""
    return 25 + 8 * ship + 12 * weapon


def sector_damage(power: int, threat: int) -> int:
    """Non-negative floor-divided damage, always at least five."""
    return max(5, power - threat // 10)


def counter_damage(threat: int, ship: int) -> int:
    """Deterministic retaliation, always at least two."""
    return max(2, threat // 15 - 2 * ship)


def is_down(pilot: Pilot) -> bool:
    """Whether a pilot has lost all hull."""
    return pilot.status == DOWN or pilot.hull <= 0


def apply_counter(pilot: Pilot, amount: int) -> None:
    """Apply damage and atomically update the pilot status."""
    pilot.hull = max(0, pilot.hull - amount)
    if pilot.hull == 0:
        pilot.status = DOWN
