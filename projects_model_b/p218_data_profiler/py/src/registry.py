"""Indexed dataset repository and aggregate counters."""


class Registry:
    """Owns datasets by identifier and exposes ordered lookups."""

    def __init__(self):
        self._items = {}

    def add(self, dataset):
        """Insert a new dataset, returning False when the id exists."""
        if dataset.ident in self._items:
            return False
        self._items[dataset.ident] = dataset
        return True

    def get(self, ident):
        """Look up a dataset or return None."""
        return self._items.get(ident)

    def remove(self, ident):
        """Delete a dataset and report whether it existed."""
        if ident not in self._items:
            return False
        del self._items[ident]
        return True

    def all_sorted(self):
        """Return every dataset ordered by stable id."""
        return [self._items[key] for key in sorted(self._items)]

    def size(self):
        """Return the number of registered datasets."""
        return len(self._items)

    def total_samples(self):
        """Count all observations, including missing slots."""
        total = 0
        for dataset in self._items.values():
            total += len(dataset.values)
        return total

    def missing_samples(self):
        """Count missing slots across the registry."""
        total = 0
        for dataset in self._items.values():
            for value in dataset.values:
                if value is None:
                    total += 1
        return total

    def snapshot(self):
        """Capture detached dataset copies for rollback."""
        state = {}
        for key, dataset in self._items.items():
            state[key] = dataset.clone()
        return state

    def restore(self, state):
        """Replace current state with detached copies from a snapshot."""
        self._items = {}
        for key, dataset in state.items():
            self._items[key] = dataset.clone()
