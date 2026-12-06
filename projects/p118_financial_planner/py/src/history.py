"""Snapshot stack enabling one-step rollback after every mutation."""
MAX_HISTORY = 64


class History:
    def __init__(self):
        self.frames = []

    def record(self, store):
        snapshot = ([dict(txn) for txn in store.txns],
                    [dict(budget) for budget in store.budgets])
        if len(self.frames) >= MAX_HISTORY:
            del self.frames[0]
        self.frames.append(snapshot)

    def depth(self):
        return len(self.frames)

    def undo(self, store):
        if not self.frames:
            return None
        txns, budgets = self.frames.pop()
        store.txns = txns
        store.budgets = budgets
        return self.depth()
