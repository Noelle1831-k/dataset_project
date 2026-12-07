"""Stateful commands and policy checks for the bookshelf engine."""

from domain import build_book, build_update


class OperationEngine:
    """Applies validated mutations while coordinating registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.mutations = 0

    def register(self, fields):
        """Create a unique book and log the prior absent state."""
        book, error = build_book(fields)
        if error:
            return error
        if self.registry.contains(book.book_id):
            return "ERR DUP_ID"
        self.journal.record(book.book_id, None)
        self.registry.add(book)
        self.mutations += 1
        return "OK REGISTERED " + book.book_id

    def update(self, fields):
        """Replace mutable fields on an existing record."""
        book_id = fields.get("id")
        if not book_id:
            return "ERR ARG"
        current = self.registry.get(book_id)
        if current is None:
            return "ERR NOT_FOUND"
        changed, error = build_update(current, fields)
        if error:
            return error
        self.journal.record(book_id, current)
        self.registry.restore(book_id, changed)
        self.mutations += 1
        return "OK UPDATED " + book_id

    def remove(self, fields):
        """Delete a book and retain enough history to undo the deletion."""
        book_id = fields.get("id")
        if not book_id:
            return "ERR ARG"
        current = self.registry.get(book_id)
        if current is None:
            return "ERR NOT_FOUND"
        self.journal.record(book_id, current)
        self.registry.remove(book_id)
        self.mutations += 1
        return "OK REMOVED " + book_id

    def restore(self, book_id, previous):
        """Apply a journal snapshot without creating a new transaction."""
        self.registry.restore(book_id, previous)
        return "OK"

    def counters(self):
        """Expose simple operational aggregates to the report module."""
        return {
            "books": self.registry.count(),
            "shelves": len(self.registry.shelf_counts()),
            "mutations": self.mutations,
            "history": self.journal.depth(),
        }
