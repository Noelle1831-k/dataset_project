"""Stateful mutation operations and rollback policy for QuickLearn."""

from domain import build_entry, merged_entry, quick_score
from lexer import LexError, parse_int, parse_name, require


class OperationEngine:
    """Coordinates repository changes with transaction journaling."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, fields):
        """Create a unique entity and journal its insertion."""
        entry = build_entry(fields)
        if not self.repository.add(entry):
            raise LexError("CONFLICT")
        self.journal.record("REGISTER", None, entry)
        return ["OK REGISTER id=%s score=%d total=%d"
                % (entry.id, quick_score(entry), self.repository.size())], False

    def update(self, fields):
        """Patch an existing entity and journal its prior snapshot."""
        entry_id = parse_name(fields, "id", 24, True)
        old = self.repository.get(entry_id)
        if old is None:
            raise LexError("NOT_FOUND")
        new = merged_entry(old, fields)
        self.repository.replace(new)
        self.journal.record("UPDATE", old, new)
        return ["OK UPDATE id=%s score=%d total=%d"
                % (new.id, quick_score(new), self.repository.size())], False

    def remove(self, fields):
        """Delete an existing entity and journal its removal."""
        entry_id = parse_name(fields, "id", 24, True)
        old = self.repository.remove(entry_id)
        if old is None:
            raise LexError("NOT_FOUND")
        self.journal.record("REMOVE", old, None)
        return ["OK REMOVE id=%s total=%d"
                % (entry_id, self.repository.size())], False

    def rollback(self, fields):
        """Revert the most recent mutations, newest first."""
        steps = parse_int(fields, "steps", 1, 100, 1)
        if self.journal.empty():
            raise LexError("EMPTY")
        reverted = self.journal.undo(self.repository, steps)
        return ["OK ROLLBACK steps=%d total=%d ids=%s"
                % (len(reverted), self.repository.size(), ",".join(reverted))], False
