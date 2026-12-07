"""Indexed in-memory catalog repository."""
from lexer import ParseError
from domain import KINDS

CAPACITY = 128


class Repository:
    """A dictionary-backed celestial object store."""

    def __init__(self):
        self._items = {}

    def contains(self, ident):
        """Return whether an identifier is present."""
        return ident in self._items

    def get(self, ident):
        """Return a record or raise NOT_FOUND."""
        obj = self._items.get(ident)
        if obj is None:
            raise ParseError("NOT_FOUND")
        return obj

    def add(self, obj):
        """Insert a new, unique record."""
        if obj.id in self._items:
            raise ParseError("EXISTS")
        if len(self._items) >= CAPACITY:
            raise ParseError("CAPACITY")
        self._items[obj.id] = obj

    def replace(self, obj):
        """Replace an existing record."""
        if obj.id not in self._items:
            raise ParseError("NOT_FOUND")
        self._items[obj.id] = obj

    def remove(self, ident):
        """Delete an existing record."""
        self.get(ident)
        del self._items[ident]

    def items(self):
        """Return records in stable id order."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Clone the mapping for journal storage."""
        return dict(self._items)

    def restore(self, snapshot):
        """Replace all records with a journal snapshot."""
        self._items = dict(snapshot)

    def count(self):
        """Number of catalog records."""
        return len(self._items)

    def kind_counts(self):
        """Aggregate counts for every domain kind."""
        totals = {kind: 0 for kind in KINDS}
        for obj in self._items.values():
            totals[obj.kind] += 1
        return totals
