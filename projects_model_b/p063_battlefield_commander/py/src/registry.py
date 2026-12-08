"""Indexed squad repository and aggregate lookup helpers."""

from typing import Dict, List, Optional

from domain import Squad, restore_squad


class Registry:
    """Owns the live squad map and provides deterministic indexed lookup."""

    def __init__(self) -> None:
        self.squads: Dict[str, Squad] = {}

    def clear(self) -> None:
        """Drop every roster entry."""
        self.squads = {}

    def add(self, squad: Squad) -> bool:
        """Insert a new squad unless its identifier already exists."""
        if squad.sid in self.squads:
            return False
        self.squads[squad.sid] = squad
        return True

    def get(self, sid: str) -> Optional[Squad]:
        """Look up one squad by identifier."""
        return self.squads.get(sid)

    def remove(self, sid: str) -> bool:
        """Delete a squad if present."""
        if sid not in self.squads:
            return False
        del self.squads[sid]
        return True

    def total(self) -> int:
        """Count live roster entries."""
        return len(self.squads)

    def in_sector(self, sector: int) -> List[Squad]:
        """Return sector occupants in ascending identifier order."""
        found = [s for s in self.squads.values() if s.sector == sector]
        return sorted(found, key=lambda s: s.sid)

    def sector_count(self) -> int:
        """Count distinct occupied sectors."""
        return len({s.sector for s in self.squads.values()})


    def snapshot(self) -> Dict[str, dict]:
        """Freeze every squad into plain dictionaries for journal storage."""
        return {sid: squad.to_dict() for sid, squad in self.squads.items()}

    def restore(self, raw: Dict[str, dict]) -> None:
        """Replace the roster with a frozen snapshot."""
        self.squads = {sid: restore_squad(fields) for sid, fields in raw.items()}
