"""Bounded snapshot journal that powers ROLLBACK replay."""

JOURNAL_LIMIT = 64


class JournalLog:
    """FIFO of pre-command snapshots; rollback restores the k-th newest."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.limit = limit
        self.entries = []

    def __len__(self):
        return len(self.entries)

    def push(self, label, state):
        self.entries.append((label, state))
        while len(self.entries) > self.limit:
            self.entries.pop(0)

    def rollback(self, steps):
        if steps < 1 or steps > len(self.entries):
            return None
        state = self.entries[-steps][1]
        del self.entries[len(self.entries) - steps:]
        return state

    def labels(self):
        return [label for label, _state in self.entries]
