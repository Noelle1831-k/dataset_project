"""Bounded undo stack storing full pre-mutation snapshots."""

from copy import deepcopy

MAX_DEPTH = 50


class History:
    def __init__(self):
        self.stack = []

    def push(self, state):
        self.stack.append(deepcopy(state))
        if len(self.stack) > MAX_DEPTH:
            self.stack.pop(0)

    def undo(self, state):
        if not self.stack:
            return None
        snapshot = self.stack.pop()
        state["stories"] = snapshot["stories"]
        return len(self.stack)

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []


def undo_depth(history):
    return history.depth()
