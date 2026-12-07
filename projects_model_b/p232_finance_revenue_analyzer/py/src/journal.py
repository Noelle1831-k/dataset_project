"""Snapshot history used for deterministic rollback replay."""


class JournalLog:
    """Stores pre-mutation registry snapshots and audit labels."""

    def __init__(self):
        self.snapshots = []
        self.labels = []

    def remember(self, registry, label):
        self.snapshots.append(registry.snapshot())
        self.labels.append(label)

    def rollback(self, registry):
        if not self.snapshots:
            return None
        snapshot = self.snapshots.pop()
        self.labels.pop()
        registry.restore(snapshot)
        return len(self.snapshots)

    def depth(self):
        return len(self.snapshots)

    def audit_count(self):
        return len(self.labels)
