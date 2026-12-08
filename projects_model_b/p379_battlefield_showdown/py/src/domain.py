"""Battlefield entities, weapon constants and invariant builders."""
from dataclasses import dataclass

TEAMS = ("ALPHA", "BETA")
WEAPONS = ("RIFLE", "SMG", "SNIPER", "SHOTGUN")
TACTICS = ("ASSAULT", "COVER", "FLANK")
ZONE_NAMES = ("ALPHA", "BRAVO", "CHARLIE")
STATUS_ACTIVE = "ACTIVE"
STATUS_DOWN = "DOWN"

WEAPON_BASE = {"RIFLE": 240, "SMG": 180, "SNIPER": 320, "SHOTGUN": 280}
WEAPON_RATE = {"RIFLE": 15, "SMG": 18, "SNIPER": 10, "SHOTGUN": 13}
TACTIC_BPS = {"ASSAULT": 10000, "COVER": 7500, "FLANK": 11500}


@dataclass
class Unit:
    """One persistent combatant in the deterministic battle."""
    callsign: str
    team: str
    weapon: str
    hp: int
    max_hp: int
    armor: int
    damage: int = 0
    kills: int = 0
    status: str = STATUS_ACTIVE
    last_zone: str = "-"

    def score(self):
        """Compact unit score used by the leaderboard."""
        bonus = 100 if self.status == STATUS_ACTIVE else 0
        return self.damage + self.kills * 100 + bonus


def create_unit(callsign, team, weapon, hp, armor):
    """Build a validated unit after parser-level range checks."""
    if team not in TEAMS or weapon not in WEAPONS:
        return None
    if hp < 100 or hp > 1000 or armor < 0 or armor > 80:
        return None
    return Unit(callsign, team, weapon, hp, hp, armor)


def clone_unit(unit):
    """Copy a unit so journal snapshots never alias live state."""
    return Unit(unit.callsign, unit.team, unit.weapon, unit.hp, unit.max_hp,
                unit.armor, unit.damage, unit.kills, unit.status, unit.last_zone)


def initial_zone():
    """Create a neutral objective zone record."""
    return {"pressure": 0, "holder": "NONE"}


def clone_zones(zones):
    """Deep-copy the compact objective dictionary."""
    return {name: dict(zones[name]) for name in ZONE_NAMES}


def zone_holder(pressure):
    """Map signed pressure to a holder; contested space stays NONE."""
    if pressure >= 60:
        return "ALPHA"
    if pressure <= -60:
        return "BETA"
    return "NONE"
