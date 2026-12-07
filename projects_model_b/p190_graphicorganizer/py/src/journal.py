"""Transaction history snapshots and rollback replay."""
from lexer import CliError, decode_int


class JournalLog:
    """A stack of pre-mutation repository snapshots."""

    def __init__(self):
        self._snapshots = []

    def record(self, registry):
        """Record the committed state before a successful element mutation."""
        self._snapshots.append(registry.snapshot())

    def depth(self):
        """Return the number of undoable element mutations."""
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Pop snapshots and replay them from newest to oldest."""
        if steps < 1 or steps > len(self._snapshots):
            raise CliError("EMPTY")
        for _ in range(steps):
            snapshot = self._snapshots.pop()
            registry.restore(snapshot)
        return steps, len(self._snapshots)

    def clear(self):
        """Discard all recorded history."""
        self._snapshots = []


def parse_rollback(fields):
    """Decode optional rollback depth, defaulting to one step."""
    if not fields:
        return 1
    if set(fields) != {"steps"}:
        raise CliError("ARG")
    return decode_int(fields["steps"], 1, 64)
