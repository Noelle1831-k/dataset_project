"""Stateful library operations with capacity policy and journaling."""
from domain import apply_patch
from lexer import LexError


class OperationEngine:
    """Applies mutations to the repository and records invertible history."""

    CAPACITY = 1024

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal
        self.mutations = 0

    def usage(self):
        """Return (count, capacity, percent) shelf pressure as integers."""
        count = len(self.repo)
        percent = (count * 100) // self.CAPACITY
        return count, self.CAPACITY, percent

    def register(self, book):
        """Insert a record, enforcing uniqueness and the capacity policy."""
        if len(self.repo) >= self.CAPACITY:
            raise LexError("RANGE", "capacity")
        self.repo.add(book)
        self.journal.record("REGISTER", book.bid, None)
        self.mutations += 1
        return "OK " + book.bid

    def update(self, bid, patch):
        """Patch one record and store the previous snapshot for undo."""
        before = self.repo.require(bid)
        after = apply_patch(before, patch)
        self.repo.replace(after)
        self.journal.record("UPDATE", bid, before)
        self.mutations += 1
        return "OK " + bid

    def remove(self, bid):
        """Delete one record, keeping the removed snapshot for undo."""
        before = self.repo.remove(bid)
        self.journal.record("REMOVE", bid, before)
        self.mutations += 1
        return "OK " + bid

    def rollback(self, steps):
        """Undo up to `steps` mutations and return the applied count and lines."""
        applied, lines = self.journal.replay(self.repo, steps)
        self.mutations += applied
        return applied, lines
