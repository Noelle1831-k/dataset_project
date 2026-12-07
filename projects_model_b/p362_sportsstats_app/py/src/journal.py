"""Mutation history snapshots and deterministic rollback replay."""
from lexer import ProtocolError, parse_int


class JournalLog:
    """A stack of pre-mutation registry snapshots."""

    def __init__(self):
        self._snapshots = []

    def history(self):
        return len(self._snapshots)

    def capture(self, registry):
        self._snapshots.append(registry.snapshot())

    def rewind(self, registry, steps):
        if steps < 0 or steps > len(self._snapshots):
            raise ProtocolError("ROLLBACK", "steps=" + str(steps))
        target = len(self._snapshots) - steps
        if steps > 0:
            registry.restore(self._snapshots[target])
        del self._snapshots[target:]
        return len(self._snapshots)

    def last_action_count(self):
        return sum(1 for _ in self._snapshots)


def parse_rollback(fields):
    from lexer import reject_unknown, require
    require(fields, ("steps",))
    reject_unknown(fields, ("steps",))
    return parse_int(fields["steps"], 0, 1000, "steps")
