"""Snapshot journal and deterministic rollback replay."""


class Journal:
    """Version zero is the empty state; each mutation appends a snapshot."""
    def __init__(self):
        self.snapshots = [{}]
        self.version = 0

    def commit(self, registry):
        """Record the post-mutation state and return its version."""
        self.version += 1
        self.snapshots = self.snapshots[:self.version]
        self.snapshots.append(registry.snapshot())
        return self.version

    def can_restore(self, target):
        """A rollback target must be an existing non-negative version."""
        return 0 <= target <= self.version

    def restore(self, registry, target):
        """Replace registry state and truncate the abandoned future."""
        if not self.can_restore(target):
            return False
        registry.restore(self.snapshots[target])
        self.version = target
        self.snapshots = self.snapshots[:target + 1]
        return True
