MAX_HISTORY = 512


class History:
    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def record(self, store):
        if len(self.stack) >= MAX_HISTORY:
            self.stack.pop(0)
        self.stack.append(store.snapshot())

    def undo(self, store, steps):
        wanted = min(steps, len(self.stack))
        if wanted <= 0:
            return 0
        target = len(self.stack) - wanted
        saved = self.stack[target]
        store.restore(saved)
        del self.stack[target:]
        return wanted

    def peek_epoch(self):
        if not self.stack:
            return None
        return len(self.stack[-1])
