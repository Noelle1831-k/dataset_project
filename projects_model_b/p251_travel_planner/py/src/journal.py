"""Bounded transaction journal holding pre-mutation state snapshots."""
from domain import DomainError

HISTORY_CAP = 256


class JournalLog:
    """Stack of state snapshots; newest snapshot is the last element."""

    __slots__ = ("entries", "seq")

    def __init__(self):
        self.entries = []
        self.seq = 0

    def __len__(self):
        return len(self.entries)

    def push(self, registry):
        """Record the registry state before a mutation and grow the sequence."""
        self.seq += 1
        self.entries.append(registry.snapshot())
        if len(self.entries) > HISTORY_CAP:
            del self.entries[0]

    def depth(self):
        return len(self.entries)

    def restore(self, registry, steps):
        """Roll the registry back by `steps` mutations; return the undone count."""
        if not self.entries:
            raise DomainError("EMPTY")
        undone = steps
        if undone > len(self.entries):
            undone = len(self.entries)
        target = self.entries[len(self.entries) - undone]
        registry.load(target)
        for _ in range(undone):
            self.entries.pop()
        return undone

    def record(self, kind, rid):
        """Compact descriptor of the latest transaction for stamping output."""
        return "seq=%d kind=%s id=%s" % (self.seq, kind, rid)
