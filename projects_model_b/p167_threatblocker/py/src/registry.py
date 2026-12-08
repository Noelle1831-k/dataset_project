"""Insertion-ordered signal repository and aggregate counters."""
from domain import from_snapshot


class Registry:
    """Map of signal id to Entity that also preserves arrival order."""

    def __init__(self):
        self.rows = {}
        self.order = []
        self.total_registered = 0
        self.total_updates = 0
        self.total_auto_blocks = 0

    def has(self, ident):
        """True when the identifier is already indexed."""
        return ident in self.rows

    def get(self, ident):
        """Return the entity or None."""
        return self.rows.get(ident)

    def add(self, entity):
        """Index a brand new entity and bump counters."""
        self.rows[entity.ident] = entity
        self.order.append(entity.ident)
        self.total_registered += 1

    def size(self):
        """Number of live entities."""
        return len(self.order)

    def entities(self):
        """Entities in arrival order."""
        return [self.rows[ident] for ident in self.order]

    def snapshot(self):
        """Copy the whole state as flat tuples."""
        return [self.rows[ident].snapshot() for ident in self.order]

    def restore(self, rows):
        """Replace all state with a previously recorded snapshot."""
        self.rows = {}
        self.order = []
        for row in rows:
            entity = from_snapshot(row)
            self.rows[entity.ident] = entity
            self.order.append(entity.ident)

    def note_auto_block(self):
        """Count one automatic containment action."""
        self.total_auto_blocks += 1
