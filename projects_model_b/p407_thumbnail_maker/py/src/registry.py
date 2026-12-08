"""Indexed in-memory repository for thumbnail entities."""

from domain import clone_entity

MAX_ENTITIES = 256


class Registry:
    """A compact ID-indexed project store with aggregate counters."""

    def __init__(self):
        self._items = {}

    def count(self):
        """Return the number of live projects."""
        return len(self._items)

    def ready_count(self):
        """Count projects that have render statistics."""
        return sum(1 for item in self._items.values() if item.state == "READY")

    def get(self, ident):
        """Look up a project by normalized identifier."""
        return self._items.get(ident)

    def has(self, ident):
        """Return whether an identifier is currently registered."""
        return ident in self._items

    def add(self, entity):
        """Insert a new project, rejecting duplicates and overflow."""
        if entity.ident in self._items or len(self._items) >= MAX_ENTITIES:
            return False
        self._items[entity.ident] = entity
        return True

    def remove(self, ident):
        """Delete a project, returning it when present."""
        return self._items.pop(ident, None)

    def ordered(self):
        """Return projects sorted by ascending identifier."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture a deep-copy snapshot for journal rollback."""
        return [clone_entity(item) for item in self.ordered()]

    def restore(self, snapshot):
        """Replace the repository contents from a snapshot."""
        self._items = {item.ident: clone_entity(item) for item in snapshot}
