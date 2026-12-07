"""Indexed in-memory repository with snapshot and restore support."""
from domain import Book, Note


class Repository:
    """Books and notes keyed by their stable identifiers."""

    def __init__(self):
        self.books = {}
        self.notes = {}

    def snapshot(self):
        """Return an independent shallow-index snapshot with cloned entities."""
        books = {key: Book(b.book, b.subject, b.title) for key, b in self.books.items()}
        notes = {key: Note(n.nid, n.book, n.kind, n.words, list(n.tags), n.bookmark, n.highlight)
                 for key, n in self.notes.items()}
        return books, notes

    def restore(self, state):
        """Replace current indexes with a snapshot."""
        self.books, self.notes = state

    def add_book(self, book):
        self.books[book.book] = book

    def find_book(self, key):
        return self.books.get(key)

    def add_note(self, note):
        self.notes[note.nid] = note

    def find_note(self, nid):
        return self.notes.get(nid)

    def remove_note(self, nid):
        self.notes.pop(nid, None)

    def book_count(self):
        return len(self.books)

    def note_count(self):
        return len(self.notes)
