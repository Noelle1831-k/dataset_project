"""Indexed product repository with aggregate counters."""
from domain import Product
from lexer import LexError


class Registry:
    """Primary-key product store; callers own policy and history."""

    def __init__(self):
        self._items = {}

    def snapshot(self):
        """Return a shallow immutable-state copy for journaling."""
        return dict(self._items)

    def restore(self, state):
        """Replace all contents from a previously captured snapshot."""
        self._items = dict(state)

    def add(self, product):
        """Insert a new product or raise EXISTS."""
        if product.pid in self._items:
            raise LexError("EXISTS", "duplicate product")
        self._items[product.pid] = product

    def put(self, product):
        """Replace an existing product, preserving insertion-independent lookup."""
        self._items[product.pid] = product

    def remove(self, pid):
        """Delete by id after an existence check."""
        if pid not in self._items:
            raise LexError("NOT_FOUND", "unknown product")
        del self._items[pid]

    def get(self, pid):
        """Lookup one product or None."""
        return self._items.get(pid)

    def all(self):
        """Return products in stable id order for deterministic consumers."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def in_stock_count(self):
        return sum(1 for item in self._items.values() if item.stock > 0)

    def total_inventory_value(self):
        return sum(item.price * item.stock for item in self._items.values())
