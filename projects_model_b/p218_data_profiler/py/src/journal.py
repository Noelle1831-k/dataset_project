"""Mutation history and snapshot replay for the profiler."""

from lexer import CommandError


class JournalLog:
    """Bounded stack of pre-mutation registry snapshots."""

    def __init__(self, limit=2500):
        self.limit = limit
        self.entries = []

    def record(self, label, registry):
        """Store the current state before a successful mutation."""
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append({"label": label, "state": registry.snapshot()})

    def undo(self, steps, registry):
        """Restore the snapshot preceding the last `steps` mutations."""
        if steps < 1 or steps > len(self.entries):
            raise CommandError("NO_HISTORY")
        target = self.entries[-steps]
        registry.restore(target["state"])
        del self.entries[-steps:]
        return steps

    def depth(self):
        """Return the number of available rollback checkpoints."""
        return len(self.entries)

    def latest_label(self):
        """Return the most recent mutation label, if any."""
        if not self.entries:
            return "NONE"
        return self.entries[-1]["label"]
