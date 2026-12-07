"""Transaction journal with full-state snapshots and rollback replay."""

from lexer import CliError

MAX_SNAPSHOTS = 1200


class JournalLog:
    """A bounded stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.snapshots = []

    def remember(self, snapshot):
        """Record a validated pre-mutation snapshot."""
        self.snapshots.append(snapshot)
        if len(self.snapshots) > MAX_SNAPSHOTS:
            self.snapshots.pop(0)

    def available(self):
        """Return how many undo steps are currently possible."""
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore the state preceding the most recent `steps` mutations."""
        if steps < 1 or steps > len(self.snapshots):
            raise CliError("BAD_ARG")
        target = len(self.snapshots) - steps
        snapshot = self.snapshots[target]
        registry.restore(snapshot)
        self.snapshots = self.snapshots[:target]
        return target
