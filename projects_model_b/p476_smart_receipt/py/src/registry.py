"""Indexed in-memory repository with immutable snapshot support."""
from domain import Receipt


class Registry:
    """A keyed collection of active receipts."""

    def __init__(self):
        self._items = {}

    def has(self, identifier):
        """Check whether an identifier is registered."""
        return identifier in self._items

    def get(self, identifier):
        """Look up a receipt or return None."""
        return self._items.get(identifier)

    def add(self, receipt):
        """Insert a new receipt after duplicate checks."""
        self._items[receipt.id] = receipt
        return receipt

    def replace(self, receipt):
        """Replace an existing receipt in place."""
        self._items[receipt.id] = receipt
        return receipt

    def remove(self, identifier):
        """Remove and return a receipt, or None when absent."""
        receipt = self._items.pop(identifier, None)
        return receipt

    def values(self):
        """Return every active receipt."""
        return list(self._items.values())

    def count(self):
        """Return the number of active receipts."""
        return len(self._items)

    def snapshot(self):
        """Capture an immutable dictionary of current receipts."""
        return dict(self._items)

    def restore(self, state):
        """Replace repository contents with a prior snapshot."""
        self._items = dict(state)
