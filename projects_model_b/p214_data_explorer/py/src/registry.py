"""Indexed dataset repository with capacity and aggregate counters."""

from domain import build_dataset

MAX_DATASETS = 128


class Repository:
    """Owns the live datasets keyed by their immutable identifier."""

    __slots__ = ("datasets", "created_total", "removed_total")

    def __init__(self):
        self.datasets = {}
        self.created_total = 0
        self.removed_total = 0

    def create(self, dataset_id, name):
        """Insert a new dataset, returning False on duplicate or capacity."""
        if dataset_id in self.datasets or len(self.datasets) >= MAX_DATASETS:
            return False
        self.datasets[dataset_id] = build_dataset(dataset_id, name)
        self.created_total += 1
        return True

    def get(self, dataset_id):
        """Resolve a dataset by identifier."""
        return self.datasets.get(dataset_id)

    def remove(self, dataset_id):
        """Delete a dataset and its observations when present."""
        if dataset_id not in self.datasets:
            return None
        removed = self.datasets.pop(dataset_id)
        self.removed_total += 1
        return removed

    def dataset_count(self):
        """Current number of datasets."""
        return len(self.datasets)

    def observation_count(self):
        """Sum of observation counts across live datasets."""
        total = 0
        for dataset in self.datasets.values():
            total += dataset.count()
        return total
