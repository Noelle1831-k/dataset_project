"""Indexed aircraft repository and aggregate counters."""
from domain import clone_unit


class Repository:
    """Dictionary-backed unit store with atomic snapshot support."""

    def __init__(self):
        self.units = {}
        self.operations = 0
        self.sorties = 0
        self.rollbacks = 0

    def add(self, unit):
        """Insert a new unit, rejecting duplicate identifiers."""
        if unit.ident in self.units:
            return False
        self.units[unit.ident] = unit
        return True

    def get(self, ident):
        """Find a unit by canonical identifier or return None."""
        return self.units.get(ident)

    def ordered(self):
        """Return units in stable identifier order."""
        return [self.units[key] for key in sorted(self.units)]

    def counts(self):
        """Return total and per-status unit counts."""
        result = {"ACTIVE": 0, "DAMAGED": 0, "DOWN": 0}
        for unit in self.units.values():
            result[unit.status] += 1
        return result

    def total_score(self):
        """Sum all current aircraft scores."""
        total = 0
        for unit in self.units.values():
            total += unit.score
        return total

    def snapshot(self):
        """Capture units and counters as an independent journal state."""
        return {
            "units": {key: clone_unit(val) for key, val in self.units.items()},
            "operations": self.operations,
            "sorties": self.sorties,
            "rollbacks": self.rollbacks,
        }

    def restore(self, state):
        """Replace current state from a snapshot."""
        self.units = {key: clone_unit(val) for key, val in state["units"].items()}
        self.operations = state["operations"]
        self.sorties = state["sorties"]
        self.rollbacks = state["rollbacks"]

    def bump(self):
        """Record one successful state-changing operation."""
        self.operations += 1
