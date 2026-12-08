"""Indexed unit repository, snapshots and aggregate counters."""

from domain import Unit
from lexer import MAX_UNITS


class Registry:
    """Insertion-ordered unit store with rollback-ready snapshots."""

    def __init__(self):
        self.units = {}
        self.registered = 0
        self.destroyed = 0

    def add(self, unit):
        """Insert a unit; returns False on duplicate id or capacity overflow."""
        if unit.uid in self.units:
            return False
        if len(self.units) >= MAX_UNITS:
            return False
        self.units[unit.uid] = unit
        self.registered += 1
        return True

    def get(self, uid):
        """Look up a unit by identifier, or None when absent."""
        return self.units.get(uid)

    def note_destroyed(self):
        """Increment the destroyed counter once per wrecked unit."""
        self.destroyed += 1

    def ordered(self):
        """All units sorted by ascending identifier."""
        return [self.units[key] for key in sorted(self.units)]

    def live_units(self):
        """Units that are not destroyed."""
        return [u for u in self.ordered() if u.status != "DESTROYED"]

    def snapshot(self):
        """Capture a deep copy of units plus aggregate counters."""
        clones = {}
        for key, unit in self.units.items():
            clones[key] = unit.copy()
        return {"units": clones, "registered": self.registered,
                "destroyed": self.destroyed}

    def restore(self, snap):
        """Restore a previously captured snapshot in place."""
        self.units = {}
        for key, unit in snap["units"].items():
            self.units[key] = unit.copy()
        self.registered = snap["registered"]
        self.destroyed = snap["destroyed"]
