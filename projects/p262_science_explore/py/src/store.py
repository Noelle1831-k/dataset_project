"""In-memory experiment records and their deterministic lookup table."""


class Item:
    """A single virtual experiment."""

    __slots__ = ("id", "field", "cost", "quality", "runs", "last")

    def __init__(self, ident, field, cost, quality, runs=0, last=0):
        self.id = ident
        self.field = field
        self.cost = cost
        self.quality = quality
        self.runs = runs
        self.last = last


class Store:
    """Collection plus the mutation journal used by UNDO."""

    def __init__(self):
        self.items = {}
        self.history = []

    def get(self, ident):
        """Find an experiment without raising on unknown identifiers."""
        return self.items.get(ident)

    def add(self, item):
        """Insert a new experiment after duplicate checks."""
        if item.id in self.items:
            return False
        self.items[item.id] = item
        return True

    def remove(self, ident):
        """Remove an experiment and report whether it existed."""
        if ident not in self.items:
            return False
        del self.items[ident]
        return True

