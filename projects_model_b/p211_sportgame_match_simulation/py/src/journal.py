"""Rollback journal: per-match checkpoint stacks and replay counters."""

class JournalLog:
    """Stores pre-action snapshots so any chain can be rewound."""

    __slots__ = ("stacks", "checkpoints_total", "undos_total")

    def __init__(self):
        self.stacks = {}
        self.checkpoints_total = 0
        self.undos_total = 0

    def push(self, mid, snapshot):
        """Record one checkpoint immediately before a mutation."""
        stack = self.stacks.setdefault(mid, [])
        stack.append(snapshot)
        self.checkpoints_total += 1
        return len(stack)

    def depth(self, mid):
        return len(self.stacks.get(mid, []))

    def rollback(self, match, count):
        """Replay up to count newest checkpoints; return the applied count."""
        stack = self.stacks.get(match.mid, [])
        applied = 0
        while applied < count and stack:
            snapshot = stack.pop()
            match.restore(snapshot)
            applied += 1
        self.undos_total += applied
        return applied

    def drop(self, mid):
        """Forget journal history when a fixture is removed."""
        if mid in self.stacks:
            del self.stacks[mid]

    def total_checkpoints(self):
        return self.checkpoints_total

    def total_undos(self):
        return self.undos_total

    def history_line(self):
        return "JOURNAL checkpoints=%d undos=%d tracks=%d" % (
            self.checkpoints_total, self.undos_total, len(self.stacks),
        )


def make_journal():
    """Factory used by the engine composition root."""
    return JournalLog()
