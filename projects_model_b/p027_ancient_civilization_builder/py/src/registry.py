"""Indexed structure repository with lookup and aggregate helpers."""

from domain import DomainError


class Registry:
    """Ordered-by-id repository of civilization structures."""

    def __init__(self):
        self.items = {}

    def add(self, st):
        """Insert a structure entity keyed by its id."""
        self.items[st["id"]] = st

    def has(self, sid):
        """Return True when the identifier is already occupied."""
        return sid in self.items

    def get(self, sid):
        """Fetch a structure or raise a NOT_FOUND domain error."""
        if sid not in self.items:
            raise DomainError("NOT_FOUND", sid)
        return self.items[sid]

    def remove(self, sid):
        """Delete a structure, reporting a missing id as NOT_FOUND."""
        if sid not in self.items:
            raise DomainError("NOT_FOUND", sid)
        del self.items[sid]

    def ids(self):
        """Deterministic ascending identifier order."""
        return sorted(self.items)

    def all(self):
        """Materialize structures in ascending id order."""
        return [self.items[sid] for sid in self.ids()]

    def count(self):
        """Number of live structures."""
        return len(self.items)

    def levels(self, stype):
        """Sum of levels for one structure type."""
        total = 0
        for st in self.items.values():
            if st["type"] == stype:
                total += st["level"]
        return total

    def type_count(self, stype):
        """Number of structures matching a type."""
        total = 0
        for st in self.items.values():
            if st["type"] == stype:
                total += 1
        return total

    def replace(self, items):
        """Rebuild the repository from a rollback snapshot."""
        self.items = {}
        for st in items:
            self.items[st["id"]] = st
