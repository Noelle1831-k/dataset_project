class History:
    LIMIT = 64

    def __init__(self):
        self.stack = []
        self.depth = 0

    def push(self, st):
        self.push_snapshot(st.clone())

    def push_snapshot(self, snap):
        self.stack.append(snap)
        self.depth = len(self.stack)
        while len(self.stack) > self.LIMIT:
            self.stack.pop(0)

    def undo(self):
        if not self.stack:
            return None
        snap = self.stack.pop()
        self.depth = len(self.stack)
        return snap

    def count(self):
        return len(self.stack)

    def clear(self):
        self.stack = []
        self.depth = 0
