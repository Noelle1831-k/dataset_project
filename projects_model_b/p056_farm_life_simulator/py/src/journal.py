"""Transaction journal: bounded snapshot history and rollback replay."""

MAX_DEPTH = 96


class JournalLog:
    """Stack of whole-farm snapshots taken after every mutating command."""

    def __init__(self):
        self.snapshots = []
        self.last_note = ""

    def reset(self, registry):
        """Drop history and record the initial post-INIT state."""
        self.snapshots = [registry.snapshot()]
        self.last_note = "init"

    def push(self, registry):
        """Append the post-state snapshot, trimming the oldest entry."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > MAX_DEPTH:
            self.snapshots.pop(0)
        return len(self.snapshots)

    def depth(self):
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore the state `steps` entries back and truncate the history."""
        depth = len(self.snapshots)
        if steps < 1 or steps >= depth:
            return None
        target = depth - 1 - steps
        registry.restore(self.snapshots[target])
        self.snapshots = self.snapshots[:target + 1]
        self.last_note = "rollback"
        return len(self.snapshots)
