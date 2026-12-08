"""Indexed target repository with aggregate counters."""

import copy

MAX_TARGETS = 128


class Repository:
    """Dictionary-backed target store keyed by compact mission identifier."""

    def __init__(self):
        self.items = {}
        self.added = 0
        self.eliminated = 0

    def reset(self):
        """Clear all entities and counters."""
        self.items = {}
        self.added = 0
        self.eliminated = 0

    def add(self, target):
        """Insert a target, rejecting duplicates and capacity overflow."""
        if target.ident in self.items:
            raise ValueError("DUPLICATE")
        if len(self.items) >= MAX_TARGETS:
            raise ValueError("FULL")
        self.items[target.ident] = target
        self.added += 1

    def find(self, ident):
        """Lookup without raising so callers can choose their error policy."""
        return self.items.get(ident)

    def require(self, ident):
        """Lookup a target or raise the canonical not-found code."""
        target = self.find(ident)
        if target is None:
            raise ValueError("NOT_FOUND")
        return target

    def active_count(self):
        """Count targets still available for engagement."""
        return sum(1 for target in self.items.values() if target.status == 0)

    def total(self):
        """Return the number of registered targets."""
        return len(self.items)

    def snapshot(self):
        """Return an independent copy for rollback storage."""
        return copy.deepcopy(self.items)

    def restore(self, items, added, eliminated):
        """Replace repository contents from a journal snapshot."""
        self.items = items
        self.added = added
        self.eliminated = eliminated
