"""Bounded snapshot journal and rollback replay."""


class JournalLog:
    LIMIT = 50

    def __init__(self):
        self.history = []

    def capture(self, snapshot):
        self.history.append(snapshot)
        if len(self.history) > self.LIMIT:
            self.history.pop(0)

    def depth(self):
        return len(self.history)

    def rollback(self, registry, steps):
        if not self.history:
            return None
        if steps < 1 or steps > len(self.history):
            return None
        target = self.history[-steps]
        registry.restore(target)
        del self.history[-steps:]
        return steps
