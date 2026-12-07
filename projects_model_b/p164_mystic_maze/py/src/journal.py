"""Bounded mutation journal storing pre-operation snapshots."""

from collections import deque

CAPACITY = 512


class JournalLog:
    """Rollback stack that keeps the most recent mutation frames."""

    def __init__(self):
        self._frames = deque(maxlen=CAPACITY)

    def record(self, op, heroes):
        """Store the state observed before a mutation was applied."""
        self._frames.append((op, [hero.clone() for hero in heroes]))

    def depth(self):
        return len(self._frames)

    def rewind(self, steps):
        """Restore the state before the steps-th newest mutation."""
        if steps < 1 or steps > len(self._frames):
            return None
        index = len(self._frames) - steps
        heroes = self._frames[index][1]
        for _ in range(steps):
            self._frames.pop()
        return [hero.clone() for hero in heroes]

    def labels(self):
        return [frame[0] for frame in self._frames]
