"""Immutable transaction snapshots and deterministic rollback replay."""

from lexer import LexError, allow_only, parse_uint, require


class JournalLog:
    """Append-only history of complete pre-operation repository states."""

    def __init__(self):
        self._entries = []

    def record(self, repository, operation):
        """Capture the registry before a mutation commits."""
        self._entries.append({
            "operation": operation,
            "snapshot": repository.copy_state(),
        })

    def size(self):
        """Return the number of currently replayable transactions."""
        return len(self._entries)

    def rollback(self, repository, steps):
        """Restore the snapshot `steps` transitions back and drop that tail."""
        if not self._entries:
            raise LexError("EMPTY")
        if steps > len(self._entries):
            raise LexError("RANGE")
        target = self._entries[len(self._entries) - steps]["snapshot"]
        repository.restore(target)
        del self._entries[len(self._entries) - steps:]
        return steps

    def handle(self, fields, repository):
        """Parse and perform a ROLLBACK command against the live repository."""
        allow_only(fields, ("steps",))
        steps = parse_uint(require(fields, "steps"))
        if steps < 1:
            raise LexError("ARG")
        reverted = self.rollback(repository, steps)
        return f"OK ROLLBACK steps={steps} reverted={reverted} players={repository.count()}"
