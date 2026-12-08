"""Transaction history, snapshot capture and rollback replay."""
from domain import JOURNAL_LIMIT


class JournalLog:
    """Per-dungeon undo stack with a monotonically increasing sequence."""

    def __init__(self):
        self.entries = {}
        self.counter = 0

    def record(self, ident, op, snapshot):
        """Append one reversible operation and trim the oldest overflow."""
        self.counter += 1
        stack = self.entries.get(ident)
        if stack is None:
            stack = []
            self.entries[ident] = stack
        stack.append({"seq": self.counter, "op": op, "snapshot": snapshot})
        while len(stack) > JOURNAL_LIMIT:
            stack.pop(0)

    def pop(self, ident):
        """Newest entry for the dungeon, removed from the stack."""
        stack = self.entries.get(ident)
        if stack is None or not stack:
            return None
        return stack.pop()

    def size(self, ident):
        """Number of replayable entries currently held."""
        stack = self.entries.get(ident)
        if stack is None:
            return 0
        return len(stack)

    def listing(self, ident):
        """Oldest-first `(seq, op)` pairs for journal inspection."""
        stack = self.entries.get(ident)
        if stack is None:
            return []
        out = []
        for item in stack:
            out.append((item["seq"], item["op"]))
        return out


def replay(dungeon, entry):
    """Restore the snapshot carried by a journal entry."""
    if entry is None:
        return False
    dungeon.restore(entry["snapshot"])
    return True
