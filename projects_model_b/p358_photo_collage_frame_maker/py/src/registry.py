"""Indexed repository for collage photos and aggregate counters."""
import copy
from domain import MAX_ITEMS


class Registry:
    """Insertion-aware id repository with deterministic ordered views."""

    def __init__(self):
        self.items = {}

    def find(self, photo_id):
        """Look up one entity by its exact identifier."""
        return self.items.get(photo_id)

    def add(self, photo):
        """Insert a new entity, rejecting duplicate ids."""
        if len(self.items) >= MAX_ITEMS or photo.id in self.items:
            return False
        self.items[photo.id] = photo
        return True

    def remove(self, photo_id):
        """Delete an entity and return whether it existed."""
        if photo_id not in self.items:
            return False
        del self.items[photo_id]
        return True

    def count(self):
        return len(self.items)

    def placed_count(self):
        return sum(1 for photo in self.items.values() if photo.placed)

    def ordered(self):
        """Return all entities sorted by id for stable rendering."""
        return [self.items[key] for key in sorted(self.items)]

    def clone(self):
        """Create an independent snapshot including mutable entities."""
        replica = Registry()
        replica.items = copy.deepcopy(self.items)
        return replica
