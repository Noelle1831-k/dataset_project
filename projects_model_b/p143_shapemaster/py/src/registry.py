"""Indexed shape repository and aggregate queries."""
from lexer import LexError


class Registry:
    """Dictionary-backed entity store with explicit duplicate detection."""

    def __init__(self):
        self._items = {}
        self.total_defined = 0
        self.total_removed = 0

    def count(self):
        """Number of shapes currently present."""
        return len(self._items)

    def get(self, ident):
        """Look up a shape or return None."""
        return self._items.get(ident)

    def add(self, shape):
        """Insert a shape, rejecting duplicate identifiers."""
        if shape.id in self._items:
            raise LexError("DUP_ID")
        self._items[shape.id] = shape
        self.total_defined += 1

    def replace(self, shape):
        """Replace an existing value after its owner has validated it."""
        if shape.id not in self._items:
            raise LexError("NOT_FOUND")
        self._items[shape.id] = shape

    def remove(self, ident):
        """Delete and return a shape."""
        shape = self._items.pop(ident, None)
        if shape is None:
            raise LexError("NOT_FOUND")
        self.total_removed += 1
        return shape

    def shapes(self):
        """Return a stable list of current shapes."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Clone the entire store for a revision entry."""
        return [self._items[key].clone() for key in sorted(self._items)]

    def restore(self, snapshot):
        """Atomically replace the store from a cloned snapshot."""
        self._items = {}
        for shape in snapshot:
            self._items[shape.id] = shape.clone()

    def layer_max(self):
        """Highest occupied layer, or zero for an empty composition."""
        if not self._items:
            return 0
        return max(shape.layer for shape in self._items.values())
