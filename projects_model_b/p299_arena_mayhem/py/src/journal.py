"""Snapshot history used for deterministic transaction rollback replay."""

from lexer import ParseError


class Journal:
    """A bounded stack of full pre-mutation arena snapshots."""

    def __init__(self):
        self.frames = []

    def push(self, roster, tick, label):
        """Record the state immediately before a successful mutation."""
        self.frames.append({"roster": roster, "tick": tick, "label": label})

    def size(self):
        """Number of currently replayable mutations."""
        return len(self.frames)

    def rollback(self, steps):
        """Restore the frame before the last N mutations and discard that tail."""
        if not self.frames:
            raise ParseError("EMPTY")
        if steps > len(self.frames):
            raise ParseError("RANGE")
        index = len(self.frames) - steps
        frame = self.frames[index]
        del self.frames[index:]
        return frame["roster"], frame["tick"]

    def labels(self):
        """Expose ordered transaction labels for diagnostics."""
        return [frame["label"] for frame in self.frames]
