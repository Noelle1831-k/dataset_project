"""Mutation history and deterministic rollback replay."""

from lexer import fail


class JournalLog:
    """A stack of pre-mutation snapshots."""

    def __init__(self):
        self.history = []

    def record(self, registry):
        """Store the state before a successful mutation."""
        self.history.append(registry.snapshot())

    def size(self):
        """Count available undo points."""
        return len(self.history)

    def rollback(self, registry, steps):
        """Restore the state preceding the last steps mutations."""
        if steps < 1 or steps > 100:
            fail("RANGE", "steps=" + str(steps))
        if steps > len(self.history):
            fail("NOT_ENOUGH", "history={} requested={}".format(len(self.history), steps))
        snapshot = self.history[-steps]
        registry.restore(snapshot)
        del self.history[-steps:]
        return steps
