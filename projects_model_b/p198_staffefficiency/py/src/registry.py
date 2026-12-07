"""Indexed employee repository and aggregate counters."""

from domain import copy_employee


class Registry:
    """Identifier-indexed store with snapshot support."""

    def __init__(self):
        self._items = {}

    def add(self, employee):
        """Insert an employee, returning False when the identifier exists."""
        if employee.ident in self._items:
            return False
        self._items[employee.ident] = employee
        return True

    def get(self, ident):
        """Look up an employee by identifier."""
        return self._items.get(ident)

    def count(self):
        """Return the number of active employees."""
        return len(self._items)

    def all(self):
        """Return employees in deterministic identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture deep copies for the journal."""
        return [copy_employee(item) for item in self.all()]

    def restore(self, snapshot):
        """Replace all state from a previously captured snapshot."""
        self._items = {item.ident: copy_employee(item) for item in snapshot}
