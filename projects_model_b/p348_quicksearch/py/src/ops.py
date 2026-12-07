"""Stateful operations, policy checks and mutation orchestration."""

from domain import MUTABLE_FIELDS, build_book, update_book
from lexer import decode_int


class OperationEngine:
    """Coordinate registry mutations with journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        """Create a new book after duplicate and invariant checks."""
        book, error = build_book(pairs)
        if error is not None:
            return None, error
        if self.registry.contains(book.id):
            return None, "DUPLICATE"
        self.journal.record(self.registry)
        self.registry.add(book)
        return ["OK REGISTER %d %d" % (book.id, self.registry.size())], None

    def update(self, pairs):
        """Modify one existing book using only mutable fields."""
        ident, error = decode_int(pairs.get("id", ""), 1, 1000000)
        if error is not None:
            return None, error
        book = self.registry.get(ident)
        if book is None:
            return None, "NOT_FOUND"
        replacement, error = update_book(book, pairs)
        if error is not None:
            return None, error
        self.journal.record(self.registry)
        self.registry.replace(replacement)
        return ["OK UPDATE %d %d" % (ident, self.registry.size())], None

    def remove(self, pairs):
        """Delete one book only when the complete argument set is just an id."""
        if set(pairs) != {"id"}:
            return None, "BAD_ARG"
        ident, error = decode_int(pairs["id"], 1, 1000000)
        if error is not None:
            return None, error
        if not self.registry.contains(ident):
            return None, "NOT_FOUND"
        self.journal.record(self.registry)
        self.registry.remove(ident)
        return ["OK REMOVE %d %d" % (ident, self.registry.size())], None

    def rollback(self, pairs):
        """Undo a bounded number of successful mutations."""
        if set(pairs) != {"steps"}:
            return None, "BAD_ARG"
        steps, error = decode_int(pairs["steps"], 1, 2048)
        if error is not None:
            return None, error
        if steps > self.journal.depth():
            return None, "RANGE"
        self.journal.rollback(self.registry, steps)
        remaining = self.journal.depth()
        return ["OK ROLLBACK %d %d %d" % (steps, remaining,
                                          self.registry.size())], None
