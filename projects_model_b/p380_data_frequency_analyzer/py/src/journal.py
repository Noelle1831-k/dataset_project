"""Transaction journal: pre-mutation snapshots and rollback replay."""


class JournalLog:
    """LIFO stack of state snapshots supporting batch undo."""

    def __init__(self):
        self.snapshots = []
        self.audit = []

    def record(self, snap, op, ds_id):
        """Push the pre-mutation snapshot and note the mutation kind."""
        self.snapshots.append({"snapshot": snap, "op": op, "ds": ds_id})
        self.audit.append({"op": op, "ds": ds_id})

    def depth(self):
        """Number of currently undoable mutations."""
        return len(self.snapshots)

    def history_size(self):
        """Total mutations ever journaled in this session."""
        return len(self.audit)

    def last_op(self):
        """Most recent mutation verb, or '-' when the journal is empty."""
        if not self.audit:
            return "-"
        return self.audit[-1]["op"]

    def undo(self, count, registry):
        """Replay snapshots backwards up to `count` times."""
        done = 0
        while done < count and self.snapshots:
            entry = self.snapshots.pop()
            registry.restore(entry["snapshot"])
            done += 1
        return done
