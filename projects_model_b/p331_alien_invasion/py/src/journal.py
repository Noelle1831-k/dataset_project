"""Snapshot journal used by explicit rollback commands."""
from copy import deepcopy


class JournalLog:
    """Keeps one complete pre-mutation frame per successful operation."""
    def __init__(self):
        self.frames = []

    def clear(self):
        """Start a fresh timeline after INIT."""
        self.frames = []

    def record(self, state):
        """Capture state before the next mutation."""
        self.frames.append(deepcopy(state))

    def available(self):
        """Number of mutations that can still be rolled back."""
        return len(self.frames)

    def rollback(self, steps):
        """Restore the frame before the oldest operation being undone."""
        if steps < 1 or steps > len(self.frames):
            return None
        restored = deepcopy(self.frames[-steps])
        del self.frames[-steps:]
        return restored
