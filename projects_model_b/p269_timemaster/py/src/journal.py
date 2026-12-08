"""Append-only mutation journal that replays inverse operations."""


class JournalLog:
    """A bounded history of enough prior state to undo each mutation."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Discard all history at the start of a new day."""
        self.entries = []

    def length(self):
        """Return the number of replayable mutations."""
        return len(self.entries)

    def record_add(self, tid):
        """Record a creation so rollback can delete the same id."""
        self.entries.append({"kind": "add", "tid": tid})

    def record_progress(self, tid, previous):
        """Record the effort value that existed before advancement."""
        self.entries.append({"kind": "progress", "tid": tid, "previous": previous})

    def record_remove(self, task, index):
        """Retain a full copy and insertion index for a deletion."""
        self.entries.append({"kind": "remove", "task": task, "index": index})

    def rollback(self, registry, steps):
        """Undo the newest entries in reverse transaction order."""
        for _ in range(steps):
            entry = self.entries.pop()
            kind = entry["kind"]
            if kind == "add":
                task = registry.find(entry["tid"])
                if task is not None:
                    registry.remove(task)
            elif kind == "progress":
                task = registry.find(entry["tid"])
                if task is not None:
                    task.progress = entry["previous"]
            else:
                registry.insert(entry["index"], entry["task"])
