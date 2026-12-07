class History:
    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def is_empty(self):
        return len(self.stack) == 0

    def last_command(self):
        if len(self.stack) == 0:
            return None
        return self.stack[-1][0]

    def push(self, name, snap):
        self.stack.append((name, snap))
        if len(self.stack) > 4096:
            self.stack.pop(0)

    def undo(self, world):
        if len(self.stack) == 0:
            return None
        name, snap = self.stack.pop()
        world.restore(snap)
        return name
