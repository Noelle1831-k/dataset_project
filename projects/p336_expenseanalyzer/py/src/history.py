MAX_HISTORY = 100


class History:
    """Bounded snapshot stack used for single-step undo."""

    def __init__(self, capacity=MAX_HISTORY):
        self.capacity = capacity
        self.frames = []

    def push(self, snap):
        if len(self.frames) >= self.capacity:
            self.frames.pop(0)
        self.frames.append(snap)
        return len(self.frames)

    def pop(self):
        if not self.frames:
            return None
        return self.frames.pop()

    def depth(self):
        return len(self.frames)

    def clear(self):
        self.frames = []

    def peek(self):
        if not self.frames:
            return None
        return self.frames[-1]
