"""Indexed entity repository with aggregate byte counters."""

from domain import MAX_ENTITIES, Entity
from lexer import ParseError


class Registry:
    """Identifier-indexed store that keeps count and total bytes in sync."""

    def __init__(self):
        self.items = {}
        self.total = 0
        self.seq = 0

    def count(self):
        return len(self.items)

    def get(self, ident):
        """Look up an entity or return None."""
        return self.items.get(ident)

    def require(self, ident):
        """Look up an entity or raise NOT_FOUND."""
        ent = self.items.get(ident)
        if ent is None:
            raise ParseError("NOT_FOUND", "unknown id " + ident)
        return ent

    def add(self, ent):
        if ent.ident in self.items:
            raise ParseError("EXISTS", "duplicate id " + ent.ident)
        if len(self.items) >= MAX_ENTITIES:
            raise ParseError("LIMIT", "registry is full")
        self.items[ent.ident] = ent.clone()
        self.total += ent.nbytes
        self.seq += 1

    def replace(self, ent):
        old = self.require(ent.ident)
        self.total = self.total - old.nbytes + ent.nbytes
        self.items[ent.ident] = ent.clone()
        self.seq += 1

    def remove(self, ident):
        ent = self.require(ident)
        self.total -= ent.nbytes
        del self.items[ident]
        self.seq += 1
        return ent

    def snapshot(self):
        """Detached copy of every entity for the mutation journal."""
        return [self.items[key].clone() for key in self.items]

    def restore(self, snapshot):
        """Replace all contents from a snapshot and rebuild counters."""
        self.items = {}
        total = 0
        for ent in snapshot:
            self.items[ent.ident] = ent.clone()
            total += ent.nbytes
        self.total = total
        self.seq += 1

    def sorted_entities(self):
        """Entities in ascending id order for stable traversal."""
        return [self.items[key] for key in sorted(self.items)]
