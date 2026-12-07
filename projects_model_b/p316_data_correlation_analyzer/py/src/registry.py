"""Indexed observation repository with deterministic ordering helpers."""
from lexer import LexError
from domain import MAX_OBS


class Repository:
    """Primary keyed store; every traversal is ordered by identifier."""

    def __init__(self):
        self._rows = {}

    def count(self):
        """Number of currently registered observations."""
        return len(self._rows)

    def contains(self, oid):
        """Membership probe used by guard clauses before mutation."""
        return oid in self._rows

    def require(self, oid):
        """Fetch a row or raise NO_ID for the caller's guard."""
        row = self._rows.get(oid)
        if row is None:
            raise LexError("NO_ID", oid)
        return row

    def add(self, observation):
        """Insert a new row, enforcing the identifier and capacity invariants."""
        if observation.oid in self._rows:
            raise LexError("DUP_ID", observation.oid)
        if len(self._rows) >= MAX_OBS:
            raise LexError("CAP", "observations")
        self._rows[observation.oid] = observation
        return observation

    def remove(self, oid):
        """Delete a row or raise NO_ID."""
        self.require(oid)
        del self._rows[oid]
        return oid

    def patch(self, oid, changes):
        """Apply a validated patch and return how many columns actually moved."""
        row = self.require(oid)
        changed = 0
        for var, value in changes.items():
            if var not in row.values or row.values[var] != value:
                changed += 1
            row.values[var] = value
        return changed

    def sorted_ids(self):
        """Identifier order used by every scan so output is reproducible."""
        return sorted(self._rows.keys())

    def rows(self):
        """Observations in identifier order."""
        return [self._rows[oid] for oid in self.sorted_ids()]

    def variables(self):
        """Union of column names across all rows, sorted ascending."""
        names = set()
        for row in self._rows.values():
            names.update(row.values.keys())
        return sorted(names)

    def snapshot(self):
        """Deep copy of the store suitable for journal replay."""
        return {oid: dict(row.values) for oid, row in self._rows.items()}

    def restore(self, snapshot):
        """Replace the store with a previously journaled snapshot."""
        from domain import Observation

        self._rows = {
            oid: Observation(oid=oid, values=dict(values))
            for oid, values in snapshot.items()
        }
