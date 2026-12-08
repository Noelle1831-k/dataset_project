"""Indexed unit repository with aggregate side counters."""
from domain import SIDES


class Registry:
    """Dictionary-backed repository; every read is deterministically ordered."""

    def __init__(self):
        self._units = {}

    def clear(self):
        """Remove every participant."""
        self._units.clear()

    def add(self, unit):
        """Insert a unit and report duplicate identifiers."""
        if unit.uid in self._units:
            return False
        self._units[unit.uid] = unit
        return True

    def get(self, uid):
        """Look up one unit or return None."""
        return self._units.get(uid)

    def remove(self, uid):
        """Remove a unit if present."""
        return self._units.pop(uid, None) is not None

    def units(self, side=None):
        """Return units sorted by identifier, optionally filtered by side."""
        rows = [u for u in self._units.values() if side is None or u.side == side]
        return sorted(rows, key=lambda unit: unit.uid)

    def snapshot(self):
        """Clone the repository into a journal-safe mapping."""
        return {uid: unit.clone() for uid, unit in self._units.items()}

    def restore(self, saved):
        """Replace current contents with a prior snapshot."""
        self._units = {uid: unit.clone() for uid, unit in saved.items()}

    def count(self, side=None, active=False):
        """Count all or living units for a side."""
        rows = self.units(side)
        if active:
            return sum(1 for unit in rows if not unit.down)
        return len(rows)

    def active_by_side(self):
        """Return living counts for both teams."""
        return {side: sum(1 for unit in self.units(side) if not unit.down) for side in SIDES}
