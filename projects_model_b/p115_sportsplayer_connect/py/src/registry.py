"""Indexed athlete repository and aggregate counters."""

from domain import Athlete


class AthleteRegistry:
    """Primary key index with deterministic snapshot/restore support."""

    def __init__(self):
        self.items = {}

    def add(self, athlete):
        """Insert a new athlete, rejecting duplicate primary keys."""
        if athlete.id in self.items:
            return "EXISTS"
        self.items[athlete.id] = athlete
        return None

    def get(self, aid):
        """Lookup by numeric id, returning None when absent."""
        return self.items.get(aid)

    def remove(self, aid):
        """Remove an existing athlete and report whether it existed."""
        if aid not in self.items:
            return False
        del self.items[aid]
        return True

    def all(self):
        """Return athletes ordered by id for stable iteration."""
        return [self.items[key] for key in sorted(self.items)]

    def count(self):
        """Number of registered athletes."""
        return len(self.items)

    def total_matches(self):
        """Aggregate match count across the repository."""
        total = 0
        for athlete in self.items.values():
            total += athlete.matches
        return total

    def sports_count(self):
        """Count distinct represented sports."""
        seen = {}
        for athlete in self.items.values():
            seen[athlete.sport] = True
        return len(seen)

    def snapshot(self):
        """Deep copy state before a mutation is journaled."""
        state = {}
        for key, athlete in self.items.items():
            state[key] = athlete.copy()
        return state

    def restore(self, state):
        """Replace live state with a previously captured snapshot."""
        self.items = state
        return None
