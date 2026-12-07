"""Bounded mutation journal with whole-book inverse snapshots."""
from domain import clone_book

MAX_ENTRIES = 256


class JournalLog:
    """Records enough state to undo each individual mutation."""
    def __init__(self):
        self._entries = []

    def size(self):
        """Return the number of undoable mutations."""
        return len(self._entries)

    def record(self, kind, book, book_id):
        """Append a snapshot, evicting the oldest entry at capacity."""
        snapshot = clone_book(book) if book is not None else None
        self._entries.append({"kind": kind, "book": snapshot, "id": book_id})
        if len(self._entries) > MAX_ENTRIES:
            self._entries.pop(0)

    def rollback(self, registry, count):
        """Undo count entries in reverse order and return the undone total."""
        restored = 0
        while restored < count and self._entries:
            entry = self._entries.pop()
            if entry["kind"] == "REGISTER":
                registry.remove(entry["id"])
            else:
                registry.restore(entry["book"])
            restored += 1
        return restored
