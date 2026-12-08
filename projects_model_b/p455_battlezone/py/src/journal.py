"""Transactional history and snapshot replay."""


class JournalLog:
    """Stores pre-mutation frames in a bounded LIFO journal."""

    def __init__(self, limit=4096):
        self.frames = []
        self.limit = limit

    def clear(self):
        """Drop every historical frame."""
        self.frames = []

    def depth(self):
        """Return the number of undoable mutations."""
        return len(self.frames)

    def record(self, state):
        """Append a pre-mutation snapshot, trimming the oldest frame."""
        self.frames.append(state)
        if len(self.frames) > self.limit:
            self.frames.pop(0)

    def rewind(self, steps):
        """Return the frame `steps` mutations back and truncate history."""
        if steps < 1 or steps > len(self.frames):
            return None
        target = self.frames[-steps]
        del self.frames[-steps:]
        return target

    def replay_lines(self, state):
        """Render compact journal metadata for UNDO diagnostics."""
        size, turn, tanks = state
        return ["JOURNAL size=%d turn=%d tanks=%d" %
                (size, turn, len(tanks))]
