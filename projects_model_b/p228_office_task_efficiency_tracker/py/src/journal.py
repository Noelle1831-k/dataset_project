"""Undo journal: snapshot records, logical clock and replay."""

CAPACITY = 4096

OP_ADD = "ADD"
OP_LOG = "LOG"
OP_DONE = "DONE"
OP_REMOVE = "REMOVE"


class JournalLog:
    """Append-only undo log holding one capture per applied mutation."""

    def __init__(self):
        self._records = []
        self.now = 0
        self.replays = 0

    def size(self):
        """Number of undo entries still replayable."""
        return len(self._records)

    def is_full(self):
        """True when no further mutation can be journalled."""
        return len(self._records) >= CAPACITY

    def push(self, kind, tid, snapshot):
        """Record a mutation, advance the clock and return the new tick."""
        previous = self.now
        self.now += 1
        self._records.append((kind, tid, snapshot, previous))
        return self.now

    def rollback(self, registry, steps):
        """Replay the last `steps` undo entries in reverse order."""
        applied = 0
        while applied < steps and self._records:
            kind, tid, snapshot, previous = self._records.pop()
            if kind == OP_ADD:
                registry.remove(tid)
            else:
                registry.restore(tid, snapshot)
            self.now = previous
            applied += 1
            self.replays += 1
        return applied

    def record_kinds(self):
        """Frequency rollup of the mutation kinds still journalled."""
        kinds = {OP_ADD: 0, OP_LOG: 0, OP_DONE: 0, OP_REMOVE: 0}
        for record in self._records:
            kinds[record[0]] += 1
        return kinds
