"""Indexed expense repository and aggregate counters."""

from domain import clone_expense


class Registry:
    """A dictionary-backed record store with snapshot support."""

    def __init__(self):
        self._items = {}

    def size(self):
        return len(self._items)

    def contains(self, record_id):
        return record_id in self._items

    def add(self, expense):
        if expense.record_id in self._items:
            return False
        self._items[expense.record_id] = expense
        return True

    def put(self, expense):
        """Insert or replace a record while preserving its id key."""
        self._items[expense.record_id] = expense

    def get(self, record_id):
        return self._items.get(record_id)

    def remove(self, record_id):
        if record_id not in self._items:
            return None
        return self._items.pop(record_id)

    def records(self):
        return list(self._items.values())

    def snapshot(self):
        return {key: clone_expense(value) for key, value in self._items.items()}

    def restore(self, saved):
        self._items = {key: clone_expense(value) for key, value in saved.items()}

    def category_totals(self):
        totals = {}
        for expense in self._items.values():
            cell = totals.setdefault(expense.category, [0, 0])
            cell[0] += expense.amount
            cell[1] += 1
        return totals
