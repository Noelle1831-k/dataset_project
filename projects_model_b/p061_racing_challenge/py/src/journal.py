"""Transaction frames and exact rollback replay."""

from domain import clone_racer


class JournalLog:
    """LIFO store of registry snapshots and global tick values."""

    def __init__(self):
        self._frames = []

    def record(self, racers, tick):
        """Capture the state immediately before a successful mutation."""
        self._frames.append(([clone_racer(racer) for racer in racers], tick))

    def size(self):
        """Return the number of restorable successful mutations."""
        return len(self._frames)

    def restore(self, steps):
        """Pop steps frames and return the selected prior snapshot."""
        if steps < 1 or steps > len(self._frames):
            raise ValueError("rollback range")
        frame = self._frames[-steps]
        del self._frames[-steps:]
        return frame[0], frame[1]

    def clear(self):
        """Discard all transaction history."""
        self._frames = []
