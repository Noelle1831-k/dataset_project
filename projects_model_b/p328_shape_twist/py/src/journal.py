"""Undo journal holding immutable pre-mutation state snapshots."""

class JournalLog:
    """LIFO snapshot store with bounded rollback batches."""

    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def record(self, snapshot):
        self.stack.append(snapshot)

    def depth(self):
        return len(self.stack)

    def rollback(self, steps):
        if not self.stack:
            return None
        applied = 0
        chosen = None
        while applied < steps and self.stack:
            chosen = self.stack.pop()
            applied += 1
        return {"state": chosen, "applied": applied}
