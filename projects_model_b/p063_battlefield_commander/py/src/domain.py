"""Battlefield entities, constants, builders and serialization helpers."""

from dataclasses import dataclass, field
from typing import Any, Dict

TERRAIN_FACTOR = {"plains": 10000, "forest": 9000, "hills": 11000, "desert": 8000}
STANCE_FACTOR = {"assault": 12000, "defend": 10000, "flank": 11500}
UNIT_TYPES = ("infantry", "cavalry", "artillery")
STANCES = ("assault", "defend", "flank")


def clamp(value: int, low: int, high: int) -> int:
    """Clamp an integer into a closed interval."""
    if value < low:
        return low
    if value > high:
        return high
    return value


@dataclass
class Squad:
    """A roster entity with persistent engagement counters."""
    sid: str
    unit: str
    strength: int
    sector: int
    stance: str
    wins: int = 0
    losses: int = 0
    battles: int = 0

    def score(self) -> int:
        """Compute the non-negative deterministic leaderboard score."""
        raw = self.strength * 10 + self.wins * 25 - self.losses * 15
        return raw if raw > 0 else 0

    def to_dict(self) -> Dict[str, Any]:
        """Freeze mutable fields for journal snapshots."""
        return {"id": self.sid, "type": self.unit, "strength": self.strength,
                "sector": self.sector, "stance": self.stance, "wins": self.wins,
                "losses": self.losses, "battles": self.battles}


@dataclass
class GameState:
    """World-level resources and aggregate battle counters."""
    terrain: str = "plains"
    supplies: int = 0
    morale: int = 0
    initialized: bool = False
    battles: int = 0
    wins: int = 0
    losses: int = 0

    def reset(self, terrain: str, supplies: int, morale: int) -> None:
        """Initialize the world from a validated INIT request."""
        self.terrain = terrain
        self.supplies = supplies
        self.morale = morale
        self.initialized = True
        self.battles = 0
        self.wins = 0
        self.losses = 0

    def to_dict(self) -> Dict[str, Any]:
        """Capture the world counters for a rollback snapshot."""
        return {"terrain": self.terrain, "supplies": self.supplies,
                "morale": self.morale, "initialized": self.initialized,
                "battles": self.battles, "wins": self.wins, "losses": self.losses}


def build_squad(sid: str, unit: str, strength: int, sector: int, stance: str) -> Squad:
    """Create a validated roster entity with zeroed counters."""
    return Squad(sid=sid, unit=unit, strength=strength, sector=sector, stance=stance)


def restore_squad(raw: Dict[str, Any]) -> Squad:
    """Rebuild a squad from a snapshot dictionary."""
    return Squad(sid=raw["id"], unit=raw["type"], strength=raw["strength"],
                 sector=raw["sector"], stance=raw["stance"], wins=raw["wins"],
                 losses=raw["losses"], battles=raw["battles"])
