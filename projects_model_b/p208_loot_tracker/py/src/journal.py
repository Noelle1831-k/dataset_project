"""Mutation journal holding before-images for reverse replay."""

from lexer import LexError


class JournalLog:
    """Append-only log of the three reversible mutation shapes."""

    CREATE = "CREATE"
    UPDATE = "UPDATE"
    REMOVE = "REMOVE"

    def __init__(self, limit=64):
        self._entries = []
        self._limit = limit

    def depth(self):
        """Journaled mutation count."""
        return len(self._entries)

    def record_create(self, item):
        """Remember an insertion so it can be undone by id."""
        self._append((self.CREATE, item.clone(), None))

    def record_update(self, item_id, before):
        """Remember the pre-update image of a field patch."""
        self._append((self.UPDATE, before.clone(), item_id))

    def record_remove(self, item):
        """Remember a deleted stack so it can be resurrected."""
        self._append((self.REMOVE, item.clone(), None))

    def _append(self, entry):
        self._entries.append(entry)
        if len(self._entries) > self._limit:
            del self._entries[0]

    def revert(self, registry, count):
        """Undo `count` trailing mutations; raises LexError('NO_HISTORY') if short."""
        if count < 1 or count > len(self._entries):
            raise LexError("NO_HISTORY")
        for _ in range(count):
            kind, snapshot, item_id = self._entries.pop()
            if kind == self.CREATE:
                registry.delete(snapshot.item_id)
            elif kind == self.UPDATE:
                registry.insert(snapshot)
            else:
                registry.insert(snapshot)
        return count

    def peek_kind(self):
        """Kind of the newest entry, or None when the log is empty."""
        if not self._entries:
            return None
        return self._entries[-1][0]
