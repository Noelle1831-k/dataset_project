"""Bounded snapshot stack providing inverse replay of texture mutations."""

from store import UNDO_CAP


class History:
    def __init__(self, cap=UNDO_CAP):
        self.cap = cap
        self.frames = []

    def push(self, canvas):
        if canvas is None:
            return
        frame = (canvas.width, canvas.height, canvas.copy_grid())
        self.frames.append(frame)
        while len(self.frames) > self.cap:
            self.frames.pop(0)

    def depth(self):
        return len(self.frames)

    def undo(self, canvas, steps):
        restored = 0
        while restored < steps:
            if len(self.frames) == 0:
                break
            width, height, grid = self.frames.pop()
            canvas.load(grid, width, height)
            restored += 1
        return restored

    def clear(self):
        self.frames = []

    def summary(self):
        head = 0
        if len(self.frames) > 0:
            head = self.frames[-1][2][0]
        return "HIST depth=%d cap=%d head=%d" % (self.depth(), self.cap, head)
