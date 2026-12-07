"""Immutable-delta journal: snapshot capture and deterministic replay."""
from lexer import ProtocolError
from registry import Registry

JRN_CAPACITY = 96


class JournalLog:
    """Bounded stack of pre-mutation snapshots used by ROLLBACK."""

    def __init__(self, capacity=JRN_CAPACITY):
        self.capacity = capacity
        self.entries = []

    def depth(self):
        return len(self.entries)

    def capture(self, registry):
        """Records the registry state before a mutating command."""
        snapshot = registry.snapshot()
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append(snapshot)
        return len(self.entries)

    def rollback(self, registry, steps):
        """Restores the state that preceded the last `steps` mutations."""
        if steps < 1:
            raise ProtocolError("RANGE")
        depth = len(self.entries)
        if steps > depth:
            raise ProtocolError("NO_HISTORY")
        index = depth - steps
        registry.restore(self.entries[index])
        del self.entries[index:]
        return steps

    def describe(self):
        """Compact diagnostics used by INSPECT-style reporting only."""
        if not self.entries:
            return "depth=0 capacity=%d" % self.capacity
        return "depth=%d capacity=%d" % (len(self.entries), self.capacity)


def replay_chain(registry, snapshots, steps):
    """Restores a registry from an arbitrary snapshot list."""
    if steps < 1:
        raise ProtocolError("RANGE")
    if not snapshots or steps > len(snapshots):
        raise ProtocolError("NO_HISTORY")
    registry.restore(snapshots[len(snapshots) - steps])
    return steps
