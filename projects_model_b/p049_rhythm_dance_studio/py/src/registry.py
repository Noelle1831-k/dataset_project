"""Indexed entity repository keyed by class id, with snapshot helpers."""


class Registry:
    """Hash indexed store of DanceClass entities."""

    def __init__(self):
        self.items = {}

    def count(self):
        return len(self.items)

    def contains(self, cid):
        return cid in self.items

    def get(self, cid):
        return self.items.get(cid)

    def insert(self, item):
        """Insert a new entity, refusing duplicate identifiers."""
        if item.cid in self.items:
            return False
        self.items[item.cid] = item
        return True

    def remove(self, cid):
        """Drop an entity and return it, or None when absent."""
        if cid not in self.items:
            return None
        return self.items.pop(cid)

    def ordered(self):
        """Stable id-sorted view used by deterministic scans."""
        return [self.items[key] for key in sorted(self.items.keys())]

    def snapshot(self):
        """Deep copy of the whole store for the journal."""
        return {key: value.clone() for key, value in self.items.items()}

    def restore(self, snap):
        """Replace the store from a detached snapshot."""
        self.items = {key: value.clone() for key, value in snap.items()}
