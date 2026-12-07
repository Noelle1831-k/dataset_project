"""Indexed in-memory repository for book records."""
from lexer import LexError


class Repository:
    """Insertion-ordered map of id -> Book plus genre counters."""

    def __init__(self):
        self._books = {}
        self._order = []
        self._genres = {}

    def __len__(self):
        return len(self._books)

    def add(self, book):
        """Insert a brand new record; duplicates are rejected."""
        if book.bid in self._books:
            raise LexError("DUPLICATE", book.bid)
        self._books[book.bid] = book
        self._order.append(book.bid)
        self._genres[book.genre] = self._genres.get(book.genre, 0) + 1

    def get(self, bid):
        """Return the record or None when absent."""
        return self._books.get(bid)

    def require(self, bid):
        """Return the record or raise NOT_FOUND."""
        book = self._books.get(bid)
        if book is None:
            raise LexError("NOT_FOUND", bid)
        return book

    def replace(self, book):
        """Swap an existing record, keeping its position in the scan order."""
        old = self.require(book.bid)
        self._retally(old.genre, -1)
        self._books[book.bid] = book
        self._genres[book.genre] = self._genres.get(book.genre, 0) + 1

    def remove(self, bid):
        """Delete a record and return it."""
        book = self.require(bid)
        del self._books[bid]
        self._order.remove(bid)
        self._retally(book.genre, -1)
        return book

    def _retally(self, genre, delta):
        """Maintain the per-genre aggregate counter."""
        left = self._genres.get(genre, 0) + delta
        if left <= 0:
            self._genres.pop(genre, None)
        else:
            self._genres[genre] = left

    def all_books(self):
        """Scan the repository in insertion order."""
        return [self._books[bid] for bid in self._order]

    def genre_counts(self):
        """Snapshot of genre -> count used by report and filters."""
        return dict(self._genres)

    def clear(self):
        """Drop every record; used by deterministic test resets."""
        self._books = {}
        self._order = []
        self._genres = {}
