"""Indexed dataset repository with aggregate counters."""

import domain


class Registry:
    """Ordered dataset store keyed by identifier."""

    def __init__(self):
        self.datasets = {}
        self.total_adds = 0

    def has(self, ident):
        """True when the identifier is registered."""
        return ident in self.datasets

    def get(self, ident):
        """Lookup returning None for an unknown identifier."""
        return self.datasets.get(ident, None)

    def add(self, dataset):
        """Insert a freshly built dataset."""
        self.datasets[dataset.ident] = dataset

    def size(self):
        """Number of registered datasets."""
        return len(self.datasets)

    def ids(self):
        """Identifiers in lexicographic order for stable reporting."""
        return sorted(self.datasets.keys())

    def evaluated(self):
        """Datasets that currently hold a valid evaluation."""
        return [self.datasets[key] for key in self.ids() if self.datasets[key].has_eval]

    def note_add(self, rows):
        """Track cumulative ingested rows."""
        self.total_adds += rows

    def summary(self):
        """Aggregate counters used by REPORT."""
        evaluated = self.evaluated()
        return {
            "datasets": self.size(),
            "evaluated": len(evaluated),
            "rows": sum(ds.rows.__len__() for ds in self.datasets.values()),
            "adds": self.total_adds,
        }

    def capacity_left(self):
        """Remaining dataset slots."""
        return domain.MAX_DATASETS - self.size()
