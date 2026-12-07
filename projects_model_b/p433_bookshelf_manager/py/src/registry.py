"""Indexed repository for books and shelf aggregate counters."""

from domain import Book


class Registry:
    """Primary entity store with a shelf index rebuilt on mutation."""

    def __init__(self):
        self._books = {}
        self._shelf_index = {}

    def get(self, book_id):
        """Look up a book by identifier, or return None."""
        return self._books.get(book_id)

    def contains(self, book_id):
        return book_id in self._books

    def add(self, book):
        """Insert a validated book; callers guard duplicate identifiers."""
        self._books[book.book_id] = book
        self._shelf_index.setdefault(book.shelf, set()).add(book.book_id)

    def remove(self, book_id):
        """Delete a book and clean its shelf index entry."""
        book = self._books.pop(book_id, None)
        if book is not None:
            members = self._shelf_index.get(book.shelf)
            if members is not None:
                members.discard(book_id)
                if not members:
                    self._shelf_index.pop(book.shelf, None)
        return book

    def restore(self, book_id, previous):
        """Restore a pre-mutation snapshot (None means absent)."""
        current = self.remove(book_id)
        if previous is not None:
            self.add(previous)
        return current

    def all_books(self):
        """Return book records in insertion-independent identifier order."""
        return [self._books[key] for key in sorted(self._books)]

    def count(self):
        return len(self._books)

    def shelf_counts(self):
        """Return non-empty shelf sizes as a deterministic mapping."""
        return {name: len(ids) for name, ids in sorted(self._shelf_index.items())}

    def shelf_size(self, shelf):
        return len(self._shelf_index.get(shelf, ()))

    def clear(self):
        self._books.clear()
        self._shelf_index.clear()

    def snapshot(self):
        """Produce a deep-enough immutable snapshot for tests and diagnostics."""
        return {key: self._books[key] for key in sorted(self._books)}
