"""Indexed in-memory repository for ninja entities."""


class Registry:
    """Dictionary-backed roster with explicit mutation helpers."""

    def __init__(self):
        self.items = {}

    def add(self, ninja):
        """Insert a new entity, rejecting duplicate identifiers."""
        if ninja.ident in self.items:
            return False
        self.items[ninja.ident] = ninja
        return True

    def get(self, ident):
        """Look up an entity or return None."""
        return self.items.get(ident)

    def put(self, ninja):
        """Insert or replace an entity during rollback replay."""
        self.items[ninja.ident] = ninja

    def remove(self, ident):
        """Delete an entity if present."""
        return self.items.pop(ident, None)

    def all(self):
        """Return a stable snapshot of current entities by id."""
        return [self.items[key] for key in sorted(self.items)]

    def counts(self):
        """Count active and down ninjas."""
        active = 0
        for ninja in self.items.values():
            if ninja.status == "ACTIVE":
                active += 1
        return active, len(self.items) - active

    def __len__(self):
        return len(self.items)
