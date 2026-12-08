"""Indexed enemy repository with ordered lookup helpers."""


class Registry:
    """Dense id-keyed store; iteration is always id-ascending."""

    def __init__(self):
        self._items = {}

    def reset(self, enemies):
        """Replace the store with a freshly seeded wave."""
        self._items = {}
        for enemy in enemies:
            self._items[enemy["id"]] = enemy

    def load(self, items):
        """Replace the store from a rollback snapshot."""
        self._items = {}
        for enemy in items:
            self._items[enemy["id"]] = enemy

    def add(self, enemy):
        """Insert or overwrite one enemy record."""
        self._items[enemy["id"]] = enemy

    def get(self, eid):
        """Lookup by numeric id, returning None when absent."""
        return self._items.get(eid)

    def items(self):
        """All records in ascending id order."""
        return [self._items[key] for key in sorted(self._items)]

    def alive(self):
        """Records whose alive flag is still set."""
        return [enemy for enemy in self.items() if enemy["alive"]]

    def alive_count(self):
        """Number of enemies still standing."""
        return sum(1 for enemy in self.items() if enemy["alive"])

    def size(self):
        """Total records currently registered."""
        return len(self._items)
