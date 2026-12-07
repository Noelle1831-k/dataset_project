"""Indexed repository for anomaly series and aggregate counters."""
from copy import deepcopy

from domain import Series


class Registry:
    """Dictionary-backed entity store with stable aggregate lookups."""

    def __init__(self):
        self._items = {}
        self._metrics = {}

    def add(self, series):
        """Insert a new series, maintaining per-metric counts."""
        if series.ident in self._items:
            raise ValueError("DUPLICATE")
        self._items[series.ident] = series
        self._metrics[series.metric] = self._metrics.get(series.metric, 0) + 1

    def get(self, ident):
        """Look up one series by its primary key."""
        series = self._items.get(ident)
        if series is None:
            raise ValueError("NOT_FOUND")
        return series

    def remove(self, ident):
        """Delete a series and decrement its metric bucket."""
        series = self.get(ident)
        del self._items[ident]
        count = self._metrics.get(series.metric, 0) - 1
        if count <= 0:
            self._metrics.pop(series.metric, None)
        else:
            self._metrics[series.metric] = count
        return series

    def all(self):
        """Return series in deterministic primary-key order."""
        return [self._items[key] for key in sorted(self._items)]

    def metric_count(self, metric):
        """Expose the indexed count for one metric name."""
        return self._metrics.get(metric, 0)

    def retag(self, series, metric):
        """Move one series between metric buckets before renaming it."""
        old = series.metric
        count = self._metrics.get(old, 0) - 1
        if count <= 0:
            self._metrics.pop(old, None)
        else:
            self._metrics[old] = count
        series.metric = metric
        self._metrics[metric] = self._metrics.get(metric, 0) + 1

    def size(self):
        return len(self._items)

    def snapshot(self):
        """Clone all entities so journal entries stay immutable."""
        return {key: deepcopy(value) for key, value in self._items.items()}

    def restore(self, snapshot):
        """Replace live state with a previously captured snapshot."""
        self._items = {key: deepcopy(value) for key, value in snapshot.items()}
        self._metrics = {}
        for series in self._items.values():
            self._metrics[series.metric] = self._metrics.get(series.metric, 0) + 1


def build_registry():
    """Factory kept explicit for CLI wiring and tests."""
    return Registry()
