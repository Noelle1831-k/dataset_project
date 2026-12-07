"""Indexed in-memory repository for culture entities."""
from domain import CultureItem

class Registry:
    """Primary keyed collection with small aggregate helpers."""
    def __init__(self):
        self.items = {}

    def add(self, item):
        """Insert a new entity unless its identifier is taken."""
        if item.id in self.items:
            return False
        self.items[item.id] = item
        return True

    def get(self, item_id):
        """Look up an entity by id."""
        return self.items.get(item_id)

    def remove(self, item_id):
        """Delete and return an entity, or None when absent."""
        return self.items.pop(item_id, None)

    def all_items(self):
        """Return entities in deterministic id order."""
        return [self.items[key] for key in sorted(self.items)]

    def size(self):
        return len(self.items)

    def culture_count(self):
        """Count distinct cultures represented in the catalog."""
        return len({item.culture for item in self.items.values()})

    def snapshot(self):
        """Capture a detached plain-data state image."""
        return {key: item.as_dict() for key, item in self.items.items()}

    def restore(self, image):
        """Replace state from a previously captured image."""
        self.items = {key: CultureItem(value["id"], value["title"], value["medium"],
            value["culture"], value["year"], value["score"]) for key, value in image.items()}
