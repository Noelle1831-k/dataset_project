"""Indexed element repository and aggregate counters."""
from lexer import CliError
from domain import Element


class Registry:
    """An id-indexed repository with deterministic listing helpers."""

    def __init__(self):
        self._items = {}

    def has(self, element_id):
        """Return whether an id currently exists."""
        return element_id in self._items

    def add(self, entry):
        """Insert a new element or reject a duplicate id."""
        if entry.id in self._items:
            raise CliError("DUP")
        self._items[entry.id] = entry

    def get(self, element_id):
        """Fetch an element, reporting a canonical missing-id error."""
        if element_id not in self._items:
            raise CliError("NOT_FOUND")
        return self._items[element_id]

    def replace(self, entry):
        """Replace an existing element in place by id."""
        if entry.id not in self._items:
            raise CliError("NOT_FOUND")
        self._items[entry.id] = entry

    def remove(self, element_id):
        """Delete an existing element and return it."""
        entry = self.get(element_id)
        del self._items[element_id]
        return entry

    def all_items(self):
        """Return all elements ordered by id for stable output."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        """Return the current number of elements."""
        return len(self._items)

    def snapshot(self):
        """Capture plain element records for the rollback journal."""
        return [entry.as_dict() for entry in self.all_items()]

    def restore(self, records):
        """Replace repository contents from trusted journal records."""
        self._items = {record["id"]: Element.from_dict(record) for record in records}

    def kind_counts(self):
        """Count elements by kind in fixed domain order."""
        counts = {"shape": 0, "icon": 0, "image": 0, "label": 0}
        for entry in self._items.values():
            counts[entry.kind] += 1
        return counts

    def layer_counts(self):
        """Count elements by layer in ascending layer order."""
        counts = {}
        for entry in self._items.values():
            counts[entry.layer] = counts.get(entry.layer, 0) + 1
        return counts
