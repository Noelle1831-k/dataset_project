"""Inverse-operation transaction journal and rollback replay."""


class JournalError(Exception):
    """Rollback precondition failure with a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class JournalLog:
    """LIFO log of inverse patches for every state mutation."""

    def __init__(self):
        self.entries = []

    def record(self, kind, ident, value=0, snapshot=None):
        """Append one inverse patch without recording rollback itself."""
        self.entries.append((kind, ident, value, snapshot))

    def __len__(self):
        return len(self.entries)

    def remaining(self):
        """Return the number of replayable transactions."""
        return len(self.entries)

    def rollback(self, repo, count):
        """Replay `count` inverse patches after validating availability."""
        if count <= 0:
            raise JournalError("ARG")
        if not self.entries:
            raise JournalError("EMPTY")
        if count > len(self.entries):
            raise JournalError("RANGE")
        for _ in range(count):
            kind, ident, value, snapshot = self.entries.pop()
            budget = repo.get(ident)
            if kind == "CREATE":
                repo.erase(ident)
            elif kind == "SPEND" and budget is not None:
                budget.spent = max(0, budget.spent - value)
            elif kind == "UPDATE" and budget is not None:
                budget.limit = value
            elif kind == "REMOVE" and snapshot is not None:
                repo.restore(snapshot)
        return count
