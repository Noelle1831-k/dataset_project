"""Indexed in-memory color repository and aggregate counters."""
from typing import Dict, List, Tuple

from domain import ROLES, Color


class Repository:
    """Dictionary-backed entity store with cheap snapshots and role counts."""

    def __init__(self) -> None:
        self._items: Dict[str, Color] = {}

    def has(self, ident: str) -> bool:
        """Return whether an identifier is currently registered."""
        return ident in self._items

    def get(self, ident: str) -> Color:
        """Fetch a live entity; callers must check existence first."""
        return self._items[ident]

    def add(self, color: Color) -> bool:
        """Insert a new entity without overwriting an existing one."""
        if color.ident in self._items:
            return False
        self._items[color.ident] = color
        return True

    def replace(self, color: Color) -> bool:
        """Replace an existing entity, preserving its identifier key."""
        if color.ident not in self._items:
            return False
        self._items[color.ident] = color
        return True

    def remove(self, ident: str) -> bool:
        """Delete an entity and report whether it was present."""
        if ident not in self._items:
            return False
        del self._items[ident]
        return True

    def count(self) -> int:
        """Number of registered colors."""
        return len(self._items)

    def ids(self) -> List[str]:
        """Identifiers in deterministic lexical order."""
        return sorted(self._items.keys())

    def values(self) -> List[Color]:
        """All entities sorted by identifier for stable reporting."""
        return [self._items[key] for key in sorted(self._items.keys())]

    def role_counts(self) -> Dict[str, int]:
        """Exact count for every one of the five fixed roles."""
        totals = {role: 0 for role in ROLES}
        for color in self._items.values():
            totals[color.role] += 1
        return totals

    def snapshot(self) -> Tuple[Color, ...]:
        """Capture immutable entity references for journal replay."""
        return tuple(self._items[key] for key in sorted(self._items.keys()))

    def restore(self, snapshot: Tuple[Color, ...]) -> None:
        """Replace current state with a previously captured snapshot."""
        self._items = {color.ident: color for color in snapshot}
