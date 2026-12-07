"""Indexed experiment repository and aggregate counters."""

import copy


class Registry:
    """Dictionary-backed repository preserving deterministic insertion order."""

    def __init__(self):
        self._items = {}

    def contains(self, ident):
        """Return whether an identifier is present."""
        return ident in self._items

    def add(self, reaction):
        """Insert a new experiment after duplicate checks."""
        if reaction.ident in self._items:
            return False
        self._items[reaction.ident] = reaction
        return True

    def get(self, ident):
        """Look up an experiment or return None."""
        return self._items.get(ident)

    def remove(self, ident):
        """Delete an experiment and return it, or None."""
        return self._items.pop(ident, None)

    def all(self):
        """Return active experiments in insertion order."""
        return list(self._items.values())

    def count(self):
        """Number of active experiments."""
        return len(self._items)

    def total_runs(self):
        """Sum of accumulated simulation cycles."""
        total = 0
        for item in self._items.values():
            total += item.runs
        return total

    def clone(self):
        """Deep copy for journal snapshots."""
        return copy.deepcopy(self._items)

    def restore(self, state):
        """Replace all state from a journal snapshot."""
        self._items = copy.deepcopy(state)
