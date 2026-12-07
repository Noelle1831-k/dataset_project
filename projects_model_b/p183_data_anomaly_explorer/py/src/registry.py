"""Indexed repository for anomaly datasets."""

from domain import MAX_DATASETS


class Registry:
    """Insertion-stable map with explicit bounded capacity."""

    def __init__(self):
        self._items = {}

    def get(self, ident):
        """Look up one dataset, returning None when absent."""
        return self._items.get(ident)

    def put(self, dataset):
        """Insert or replace a dataset while preserving its identity key."""
        if dataset.ident not in self._items and len(self._items) >= MAX_DATASETS:
            raise ValueError("FULL")
        self._items[dataset.ident] = dataset

    def remove(self, ident):
        """Remove and return a dataset, or None when absent."""
        return self._items.pop(ident, None)

    def contains(self, ident):
        """Report whether the id is currently registered."""
        return ident in self._items

    def count(self):
        """Return the number of live datasets."""
        return len(self._items)

    def all(self):
        """Return datasets in registration order."""
        return list(self._items.values())

    def sorted_ids(self):
        """Return ids in lexical order for deterministic diagnostics."""
        return sorted(self._items.keys())
