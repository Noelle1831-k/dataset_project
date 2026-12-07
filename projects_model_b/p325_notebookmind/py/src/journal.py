"""NotebookMind undo journal: pre-command snapshots and rollback replay."""
from lexer import SNAPSHOT_DEPTH


class JournalLog:
    """Ring of pre-command snapshots supporting multi-step rollback."""

    def __init__(self):
        self.entries = []
        self.total_records = 0
        self.total_rollbacks = 0

    def record(self, verb, registry):
        """Capture the state before a mutation and label it with the verb."""
        self.entries.append({"verb": verb, "state": registry.clone()})
        self.total_records += 1
        while len(self.entries) > SNAPSHOT_DEPTH:
            self.entries.pop(0)

    def depth(self):
        """Number of mutations that can still be replayed backwards."""
        return len(self.entries)

    def rollback(self, steps):
        """Restore the snapshot taken `steps` mutations ago, truncating history."""
        if steps < 1 or steps > len(self.entries):
            return None
        keep = len(self.entries) - steps
        restored = self.entries[keep]["state"]
        del self.entries[keep:]
        self.total_rollbacks += 1
        return restored
