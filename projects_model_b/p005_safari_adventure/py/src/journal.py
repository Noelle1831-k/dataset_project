"""Transactional history frames and deterministic rollback replay."""
import copy


class JournalLog:
    """A bounded-in-concept stack of complete state snapshots."""

    def __init__(self):
        self._frames = []

    def clear(self):
        """Discard all history, as happens on INIT."""
        self._frames = []

    def record(self, snapshot):
        """Push the pre-mutation state as one replay frame."""
        self._frames.append(copy.deepcopy(snapshot))

    def depth(self):
        """Number of currently replayable mutations."""
        return len(self._frames)

    def take(self, steps):
        """Pop N frames and return the oldest selected snapshot.
        Returns None when the requested depth is unavailable."""
        if steps < 1 or steps > len(self._frames):
            return None
        restored = None
        for _ in range(steps):
            restored = self._frames.pop()
        return restored
