"""Mutation history and whole-state rollback replay."""
class JournalLog:
    def __init__(self, registry):
        self.history = []
        self.seed(registry)

    def seed(self, registry):
        self.history = [registry.snapshot()]

    def record(self, registry):
        self.history.append(registry.snapshot())

    def depth(self):
        return len(self.history) - 1

    def at(self, index):
        if index < 0 or index >= len(self.history):
            return None
        return self.history[index]

    def latest(self):
        return self.history[-1] if self.history else None

    def rollback(self, registry, steps):
        if steps < 0 or steps > self.depth():
            return None
        keep = len(self.history) - steps
        registry.restore(self.history[keep - 1])
        self.history = self.history[:keep]
        return registry.size()
