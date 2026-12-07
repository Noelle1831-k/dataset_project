"""Transaction journal: ordered pre-image snapshots plus rollback replay."""

from lexer import EMPTY

JOURNAL_CAPACITY = 400


class JournalLog:
    """Collects pre-mutation snapshots so state can be replayed backwards."""

    def __init__(self, capacity=JOURNAL_CAPACITY):
        self.capacity = capacity
        self.entries = []

    def size(self):
        """Current number of revertible transactions."""
        return len(self.entries)

    def record(self, label, snapshot):
        """Push a pre-image; the oldest entry is evicted at capacity."""
        self.entries.append({"label": label, "snapshot": snapshot})
        if len(self.entries) > self.capacity:
            self.entries.pop(0)

    def revert(self, repo, count):
        """Replay `count` snapshots backwards; returns (reverted, error)."""
        if not self.entries:
            return 0, EMPTY
        reverted = 0
        while reverted < count and self.entries:
            entry = self.entries.pop()
            repo.restore(entry["snapshot"])
            reverted += 1
        return reverted, None

    def labels(self):
        """Report the semantic labels still held in the log."""
        return [entry["label"] for entry in self.entries]

    def last_label(self):
        """Label of the newest entry, or None for an empty journal."""
        if not self.entries:
            return None
        return self.entries[-1]["label"]
