"""Mutation history snapshots and bounded rollback replay."""

from lexer import ParseIssue


class JournalLog:
    """A stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot):
        """Record the state that existed before a mutation."""
        self.entries.append(snapshot)

    def depth(self):
        """Return the number of available undo steps."""
        return len(self.entries)

    def rewind(self, steps):
        """Return the target snapshot and discard newer history."""
        if steps < 1 or steps > 100:
            raise ParseIssue("DOMAIN")
        if steps > len(self.entries):
            raise ParseIssue("ROLLBACK_DEPTH")
        split = len(self.entries) - steps
        target = self.entries[split]
        self.entries = self.entries[:split]
        return target
