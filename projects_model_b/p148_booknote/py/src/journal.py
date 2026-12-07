"""Mutation journal with inverse snapshots and rollback replay."""
from dataclasses import dataclass

from domain import clone_book, clone_note

CAPACITY = 1024


@dataclass
class Entry:
    kind: str
    book: object = None
    note: object = None


class Journal:
    def __init__(self, capacity=CAPACITY):
        self.entries = []
        self.capacity = capacity

    def depth(self):
        return len(self.entries)

    def full(self):
        return len(self.entries) >= self.capacity

    def record(self, kind, book=None, note=None):
        self.entries.append(Entry(kind, clone_book(book), clone_note(note)))

    def replay(self, registry, steps):
        """Undo the newest entries first, restoring snapshots exactly."""
        for _ in range(steps):
            entry = self.entries.pop()
            if entry.kind == "book_add":
                registry.drop_book(entry.book.id)
            elif entry.kind == "note_add":
                registry.drop_note(entry.note.id)
            elif entry.kind == "book_update":
                registry.replace_book(entry.book)
            elif entry.kind == "note_update":
                registry.replace_note(entry.note)
            elif entry.kind == "book_remove":
                registry.add_book(entry.book)
            elif entry.kind == "note_remove":
                registry.add_note(entry.note)
