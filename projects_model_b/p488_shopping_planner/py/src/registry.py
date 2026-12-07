"""Indexed in-memory repository for immutable shopping items."""

from lexer import LexError


class Registry:
    """A small item table with stable size and aggregate helpers."""
    def __init__(self):
        self._rows = {}

    def has(self, item_id):
        return item_id in self._rows

    def add(self, item):
        if item.id in self._rows:
            raise LexError("DUP")
        self._rows[item.id] = item

    def get(self, item_id):
        item = self._rows.get(item_id)
        if item is None:
            raise LexError("NOT_FOUND")
        return item

    def put(self, item):
        if item.id not in self._rows:
            raise LexError("NOT_FOUND")
        self._rows[item.id] = item

    def remove(self, item_id):
        if item_id not in self._rows:
            raise LexError("NOT_FOUND")
        del self._rows[item_id]

    def size(self):
        return len(self._rows)

    def snapshot(self):
        """Return a shallow copy safe for immutable item values."""
        return dict(self._rows)

    def restore(self, snapshot):
        self._rows = dict(snapshot)

    def rows(self):
        return sorted(self._rows.values(), key=lambda item: item.id)

    def counters(self):
        total_qty = sum(item.qty for item in self._rows.values())
        total_spend = sum(item.spend() for item in self._rows.values())
        total_value = sum(item.value() for item in self._rows.values())
        return total_qty, total_spend, total_value
