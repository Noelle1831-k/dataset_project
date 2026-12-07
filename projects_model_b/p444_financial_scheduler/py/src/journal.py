"""Append-only mutation journal with snapshot-based rollback replay."""

from domain import copy_entry


class JournalLog:
    """Stores the pre-mutation snapshot of every accepted state change."""

    def __init__(self):
        self._entries = []

    def record(self, snapshot, operation, entry_id):
        """Append one accepted mutation record."""
        self._entries.append({
            "operation": operation,
            "entry_id": entry_id,
            "snapshot": {key: copy_entry(value) for key, value in snapshot.items()},
        })

    def depth(self):
        """Number of reversible mutations."""
        return len(self._entries)

    def target(self, steps):
        """Snapshot `steps` mutations back and drop the replayed tail."""
        if steps < 1 or steps > len(self._entries):
            return None
        index = len(self._entries) - steps
        snapshot = self._entries[index]["snapshot"]
        self._entries = self._entries[:index]
        return {key: copy_entry(value) for key, value in snapshot.items()}

    def labels(self):
        """Compact operation labels, oldest first."""
        return ["{}:{}".format(item["operation"], item["entry_id"]) for item in self._entries]
