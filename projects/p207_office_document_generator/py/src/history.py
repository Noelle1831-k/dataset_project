"""Snapshot stack that records every successful mutation for rollback."""


class History:
    def __init__(self):
        self.items = []

    def push(self, label, snapshot):
        """Record the pre-mutation state together with the command verb."""
        self.items.append((label, snapshot))

    def undo(self):
        """Pop the newest record; returns (label, snapshot) or None."""
        if not self.items:
            return None
        return self.items.pop()

    def depth(self):
        return len(self.items)

    def is_empty(self):
        return len(self.items) == 0

    def clear(self):
        self.items = []

    def last_label(self):
        if not self.items:
            return None
        return self.items[-1][0]

    def labels(self):
        """Ordered labels of the recorded mutations, oldest first."""
        result = []
        for entry in self.items:
            result.append(entry[0])
        return result


def replay(state, snapshot):
    """Restore a snapshot into the live state dictionary."""
    state["docs"] = snapshot["docs"]
    state["order"] = snapshot["order"]
    return state


def truncate(history, keep):
    """Drop records beyond the given depth, keeping the oldest ones."""
    if keep < 0:
        keep = 0
    while len(history.items) > keep:
        history.items.pop()
    return history.depth()
