"""Indexed phrasebook repository with capacity accounting."""
from domain import clone_book

MAX_BOOKS = 128
MAX_PHRASES = 16


class Registry:
    """Dictionary-backed book repository preserving insertion identifiers."""
    def __init__(self):
        self._books = {}

    def count(self):
        """Return the number of registered books."""
        return len(self._books)

    def add(self, book):
        """Insert a validated book."""
        self._books[book.book_id] = book

    def get(self, book_id):
        """Look up a book without raising."""
        return self._books.get(book_id)

    def remove(self, book_id):
        """Remove a book when present."""
        self._books.pop(book_id, None)

    def restore(self, book):
        """Restore a snapshot, replacing any same-id book."""
        self._books[book.book_id] = clone_book(book)

    def ids(self):
        """Return stable identifiers for deterministic scans."""
        return sorted(self._books.keys())
