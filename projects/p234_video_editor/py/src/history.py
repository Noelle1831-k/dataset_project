"""Full-state undo stack with bounded snapshot retention."""

MAX_HISTORY = 100


class History:
    def __init__(self):
        self.items = []

    def size(self):
        return len(self.items)

    def record(self, store, action):
        if len(self.items) >= MAX_HISTORY:
            self.items.pop(0)
        self.items.append((action, store.clone()))

    def discard_last(self):
        if self.items:
            self.items.pop()
            return True
        return False

    def undo(self, store):
        if not self.items:
            return None
        action, snapshot = self.items.pop()
        store.replace_with(snapshot)
        return action

    def clear(self):
        self.items = []

    def last_action(self):
        if not self.items:
            return "-"
        return self.items[-1][0]
