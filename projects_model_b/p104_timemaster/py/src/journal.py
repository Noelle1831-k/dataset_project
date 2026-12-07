"""Transactional journal with before-image replay for rollback."""
from domain import task_from_snapshot


class JournalLog:
    """Append-only undo log; each entry stores the pre-mutation task image."""

    def __init__(self):
        self._entries = []

    def record(self, kind, tid, before):
        """`before` is None for creations and a snapshot tuple otherwise."""
        self._entries.append((kind, tid, before))

    def size(self):
        return len(self._entries)

    def _restore(self, registry, entry):
        kind, tid, before = entry
        if before is None:
            registry.delete(tid)
            return
        registry.replace(task_from_snapshot(before))

    def rollback(self, registry, requested):
        """Undo up to `requested` trailing entries; return how many were applied."""
        applied = 0
        while applied < requested and self._entries:
            entry = self._entries.pop()
            self._restore(registry, entry)
            applied += 1
        return applied
