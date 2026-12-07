"""Mutation journal with deterministic snapshot rollback."""


class JournalError(Exception):
    """Raised when a rollback request cannot be satisfied."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class JournalLog:
    """Append-only history of reversible project mutations."""

    def __init__(self):
        self._entries = []

    def size(self):
        """Current number of reversible entries."""
        return len(self._entries)

    def record_create(self, pid):
        """Remember that an identifier did not exist before creation."""
        self._entries.append({"kind": "create", "pid": pid, "snap": None})

    def record_mutation(self, pid, snap):
        """Remember the pre-image of an in-place field change."""
        self._entries.append({"kind": "mutation", "pid": pid, "snap": snap})

    def tail(self, n):
        """Peek at the newest n entries without consuming them."""
        if n > len(self._entries):
            return []
        return self._entries[-n:]

    def undo(self, registry, n, restore):
        """Replay the last n entries backwards; restore is domain.restore."""
        for _ in range(n):
            entry = self._entries.pop()
            project = registry.get(entry["pid"])
            if entry["kind"] == "create":
                if project is not None:
                    registry.remove(entry["pid"])
            elif project is not None and entry["snap"] is not None:
                restore(project, entry["snap"])
        return n

    def clear(self):
        """Drop all history (used by tests and full resets)."""
        self._entries = []
