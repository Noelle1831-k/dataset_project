"""Indexed note repository with book and status aggregates."""

from domain import ACTIVE, ARCHIVED


class Registry:
    """Primary store keyed by note id, preserving registration order."""

    def __init__(self):
        self._notes = {}
        self._order = []
        self._books = {}

    def add(self, note):
        """Insert a note; refuse duplicates so callers can map them to ERR DUP."""
        if note.nid in self._notes:
            return False
        if note.nid not in self._order:
            self._order.append(note.nid)
        self._books[note.book] = self._books.get(note.book, 0) + 1
        self._notes[note.nid] = note
        return True

    def put(self, note):
        """Restore or replace a snapshot, keeping book counters accurate."""
        old = self._notes.get(note.nid)
        if old is None:
            if note.nid not in self._order:
                self._order.append(note.nid)
            self._books[note.book] = self._books.get(note.book, 0) + 1
        elif old.book != note.book:
            self._books[old.book] = self._books.get(old.book, 0) - 1
            self._books[note.book] = self._books.get(note.book, 0) + 1
        self._notes[note.nid] = note

    def drop(self, nid):
        """Remove a note, returning True when it existed."""
        note = self._notes.pop(nid, None)
        if note is None:
            return False
        self._books[note.book] = self._books.get(note.book, 0) - 1
        if self._order and self._order[-1] == nid:
            self._order.pop()
        return True

    def get(self, nid):
        return self._notes.get(nid)

    def has(self, nid):
        return nid in self._notes

    def all_notes(self):
        """Live notes in registration order, skipping rolled-back ids."""
        return [self._notes[key] for key in self._order if key in self._notes]

    def size(self):
        return len(self._notes)

    def count_status(self, status):
        return sum(1 for note in self._notes.values() if note.status == status)

    def book_size(self, book):
        return self._books.get(book, 0)

    def summary(self):
        return "notes=%d active=%d archived=%d books=%d" % (
            self.size(), self.count_status(ACTIVE),
            self.count_status(ARCHIVED), len(self._books))
