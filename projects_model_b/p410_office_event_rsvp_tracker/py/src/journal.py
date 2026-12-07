"""Append-only mutation history with per-event snapshot rollback."""

import domain


class JournalLog:
    """Stores the state immediately before each successful mutation."""

    def __init__(self):
        self.entries = []

    def record(self, event_id, snapshot):
        self.entries.append({"event": event_id, "snapshot": snapshot})

    def discard(self, event_id, doomed=False):
        """Drop stale history when an identifier is recreated or removed."""
        if doomed:
            return
        self.entries = [entry for entry in self.entries if entry["event"] != event_id]

    def rollback(self, registry, event_id, steps):
        """Restore the state before the oldest of the last `steps` changes."""
        selected = []
        for index in range(len(self.entries) - 1, -1, -1):
            entry = self.entries[index]
            if entry["event"] == event_id:
                selected.append(index)
                if len(selected) == steps:
                    break
        if not selected:
            return "ERR EMPTY", 0
        oldest = selected[-1]
        snapshot = self.entries[oldest]["snapshot"]
        if snapshot is None:
            registry.remove(event_id)
        else:
            registry.put(snapshot)
        removed = set(selected)
        self.entries = [entry for index, entry in enumerate(self.entries)
                        if index not in removed]
        return None, len(selected)
