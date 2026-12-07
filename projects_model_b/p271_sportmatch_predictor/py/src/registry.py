"""Indexed, insertion-ordered repository of match entities with aggregate counters."""
from domain import STATUS_PENDING, STATUS_PREDICTED, STATUS_RESOLVED, clone


class Registry:
    """Holds every live match and answers lookups by id in constant time."""

    def __init__(self):
        self.items = []
        self.index = {}

    def add(self, match):
        """Insert a new entity; returns False when the id is already taken."""
        if match.mid in self.index:
            return False
        self.index[match.mid] = len(self.items)
        self.items.append(match)
        return True

    def get(self, mid):
        """Lookup helper returning the live entity or None."""
        slot = self.index.get(mid)
        if slot is None:
            return None
        return self.items[slot]

    def count(self):
        """Number of registered fixtures."""
        return len(self.items)

    def all_matches(self):
        """Read-only view over insertion order."""
        return list(self.items)

    def counts(self):
        """Aggregate counters keyed by lifecycle status."""
        summary = {STATUS_PENDING: 0, STATUS_PREDICTED: 0, STATUS_RESOLVED: 0}
        for match in self.items:
            summary[match.status] += 1
        return summary

    def sports(self):
        """Distinct sports currently present, in ascending order."""
        present = set()
        for match in self.items:
            present.add(match.sport)
        return sorted(present)

    def snapshot(self):
        """Detached deep copy of the whole repository."""
        frozen = Registry()
        for match in self.items:
            frozen.add(clone(match))
        return frozen

    def restore(self, frozen):
        """Replace live state from a snapshot without aliasing it."""
        self.items = []
        self.index = {}
        for match in frozen.items:
            self.add(clone(match))
        return self.count()
