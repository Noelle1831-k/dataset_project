"""Fixed-capacity inverse-operation stack for successful mutations."""

MAX_HISTORY = 4096


class Entry:
    def __init__(self, kind, ident, snapshot=None, old_rep=None, old_quota=None,
                 old_revenue=None, old_customers=None):
        self.kind = kind
        self.id = ident
        self.snapshot = snapshot
        self.old_rep = old_rep
        self.old_quota = old_quota
        self.old_revenue = old_revenue
        self.old_customers = old_customers


class History:
    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, entry):
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        self.entries.append(entry)

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []
