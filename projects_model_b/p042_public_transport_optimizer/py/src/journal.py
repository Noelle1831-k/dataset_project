"""Snapshot history and rollback replay."""
from lexer import CliError

class JournalLog:
    """Maintains one snapshot per successful mutation."""
    def __init__(self, registry):
        self.registry = registry
        self.states = [registry.snapshot()]
        self.entries = []

    @property
    def depth(self):
        """Number of mutations currently available for rollback."""
        return len(self.entries)

    def commit(self, action):
        """Record the post-mutation state and transaction label."""
        self.states.append(self.registry.snapshot())
        self.entries.append(action)
        return self.depth

    def rollback(self, steps):
        """Undo the last N mutations, or fail without touching state."""
        if steps < 1 or steps > self.depth:
            raise CliError("ERR_NO_HISTORY")
        self.states = self.states[:-steps]
        self.entries = self.entries[:-steps]
        self.registry.restore(self.states[-1])
        return self.depth

    def history(self):
        """Return committed transaction labels."""
        return list(self.entries)
