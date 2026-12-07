"""Mutation journal with reversible before-images."""

from lexer import CliError


class JournalLog:
    """Append-only history whose latest entries can be replayed backwards."""

    def __init__(self):
        self.entries = []

    def record(self, action, rid, before):
        """Remember one successful mutation before it is committed."""
        self.entries.append((action, rid, before))

    def depth(self):
        """Return the number of undoable mutations."""
        return len(self.entries)

    def rollback(self, steps, registry):
        """Undo exactly steps entries, restoring immutable snapshots."""
        if steps < 0 or steps > len(self.entries):
            raise CliError("RANGE")
        for _ in range(steps):
            _action, rid, before = self.entries.pop()
            if before is None:
                registry.remove(rid)
            else:
                registry.put(before)
        return steps
