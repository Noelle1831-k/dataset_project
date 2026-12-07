"""Journal of mutating commands with truncation based replay."""

from domain import DomainError


class JournalLog:
    """Append-only command log used to rebuild registry state."""

    def __init__(self):
        self.entries = []

    def record(self, command, args):
        """Record one normalized mutating command line."""
        self.entries.append(command + (" " + " ".join(args) if args else ""))

    def size(self):
        """Return the current journal length, which is the sequence number."""
        return len(self.entries)

    def truncate(self, count):
        """Drop the newest count entries, validating the rollback depth."""
        if count < 1 or count > len(self.entries):
            raise DomainError("ROLLBACK_RANGE")
        del self.entries[-count:]
        return len(self.entries)

    def snapshot(self):
        """Return an immutable copy of the current entry list."""
        return list(self.entries)


def new_journal():
    """Factory returning an empty journal log."""
    return JournalLog()
