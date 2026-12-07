"""Snapshot history providing whole-state rollback."""
import copy
from store import MAX_HISTORY


class History:
    """Bounded stack of deep state snapshots."""

    def __init__(self):
        self.frames = []

    def clear(self):
        """Forget every saved frame."""
        self.frames = []

    def record(self, state):
        """Save a snapshot before mutating the live state."""
        if len(self.frames) >= MAX_HISTORY:
            self.frames.pop(0)
        self.frames.append(copy.deepcopy(state))

    def undo(self):
        """Pop and return the latest snapshot, or None when empty."""
        if not self.frames:
            return None
        return self.frames.pop()

    def size(self):
        """Expose the number of saved snapshots."""
        return len(self.frames)
