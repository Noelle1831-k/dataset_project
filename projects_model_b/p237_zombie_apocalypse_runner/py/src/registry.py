"""Indexed runner repository with stable registration order and counters."""
from domain import (
    STATUS_ACTIVE,
    STATUS_DOWNED,
    STATUS_EXTRACTED,
    clone_runner,
)


class RunnerRegistry:
    """Dictionary plus ordered key list, so iteration stays deterministic."""

    def __init__(self):
        self._order = []
        self._items = {}
        self.tick = 0

    def add(self, runner):
        """Insert a fresh entity, keyed by its runner id."""
        self._items[runner.rid] = runner
        self._order.append(runner.rid)
        return runner

    def get(self, rid):
        """Lookup helper returning None when the id is unknown."""
        return self._items.get(rid)

    def all(self):
        """Registration-ordered live entities."""
        return [self._items[rid] for rid in self._order]

    def count(self):
        return len(self._order)

    def status_counts(self):
        """Aggregate counters for the three status buckets."""
        counts = {STATUS_ACTIVE: 0, STATUS_DOWNED: 0, STATUS_EXTRACTED: 0}
        for runner in self.all():
            counts[runner.status] += 1
        return counts

    def snapshot(self):
        """Deep-copied state captured before a mutating command."""
        return {"tick": self.tick, "runners": [clone_runner(r) for r in self.all()]}

    def restore(self, snapshot):
        """Replace all state from a previously captured snapshot."""
        self.tick = snapshot["tick"]
        self._order = []
        self._items = {}
        for saved in snapshot["runners"]:
            runner = clone_runner(saved)
            self._items[runner.rid] = runner
            self._order.append(runner.rid)
