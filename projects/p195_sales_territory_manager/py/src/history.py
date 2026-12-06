"""Undo stack of full state snapshots with bounded capacity."""

HISTORY_LIMIT = 8192


class History:
    """LIFO store of pre-mutation snapshots."""

    def __init__(self, limit=HISTORY_LIMIT):
        self.stack = []
        self.limit = limit
        self.dropped = 0

    def push(self, snap):
        """Record a snapshot, evicting the oldest entry when the cap is reached."""
        self.stack.append(snap)
        if len(self.stack) > self.limit:
            self.stack.pop(0)
            self.dropped += 1

    def depth(self):
        """Number of undoable actions currently retained."""
        return len(self.stack)

    def undo(self, store_obj, count):
        """Roll back count actions, returning the number replayed or None when short."""
        if count <= 0 or count > len(self.stack):
            return None
        target = len(self.stack) - count
        snap = self.stack[target]
        del self.stack[target:]
        store_obj.restore(snap)
        return count

    def reset(self):
        """Discard the entire history."""
        self.stack = []
