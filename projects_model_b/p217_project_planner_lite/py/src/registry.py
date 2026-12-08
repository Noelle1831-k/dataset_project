"""Indexed task repository with status counters and snapshot support."""
from domain import MAX_TASKS, STATUSES


class Registry:
    """Dict-backed repository keyed by task id."""

    def __init__(self):
        self._items = {}

    def size(self):
        return len(self._items)

    def get(self, tid):
        return self._items.get(tid)

    def add(self, task):
        if len(self._items) >= MAX_TASKS:
            return False
        self._items[task.tid] = task
        return True

    def remove(self, tid):
        return self._items.pop(tid, None) is not None

    def ids(self):
        return sorted(self._items.keys())

    def tasks(self):
        return [self._items[tid] for tid in self.ids()]

    def counts(self):
        """Per-status task counts."""
        out = {status: 0 for status in STATUSES}
        for task in self._items.values():
            out[task.status] += 1
        return out

    def effort(self):
        """Per-status summed effort estimate."""
        out = {status: 0 for status in STATUSES}
        for task in self._items.values():
            out[task.status] += task.est
        return out

    def snapshot(self):
        return {tid: task.clone() for tid, task in self._items.items()}

    def restore(self, snap):
        self._items = {tid: task.clone() for tid, task in snap.items()}


def summarize(registry):
    """Aggregate counters plus the raw task list for one reporting pass."""
    return {
        "total": registry.size(),
        "counts": registry.counts(),
        "effort": registry.effort(),
        "tasks": registry.tasks(),
    }
