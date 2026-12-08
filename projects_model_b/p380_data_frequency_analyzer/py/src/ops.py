"""Stateful command operations, policy limits and journal-backed undo."""

import metrics
import search
from domain import (
    ERR_DUP_ID,
    ERR_EMPTY,
    ERR_LIMIT,
    ERR_NO_ID,
    ERR_RANGE,
    MAX_DATASETS,
    MAX_OBSERVATIONS,
)
from journal import JournalLog


class OperationEngine:
    """Applies commands to a Registry while journaling every mutation."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def _commit(self, snap, op, ds_id, lines):
        """Mark a mutation applied, push its snapshot, return reply lines."""
        self.registry.mark_mutation()
        self.journal.record(snap, op, ds_id)
        return lines

    def register(self, ds_id, label):
        """Create a dataset, rejecting duplicates and capacity overflow."""
        if self.registry.exists(ds_id):
            return [ERR_DUP_ID]
        if self.registry.size() >= MAX_DATASETS:
            return [ERR_LIMIT]
        snap = self.registry.snapshot()
        self.registry.create(ds_id, label)
        return self._commit(
            snap, "REGISTER", ds_id, [metrics.fmt_register(ds_id, label)]
        )

    def add(self, ds_id, value):
        """Append one observation to an existing dataset."""
        dataset = self.registry.get(ds_id)
        if dataset is None:
            return [ERR_NO_ID]
        if dataset.count() >= MAX_OBSERVATIONS:
            return [ERR_LIMIT]
        snap = self.registry.snapshot()
        if not self.registry.add_value(dataset, value):
            return [ERR_LIMIT]
        return self._commit(
            snap, "ADD", ds_id, [metrics.fmt_add(ds_id, value, dataset.count())]
        )

    def freq(self, ds_id):
        """Full frequency table ordered by count then value."""
        dataset = self.registry.get(ds_id)
        if dataset is None:
            return [ERR_NO_ID]
        rows = search.frequency_rows(dataset)
        return metrics.fmt_freq(dataset, rows)

    def leaderboard(self, ds_id, limit):
        """Top-K distinct values, clamped to the distinct count."""
        dataset = self.registry.get(ds_id)
        if dataset is None:
            return [ERR_NO_ID]
        if dataset.count() == 0:
            return [ERR_EMPTY]
        rows = search.leaderboard_rows(dataset, limit)
        return metrics.fmt_leaderboard(dataset, rows, limit)

    def stats(self, ds_id):
        """Distribution rollup for a non-empty dataset."""
        dataset = self.registry.get(ds_id)
        if dataset is None:
            return [ERR_NO_ID]
        if dataset.count() == 0:
            return [ERR_EMPTY]
        summary = metrics.compute_stats(dataset)
        return [metrics.fmt_stats(dataset, summary)]

    def filter_range(self, ds_id, low, high):
        """Bucket observations below, inside and above a closed range."""
        if low > high:
            return [ERR_RANGE]
        dataset = self.registry.get(ds_id)
        if dataset is None:
            return [ERR_NO_ID]
        if dataset.count() == 0:
            return [ERR_EMPTY]
        scan = search.range_scan(dataset, low, high)
        return [metrics.fmt_filter(dataset, low, high, scan)]

    def inspect(self, ds_id):
        """Registry-level view including revision and journal depth."""
        dataset = self.registry.get(ds_id)
        if dataset is None:
            return [ERR_NO_ID]
        return [
            metrics.fmt_inspect(
                dataset,
                self.registry.revision,
                self.journal.depth(),
                self.journal.last_op(),
            )
        ]

    def rollback(self, count):
        """Undo up to `count` mutations by replaying snapshots."""
        undone = self.journal.undo(count, self.registry)
        return [metrics.fmt_rollback(undone, self.registry.revision)]
