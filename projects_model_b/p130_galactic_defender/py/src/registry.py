"""Indexed repositories for pilots and planetary sectors."""

from __future__ import annotations

from copy import deepcopy

from domain import Pilot, Sector


class Registry:
    """Campaign state with id indexes and cheap aggregate counters."""

    def __init__(self) -> None:
        self.initialized = False
        self.galaxy = ""
        self.pilots: dict[str, Pilot] = {}
        self.sectors: dict[str, Sector] = {}

    def reset(self, galaxy: str) -> None:
        """Install a fresh campaign while retaining the object identity."""
        self.initialized = True
        self.galaxy = galaxy
        self.pilots = {}
        self.sectors = {}

    def add_pilot(self, pilot: Pilot) -> None:
        """Index a validated pilot."""
        self.pilots[pilot.ident] = pilot

    def add_sector(self, sector: Sector) -> None:
        """Index a validated sector."""
        self.sectors[sector.ident] = sector

    def pilot(self, ident: str) -> Pilot | None:
        """Exact lookup by normalized id."""
        return self.pilots.get(ident)

    def sector(self, ident: str) -> Sector | None:
        """Exact lookup by normalized id."""
        return self.sectors.get(ident)

    def counts(self) -> tuple[int, int, int]:
        """Return pilot, active-pilot and sector counts."""
        active = sum(1 for p in self.pilots.values() if p.status == "ACTIVE")
        return len(self.pilots), active, len(self.sectors)

    def snapshot(self) -> dict:
        """Detached state image used by the rollback journal."""
        return {
            "initialized": self.initialized,
            "galaxy": self.galaxy,
            "pilots": deepcopy(self.pilots),
            "sectors": deepcopy(self.sectors),
        }

    def restore(self, state: dict) -> None:
        """Exactly replace state from a previously captured image."""
        self.initialized = state["initialized"]
        self.galaxy = state["galaxy"]
        self.pilots = state["pilots"]
        self.sectors = state["sectors"]
