"""Mutation journal and deterministic undo replay."""
from domain import from_snapshot


class JournalLog:
    """LIFO history of successful mutations, stored as inverse patches."""

    def __init__(self):
        self._entries = []

    def record(self, operation, ident, before):
        self._entries.append({"op": operation, "id": ident, "before": before})

    def depth(self):
        return len(self._entries)

    def undo_one(self, repository):
        """Revert the newest mutation; return its operation name or None."""
        if not self._entries:
            return None
        entry = self._entries.pop()
        operation = entry["op"]
        ident = entry["id"]
        if operation == "register":
            repository.remove(ident)
        elif operation in ("update", "remove"):
            repository.put(from_snapshot(entry["before"]))
        return operation

    def rollback(self, repository, steps):
        """Undo at most ``steps`` entries and report the actual count."""
        reverted = 0
        while reverted < steps and self._entries:
            self.undo_one(repository)
            reverted += 1
        return reverted
