"""Transaction snapshots and replayable rollback history."""

class JournalLog:
    """Stores one full registry snapshot per successful mutation version."""

    def __init__(self, registry):
        self.snapshots = [registry.snapshot()]

    @property
    def version(self):
        return len(self.snapshots) - 1

    def record(self, registry):
        """Append the post-mutation state and return its version number."""
        self.snapshots.append(registry.snapshot())
        return self.version

    def restore(self, version, registry):
        """Restore a prior snapshot, discarding any newer branches."""
        if version < 0 or version >= len(self.snapshots):
            return False
        registry.restore(self.snapshots[version])
        self.snapshots = self.snapshots[:version + 1]
        return True

    def latest(self):
        """Expose the current snapshot for diagnostic replay consumers."""
        return self.snapshots[-1]
