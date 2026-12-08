"""Snapshot journal used for deterministic multi-step rollback."""

import copy


class JournalLog:
    def __init__(self):
        self.frames = []

    def reset(self, state):
        self.frames = [copy.deepcopy(state)]

    def commit(self, state):
        self.frames.append(copy.deepcopy(state))

    def depth(self):
        return max(0, len(self.frames) - 1)

    def rollback(self, steps):
        history = self.depth()
        if steps < 1 or steps > history:
            raise ValueError("rollback")
        target = len(self.frames) - 1 - steps
        restored = copy.deepcopy(self.frames[target])
        self.frames = self.frames[: target + 1]
        return restored, history

    def rewind_to_head(self):
        if not self.frames:
            raise ValueError("rollback")
        return copy.deepcopy(self.frames[-1])
