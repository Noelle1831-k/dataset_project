"""Indexed asset repository and aggregate counters."""

from domain import ArtElement, MIN_WEIGHT, MAX_WEIGHT


class Repository:
    """Dictionary-backed store with a maintained weight total."""

    def __init__(self):
        self._items = {}
        self._total_weight = 0

    def add(self, element):
        """Insert a new element, returning False for a duplicate id."""
        if element.ident in self._items:
            return False
        self._items[element.ident] = element
        self._total_weight += element.weight
        return True

    def get(self, ident):
        """Look up an element by id."""
        return self._items.get(ident)

    def replace(self, element):
        """Replace an existing entity and adjust aggregate counters."""
        previous = self._items.get(element.ident)
        if previous is None:
            return False
        self._total_weight += element.weight - previous.weight
        self._items[element.ident] = element
        return True

    def remove(self, ident):
        """Delete an element and subtract its weight."""
        previous = self._items.pop(ident, None)
        if previous is None:
            return False
        self._total_weight -= previous.weight
        return True

    def items(self):
        """Return all entities in deterministic id order."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture a deep-enough value snapshot for journal replay."""
        return {key: value.clone() for key, value in self._items.items()}

    def restore(self, snapshot):
        """Replace current state from a journal snapshot."""
        self._items = {key: value.clone() for key, value in snapshot.items()}
        self._total_weight = sum(value.weight for value in self._items.values())

    def count(self):
        """Number of indexed elements."""
        return len(self._items)

    def total_weight(self):
        """Sum of all element weights."""
        return self._total_weight

    def bounded_weight(self, value):
        """Normalize a weight without clamping surprises."""
        return max(MIN_WEIGHT, min(MAX_WEIGHT, value))
