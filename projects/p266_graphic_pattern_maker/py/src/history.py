"""Undo snapshot stack with bounded depth and inverse state replay."""

MAX_HISTORY = 200


class History:
    def __init__(self):
        self.stack = []
        self.recorded = 0

    def push(self, cells):
        self.stack.append(list(cells))
        self.recorded += 1
        while len(self.stack) > MAX_HISTORY:
            self.stack.pop(0)
        return self.depth()

    def depth(self):
        return len(self.stack)

    def undo(self, canvas, steps):
        if canvas is None:
            return "NOINIT"
        if steps <= 0:
            return "VALUE"
        if steps > len(self.stack):
            return "UNDO"
        target = self.stack[len(self.stack) - steps]
        if not canvas.fill_from(target):
            return "UNDO"
        for _ in range(steps):
            self.stack.pop()
        return None

    def clear(self):
        self.stack = []
