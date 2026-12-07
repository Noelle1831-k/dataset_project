"""Append-only transaction journal with snapshot rollback replay."""

MAX_DEPTH = 4096


class JournalLog:
    """Bounded stack of pre-mutation snapshots."""

    def __init__(self, limit=MAX_DEPTH):
        self.limit = limit
        self.records = []
        self.pushed = 0
        self.rollbacks = 0

    def record(self, tag, snapshot):
        """Store a pre-mutation snapshot; oldest entries fall off."""
        if len(self.records) >= self.limit:
            del self.records[0]
        self.records.append({"tag": tag, "snapshot": snapshot})
        self.pushed += 1

    def depth(self):
        """Number of replayable snapshots."""
        return len(self.records)

    def can_rollback(self, steps):
        """Bounds probe used before mutating state."""
        return steps >= 1 and steps <= len(self.records)

    def rollback(self, steps):
        """Pop N snapshots and return the earliest captured state."""
        target = None
        count = 0
        while count < steps and len(self.records) > 0:
            entry = self.records.pop()
            target = entry["snapshot"]
            count += 1
        self.rollbacks += 1
        return (count, target)

    def last_tag(self):
        """Tag of the most recent journal entry, or dash when empty."""
        if len(self.records) == 0:
            return "-"
        return self.records[-1]["tag"]

    def summary(self):
        """Compact journal statistics for REPORT payloads."""
        return {
            "depth": len(self.records),
            "pushed": self.pushed,
            "rollbacks": self.rollbacks,
            "last": self.last_tag(),
        }
