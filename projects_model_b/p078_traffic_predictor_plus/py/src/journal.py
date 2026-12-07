"""Append-only transaction history and reverse replay for rollback."""

from dataclasses import replace


class JournalEntry:
    """One mutation with enough captured state to invert it exactly."""

    def __init__(self, kind, sid, before, after):
        self.kind = kind
        self.sid = sid
        self.before = replace(before) if before is not None else None
        self.after = replace(after) if after is not None else None


class JournalLog:
    """Ordered mutation journal that can rewind repository state."""

    def __init__(self):
        self.entries = []

    def record(self, kind, sid, before, after):
        """Append a successful transaction snapshot."""
        self.entries.append(JournalEntry(kind, sid, before, after))

    def size(self):
        """Number of transactions currently retained."""
        return len(self.entries)

    def empty(self):
        """True when no rollback actions are available."""
        return len(self.entries) == 0

    def rewind(self, repository, count):
        """Undo up to count entries and return the number actually reverted."""
        reverted = 0
        while reverted < count and self.entries:
            entry = self.entries.pop()
            if entry.kind == "REGISTER":
                if entry.sid in repository.segments:
                    repository.drop(entry.sid)
            elif entry.before is not None:
                repository.restore(replace(entry.before))
            reverted += 1
        return reverted

    def kinds(self):
        """Summarize transaction types in insertion order."""
        return [entry.kind for entry in self.entries]
