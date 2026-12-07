"""Stateful campaign operations and combat policy."""

from __future__ import annotations

from domain import (
    ACTIVE,
    CLEARED,
    DOWN,
    apply_counter,
    attack_power,
    counter_damage,
    is_down,
    make_pilot,
    make_sector,
    sector_damage,
)
from journal import JournalLog
from lexer import LexError, parse_id, parse_int, require_keys
from registry import Registry


class OperationEngine:
    """Applies validated commands while preserving one mutable state root."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def _ready(self) -> None:
        if not self.registry.initialized:
            raise LexError("NOT_READY")

    def initialize(self, fields: dict) -> list[str]:
        """Create the one campaign; re-initialization is a guard error."""
        require_keys(fields, {"name"})
        if self.registry.initialized:
            raise LexError("BAD_ARG")
        galaxy = parse_id(fields["name"])
        self.registry.reset(galaxy)
        self.journal.clear()
        return [f"OK INIT galaxy={galaxy} pilots=0 sectors=0"]

    def register(self, fields: dict) -> list[str]:
        """Deploy a pilot after duplicate and class validation."""
        self._ready()
        require_keys(fields, {"pilot", "ship"})
        ident = parse_id(fields["pilot"])
        ship = parse_int(fields["ship"], 1, 5)
        if self.registry.pilot(ident) is not None:
            raise LexError("DUPLICATE")
        self.journal.record(self.registry)
        pilot = make_pilot(ident, ship)
        self.registry.add_pilot(pilot)
        return [f"OK REGISTER pilot={ident} ship={ship} hull={pilot.hull}"]

    def scan(self, fields: dict) -> list[str]:
        """Register an open planetary sector and its hostile strength."""
        self._ready()
        require_keys(fields, {"sector", "threat"})
        ident = parse_id(fields["sector"])
        threat = parse_int(fields["threat"], 0, 300)
        if self.registry.sector(ident) is not None:
            raise LexError("DUPLICATE")
        self.journal.record(self.registry)
        sector = make_sector(ident, threat)
        self.registry.add_sector(sector)
        return [
            f"OK SCAN sector={ident} threat={threat} "
            f"integrity={sector.integrity} reward={sector.reward}"
        ]

    def engage(self, fields: dict) -> list[str]:
        """Resolve one integer-only round of combat."""
        self._ready()
        require_keys(fields, {"pilot", "sector", "weapon"})
        pilot_id = parse_id(fields["pilot"])
        sector_id = parse_id(fields["sector"])
        weapon = parse_int(fields["weapon"], 1, 3)
        pilot = self.registry.pilot(pilot_id)
        sector = self.registry.sector(sector_id)
        if pilot is None or sector is None:
            raise LexError("NOT_FOUND")
        if is_down(pilot):
            raise LexError("PILOT_DOWN")
        if sector.status == CLEARED:
            raise LexError("SECTOR_CLEARED")
        self.journal.record(self.registry)
        damage = sector_damage(attack_power(pilot.ship, weapon), sector.threat)
        retaliation = counter_damage(sector.threat, pilot.ship)
        sector.integrity = max(0, sector.integrity - damage)
        sector.visits += 1
        sector.damage += damage
        pilot.shots += 1
        pilot.score += damage
        if sector.integrity == 0:
            sector.status = CLEARED
            pilot.kills += 1
            pilot.score += sector.reward
        apply_counter(pilot, retaliation)
        return [
            f"OK ENGAGE pilot={pilot_id} sector={sector_id} damage={damage} "
            f"retaliation={retaliation} hull={pilot.hull} "
            f"pilot_status={pilot.status} sector_integrity={sector.integrity} "
            f"sector_status={sector.status} score={pilot.score} kills={pilot.kills}"
        ]
