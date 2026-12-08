"""Transactional snapshot journal with bounded rollback replay."""


class JournalLog:
    """History of committed states; index 0 is the empty base state."""

    def __init__(self, registry):
        self.registry = registry
        self.entries = [registry.snapshot()]
        self.replays = 0

    def depth(self):
        """Number of undoable mutation steps."""
        return len(self.entries) - 1

    def record(self):
        """Commit the current registry state."""
        self.entries.append(self.registry.snapshot())
        return len(self.entries) - 1

    def rollback(self, steps):
        """Restore a state `steps` mutations older, dropping newer history."""
        if steps < 1:
            return "ARG"
        if steps > self.depth():
            return "NO_HISTORY"
        for _ in range(steps):
            self.entries.pop()
        self.replays += 1
        self.registry.restore(self.entries[-1])
        return None

    def describe(self, steps):
        """Canonical success line for a completed rollback."""
        return "OK ROLLBACK steps=%d depth=%d frames=%d projects=%d" % (
            steps, self.depth(), self.registry.frame_count(),
            self.registry.project_count())
