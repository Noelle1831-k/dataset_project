"""Indexed in-memory repository for registered datasets."""
import domain


class Registry:
    """Name-indexed dataset collection with bounded capacity."""

    def __init__(self):
        self.items = {}

    def get(self, ident):
        """Return a dataset or None without raising on missing keys."""
        return self.items.get(ident)

    def add(self, dataset):
        """Insert a new dataset, reporting capacity exhaustion separately."""
        if len(self.items) >= domain.MAX_DATASETS:
            return False
        self.items[dataset.ident] = dataset
        return True

    def remove(self, ident):
        """Remove and return a dataset, or None when it was not registered."""
        return self.items.pop(ident, None)

    def count(self):
        """Count currently registered datasets."""
        return len(self.items)
