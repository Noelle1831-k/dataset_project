"""Transaction history: full snapshots, sequence counters and replay."""

from registry import Registry


class JournalLog:
    """Append-only stack of detached registry snapshots."""

    def __init__(self):
        self.entries = []
        self.sequence = 0
        self.entries.append((0, "INIT", {}))

    def record(self, kind, registry):
        """Capture the post-mutation state under a fresh sequence number."""
        self.sequence += 1
        self.entries.append((self.sequence, kind, registry.export()))
        return self.sequence

    def depth(self):
        """Number of undoable mutations currently held."""
        return len(self.entries) - 1

    def rollback(self, steps, registry):
        """Restore the state `steps` mutations back and drop newer history."""
        if steps < 1 or steps > self.depth():
            return 0
        index = len(self.entries) - 1 - steps
        snapshot = self.entries[index][2]
        registry.load(snapshot)
        del self.entries[index + 1:]
        self.sequence = self.entries[index][0]
        return registry.count()

    def last_kind(self):
        """Kind label of the most recent retained entry."""
        if not self.entries:
            return "INIT"
        return self.entries[-1][1]

    def replay_kinds(self):
        """All retained mutation labels, oldest first."""
        return [entry[1] for entry in self.entries]
