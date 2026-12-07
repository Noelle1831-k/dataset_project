"""Successful-mutation undo journal and reverse replay."""
from lexer import LexError
from domain import clone


class Journal:
    """Stores compact before-images for transactional rollback."""

    def __init__(self):
        self.entries = []

    def record(self, kind, ident, previous=None):
        """Append one successful mutation record."""
        saved = clone(previous) if previous is not None else None
        self.entries.append((kind, ident, saved))

    def depth(self):
        """Expose the number of replayable mutations."""
        return len(self.entries)

    def rollback(self, steps, registry):
        """Undo the requested number of mutations or signal a range error."""
        if not self.entries:
            raise LexError("EMPTY")
        if steps > len(self.entries):
            raise LexError("RANGE")
        for _ in range(steps):
            kind, ident, previous = self.entries.pop()
            if kind == "add":
                registry.remove(ident)
            elif kind == "del":
                registry.put(previous)
            else:
                registry.put(previous)
        return steps
