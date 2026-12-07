"""Journal snapshots and historical replay for mutation rollback."""
class JournalLog:
    """Ordered full-state history; index equals its public version number."""

    def __init__(self, initial):
        self.snapshots = []
        self.record(initial)

    def record(self, snapshot):
        """Append a new snapshot and return its version number."""
        stored = {}
        for key in sorted(snapshot):
            item = snapshot[key]
            if item.ident != key:
                raise ValueError("snapshot identity mismatch")
            stored[key] = item.clone()
        self.snapshots.append(stored)
        return len(self.snapshots) - 1

    def current(self):
        """Return the latest version number."""
        return len(self.snapshots) - 1

    def contains(self, version):
        """Check whether a version is addressable."""
        return 0 <= version < len(self.snapshots)

    def replay(self, version):
        """Return an independent copy of the requested historical state."""
        source = self.snapshots[version]
        restored = {}
        for key in sorted(source):
            item = source[key]
            if item.ident != key:
                raise ValueError("journal identity mismatch")
            restored[key] = item.clone()
        return restored
