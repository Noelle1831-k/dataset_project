"""Undo stack holding detached full-state snapshots."""

import store


def clone_state(state):
    """Detach a snapshot so later mutations cannot leak into the stack."""
    return state.clone()


class History:
    def __init__(self, depth=store.UNDO_DEPTH):
        self.depth = depth
        self.stack = []

    def push(self, state):
        if self.depth <= 0:
            return
        if len(self.stack) >= self.depth:
            self.stack.pop(0)
        self.stack.append(clone_state(state))

    def last(self):
        if not self.stack:
            return None
        return self.stack[-1]

    def pop(self):
        if not self.stack:
            return None
        return self.stack.pop()

    def size(self):
        return len(self.stack)

    def is_empty(self):
        return len(self.stack) == 0
