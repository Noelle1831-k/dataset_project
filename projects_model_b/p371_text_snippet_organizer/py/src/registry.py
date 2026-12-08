"""Indexed in-memory snippet repository and sequence allocation."""

from domain import MAX_RECORDS
from lexer import CommandError


class Registry:
    """Dictionary-backed catalog with stable insertion sequence numbers."""

    def __init__(self):
        self.items = {}
        self.last_seq = 0

    def next_seq(self):
        """Allocate a monotonic creation sequence."""
        self.last_seq += 1
        return self.last_seq

    def __len__(self):
        return len(self.items)

    def exists(self, ident):
        """Return whether an id is currently present."""
        return ident in self.items

    def get(self, ident):
        """Look up a live record or raise the canonical missing-id error."""
        if ident not in self.items:
            raise CommandError("NOT_FOUND")
        return self.items[ident]

    def add(self, item):
        """Insert a fresh record, guarding duplicate ids and capacity."""
        if item.id in self.items:
            raise CommandError("EXISTS")
        if len(self.items) >= MAX_RECORDS:
            raise CommandError("FULL")
        self.items[item.id] = item

    def replace(self, item):
        """Replace an existing record after an update."""
        if item.id not in self.items:
            raise CommandError("NOT_FOUND")
        self.items[item.id] = item

    def remove(self, ident):
        """Delete a record and return the removed object."""
        if ident not in self.items:
            raise CommandError("NOT_FOUND")
        return self.items.pop(ident)

    def restore(self, item):
        """Reinsert a rolled-back snapshot without consuming a new id slot."""
        if len(self.items) >= MAX_RECORDS and item.id not in self.items:
            raise CommandError("FULL")
        self.items[item.id] = item

    def all_items(self):
        """Return live entries in creation order for deterministic scans."""
        return sorted(self.items.values(), key=lambda item: item.seq)

    def counts(self):
        """Expose the current catalog size as an aggregate counter."""
        return len(self.items)
